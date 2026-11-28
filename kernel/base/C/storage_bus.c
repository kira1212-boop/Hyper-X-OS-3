#include <stdint.h>

static inline void outl(uint16_t p, uint32_t v) { __asm__ volatile("outl %0,%1"::"a"(v),"Nd"(p)); }
static inline uint32_t inl(uint16_t p) { uint32_t r; __asm__ volatile("inl %1,%0":"=a"(r):"Nd"(p)); return r; }

static int has_nvme = 0, has_sata = 0, has_ide = 0, has_cd = 0, has_usb = 0;
static uint32_t nvme_bar0 = 0, sata_abar = 0;

static uint32_t pci_read(uint8_t b, uint8_t d, uint8_t f, uint8_t off) {
    uint32_t addr = 0x80000000U | ((uint32_t)b << 16) | ((uint32_t)d << 11) | ((uint32_t)f << 8) | (off & 0xFC);
    outl(0xCF8, addr);
    return inl(0xCFC);
}

static void pci_enable_busmaster(uint8_t b, uint8_t d, uint8_t f) {
    uint32_t addr = 0x80000000U | ((uint32_t)b << 16) | ((uint32_t)d << 11) | ((uint32_t)f << 8) | 0x04;
    outl(0xCF8, addr);
    uint32_t cmd = inl(0xCFC);
    outl(0xCF8, addr);
    outl(0xCFC, cmd | 0x06);
}

void storage_bus_init(void) {
    for (uint8_t b = 0; b < 8; b++) {
        for (uint8_t d = 0; d < 32; d++) {
            for (uint8_t f = 0; f < 8; f++) {
                uint32_t id = pci_read(b, d, f, 0x00);
                if ((id & 0xFFFF) == 0xFFFF) { if (f == 0) break; continue; }
                uint32_t cls = pci_read(b, d, f, 0x08);
                uint8_t cc = (cls >> 24) & 0xFF, sc = (cls >> 16) & 0xFF;
                if (cc == 0x01 && sc == 0x08) {
                    has_nvme = 1;
                    nvme_bar0 = pci_read(b, d, f, 0x10) & 0xFFFFF000U;
                    pci_enable_busmaster(b, d, f);
                } else if (cc == 0x01 && sc == 0x06) {
                    has_sata = 1;
                    sata_abar = pci_read(b, d, f, 0x24) & 0xFFFFF000U;
                    pci_enable_busmaster(b, d, f);
                } else if (cc == 0x01 && sc == 0x01) {
                    has_ide = 1;
                } else if (cc == 0x0C && sc == 0x03) {
                    has_usb = 1;
                    pci_enable_busmaster(b, d, f);
                }
            }
        }
    }
    has_cd = 1;
}

int storage_has_nvme(void) { return has_nvme; }
int storage_has_sata(void) { return has_sata; }
int storage_has_usb(void)  { return has_usb; }
int storage_has_cd(void)   { return has_cd; }
uint32_t storage_nvme_bar(void) { return nvme_bar0; }
uint32_t storage_sata_bar(void) { return sata_abar; }
