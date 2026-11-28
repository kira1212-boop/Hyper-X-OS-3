#include <stdint.h>
extern const uint8_t grub_disk_data[];
extern const uint8_t grub_disk_end[];
extern void rust_format_hxfs_superblock(uint8_t* buf);
extern int c_ata_write_sector(uint32_t lba, const uint8_t* buffer);
extern void gui_install_tick(uint32_t cur, uint32_t tot);

static inline void outb(uint16_t p, uint8_t v) { __asm__ volatile("outb %0,%1"::"a"(v),"Nd"(p)); }
static inline uint8_t inb(uint16_t p) { uint8_t r; __asm__ volatile("inb %1,%0":"=a"(r):"Nd"(p)); return r; }

void c_system_reboot(void) {
    __asm__ volatile("cli");
    for (int i = 0; i < 10000; i++) if (!(inb(0x64) & 2)) break;
    outb(0x64, 0xFE);
    uint8_t cf9 = inb(0xCF9) & ~6;
    outb(0xCF9, cf9 | 2);
    outb(0xCF9, cf9 | 6);
    for (;;) __asm__ volatile("hlt");
}

int c_installer_format_and_install(void) {
    uintptr_t start = (uintptr_t)grub_disk_data;
    uintptr_t end   = (uintptr_t)grub_disk_end;
    if (end <= start) return 0;
    uint32_t total_bytes = (uint32_t)(end - start);
    uint32_t sectors = (total_bytes + 511u) / 512u;
    if (sectors < 10u || sectors > 131072u) return 0; // Prevent overflow/triple-fault

    uint8_t sec_buf[512];
    for (uint32_t lba = 0; lba < sectors; lba++) {
        if ((lba & 63u) == 0) gui_install_tick(lba, sectors);
        uint32_t off = lba * 512u;
        for (uint32_t i = 0; i < 512u; i++) {
            sec_buf[i] = (off + i < total_bytes) ? grub_disk_data[off + i] : 0;
        }
        if (!c_ata_write_sector(lba, sec_buf)) return 0;
    }

    uint8_t sb[512];
    for (int i = 0; i < 512; i++) sb[i] = 0;
    rust_format_hxfs_superblock(sb);
    if (!c_ata_write_sector(sectors + 1u, sb)) return 0;

    uint8_t us[512] = {'H','X','U','S','E','R','2','!',1,0,0,0,0,0,0,0,'A','D','M','I','N'};
    c_ata_write_sector(49150u, us);
    gui_install_tick(sectors, sectors);
    return 1;
}
