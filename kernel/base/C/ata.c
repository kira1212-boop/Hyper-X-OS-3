#include <stdint.h>
static uint8_t live_ram_disk[256][512];
static uint8_t live_ram_valid[256];

extern void asm_ata_write_words(uint16_t port, const void* buf);
extern void asm_ata_read_words(uint16_t port, void* buf);
extern void asm_brutal_format_range(uint16_t base_port, uint8_t drive_sel, uint32_t start_lba, uint32_t sector_count);

static inline void outb(uint16_t p, uint8_t v) { __asm__ volatile ("outb %0, %1" : : "a"(v), "Nd"(p)); }
static inline uint8_t inb(uint16_t p) { uint8_t r; __asm__ volatile ("inb %1, %0" : "=a"(r) : "Nd"(p)); return r; }
static inline void outl(uint16_t p, uint32_t v) { __asm__ volatile ("outl %0, %1" : : "a"(v), "Nd"(p)); }
static inline uint32_t inl(uint16_t p) { uint32_t r; __asm__ volatile ("inl %1, %0" : "=a"(r) : "Nd"(p)); return r; }

static int storage_mode = 0; // 0=unprobed, 1=Internal AHCI SATA, -1=No SATA found (NEVER touch USB!)
static volatile uint32_t* abar = 0;
static volatile uint32_t* port_mmio = 0;
static uint8_t ahci_static_dma[8192] __attribute__((aligned(1024)));
static uint8_t* ahci_mem = ahci_static_dma;

static void probe_storage(void) {
    if (storage_mode != 0) return;
    // Strict PCI Bus 0..31 scan for Internal SATA AHCI Controller (Class 0x01, Subclass 0x06)
    for (uint32_t b = 0; b < 32; b++) for (uint32_t d = 0; d < 32; d++) for (uint32_t f = 0; f < 8; f++) {
        uint32_t a = 0x80000000u | (b << 16) | (d << 11) | (f << 8);
        outl(0xCF8, a); if ((inl(0xCFC) & 0xFFFF) == 0xFFFF) continue;
        outl(0xCF8, a | 0x08); uint32_t cls = inl(0xCFC) >> 16;
        if (cls == 0x0106) {
            outl(0xCF8, a | 0x04); outl(0xCFC, inl(0xCFC) | 0x06); // Bus Master + Memory Space
            outl(0xCF8, a | 0x24); uint32_t bar5 = inl(0xCFC) & ~0xFu;
            if (bar5 && bar5 != 0xFFFFFFFFu) {
                abar = (volatile uint32_t*)(uintptr_t)bar5;
                abar[0x04/4] |= (1u << 31); // AE: Enable AHCI
                uint32_t pi = abar[0x0C/4];
                for (int p = 0; p < 32; p++) if (pi & (1u << p)) {
                    volatile uint32_t* pm = (volatile uint32_t*)(uintptr_t)(bar5 + 0x100 + p * 0x80);
                    uint32_t ssts = pm[0x28/4];
                    uint32_t sig  = pm[0x24/4];
                    // Strictly lock onto real SATA HDD/SSD (DET=3, IPM=1, SIG=0x00000101)
                    if ((ssts & 0x0F) == 3 && ((ssts >> 8) & 0x0F) == 1 && sig == 0x00000101u) {
                        port_mmio = pm;
                        ahci_mem = ahci_static_dma;
                        for (int i = 0; i < 4096; i++) ahci_mem[i] = 0;
                        pm[0x18/4] &= ~0x11u; // Stop ST & FRE
                        for (volatile int w = 0; w < 80000; w++) if (!(pm[0x18/4] & 0xC000u)) break;
                        pm[0x00/4] = (uint32_t)(uintptr_t)ahci_mem;        // CLB
                        pm[0x04/4] = 0;
                        pm[0x08/4] = (uint32_t)(uintptr_t)(ahci_mem + 1024); // FB
                        pm[0x0C/4] = 0;
                        pm[0x30/4] = 0xFFFFFFFFu; // Clear PxSERR
                        pm[0x10/4] = 0xFFFFFFFFu; // Clear PxIS
                        pm[0x18/4] |= (1u << 1) | (1u << 2) | (1u << 4) | 1u; // SUD | POD | FRE | ST
                        storage_mode = 1;
                        return;
                    }
                }
            }
        }
    }
    storage_mode = -1; // Refuse non-SATA/USB devices completely!
}

static int ahci_rw(uint32_t lba, void* buf, int write) {
    if (storage_mode != 1 || !port_mmio) return 0;
    uint8_t* dma_buf = ahci_mem + 3072;
    if (write) { const uint8_t* s = (const uint8_t*)buf; for (int i = 0; i < 512; i++) dma_buf[i] = s[i]; }
    uint32_t* cmd_hdr = (uint32_t*)ahci_mem;
    uint8_t* cmd_tbl = ahci_mem + 2048;
    for (int i = 0; i < 256; i++) cmd_tbl[i] = 0;
    cmd_hdr[0] = (5u) | (write ? (1u << 6) : 0u) | (1u << 16);
    cmd_hdr[1] = 0;
    cmd_hdr[2] = (uint32_t)(uintptr_t)cmd_tbl; cmd_hdr[3] = 0;
    *(uint32_t*)(cmd_tbl + 0x80) = (uint32_t)(uintptr_t)dma_buf;
    *(uint32_t*)(cmd_tbl + 0x8C) = 511;
    cmd_tbl[0] = 0x27; cmd_tbl[1] = 0x80;
    cmd_tbl[2] = write ? 0x35 : 0x25; // WRITE DMA EXT / READ DMA EXT
    cmd_tbl[4] = (uint8_t)lba; cmd_tbl[5] = (uint8_t)(lba >> 8); cmd_tbl[6] = (uint8_t)(lba >> 16);
    cmd_tbl[7] = 0x40;
    cmd_tbl[8] = (uint8_t)(lba >> 24);
    cmd_tbl[12] = 1;
    port_mmio[0x30/4] = 0xFFFFFFFFu;
    port_mmio[0x10/4] = 0xFFFFFFFFu;
    port_mmio[0x38/4] = 1;
    for (uint32_t t = 0; t < 1500000; t++) {
        if ((port_mmio[0x38/4] & 1) == 0) {
            if (!write) { uint8_t* d = (uint8_t*)buf; for (int i = 0; i < 512; i++) d[i] = dma_buf[i]; }
            return 1;
        }
        if (port_mmio[0x10/4] & (1u << 30)) return 0;
    }
    return 0;
}

int c_ata_sata_ready(void) { probe_storage(); return storage_mode == 1 ? 1 : 0; }

int c_ata_write_sector(uint32_t lba, const uint8_t* buf) {
    if (lba < 256) { for (int i = 0; i < 512; i++) live_ram_disk[lba][i] = buf[i]; live_ram_valid[lba] = 1; }
    probe_storage();
    return ahci_rw(lba, (void*)buf, 1);
}

int c_ata_read_sector(uint32_t lba, uint8_t* buf) {
    probe_storage();
    if (ahci_rw(lba, buf, 0)) return 1;
    if (lba < 256 && live_ram_valid[lba]) { for (int i = 0; i < 512; i++) buf[i] = live_ram_disk[lba][i]; return 1; }
    for (int i = 0; i < 512; i++) buf[i] = 0;
    return 0;
}

void c_ata_brutal_wipe(uint32_t start_lba, uint32_t count) {
    probe_storage();
    if (storage_mode != 1) return;
    uint8_t z[512] = {0};
    for (uint32_t i = 0; i < count; i++) ahci_rw(start_lba + i, z, 1);
}
