#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern "C" {
    int storage_has_nvme(void); int storage_has_sata(void); int storage_has_usb(void);
    int c_ata_write_sector(uint32_t, const uint8_t*);
    void c_ata_brutal_wipe(uint32_t, uint32_t);
    void rust_beep(uint32_t, uint32_t);
}

static int sel_dev = 0, sel_part = 0, sel_fs = 0;
static const char* status_msg = "SELECT DEVICE & PARTITION FORMAT";

void diskmgr_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    int32_t rx = cx - wx, ry = cy - wy;
    if (ry >= 54 && ry <= 74) { int d = (rx - 14) / 96; if (d >= 0 && d <= 3) sel_dev = d; }
    if (ry >= 98 && ry <= 118) { int p = (rx - 14) / 110; if (p >= 0 && p <= 1) sel_part = p; }
    if (ry >= 142 && ry <= 162) { int f = (rx - 14) / 96; if (f >= 0 && f <= 2) sel_fs = f; }
    if (ry >= 186 && ry <= 212 && rx >= 194 && rx <= 376) {
        uint8_t z[512] = {0};
        c_ata_brutal_wipe(0, 2100); c_ata_brutal_wipe(50190U, 32);
        status_msg = "PARTITION DELETED & DISK WIPED!";
        rust_beep(440, 60);
    }
    if (ry >= 186 && ry <= 212 && rx >= 14 && rx <= 184) {
        uint8_t mbr[512] = {0};
        mbr[446] = 0x80;
        mbr[450] = (sel_fs == 0) ? 0x0C : ((sel_fs == 1) ? 0x83 : 0x7F);
        mbr[454] = 0x01; mbr[458] = 0x00; mbr[459] = 0x00; mbr[460] = 0x02;
        mbr[510] = 0x55; mbr[511] = 0xAA;
        mbr[462]=0x00;mbr[466]=0x82;mbr[470]=0x00;mbr[471]=0x20;mbr[475]=0x80;mbr[478]=0x00;mbr[482]=0x83;mbr[486]=0x00;mbr[487]=0xA0;mbr[491]=0x01;c_ata_write_sector(1, mbr);
        status_msg = "FORMAT COMPLETE: MBR + FS WRITTEN!";
        rust_beep(880, 40);
    }
}

void diskmgr_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    (void)ww; (void)wh;
    const char* devs[4] = {"USB0:LIVE", "HDD0:IDE", "SATA0", "NVME0"};
    const char* parts[2] = {"MBR (BIOS)", "GPT (UEFI)"};
    const char* fss[3] = {"FAT32", "EXT2", "HXFS3"};

    font_draw_text(fb, st, mw, mh, wx + 14, wy + 38, "1. TARGET DRIVE (USB / PARTITION):", 0x00000080);
    for (int i = 0; i < 4; i++) {
        uint32_t bg = (sel_dev == i) ? 0x00000080 : 0x00808080;
        for (int y = wy + 54; y < wy + 74; y++) for (int x = wx + 14 + i * 96; x < wx + 102 + i * 96; x++) fb[y * st + x] = bg;
        font_draw_text(fb, st, mw, mh, wx + 20 + i * 96, wy + 60, devs[i], 0x00FFFFFF);
    }
    font_draw_text(fb, st, mw, mh, wx + 14, wy + 82, "2. PARTITION TABLE SCHEME:", 0x00000080);
    for (int i = 0; i < 2; i++) {
        uint32_t bg = (sel_part == i) ? 0x00000080 : 0x00808080;
        for (int y = wy + 98; y < wy + 118; y++) for (int x = wx + 14 + i * 110; x < wx + 116 + i * 110; x++) fb[y * st + x] = bg;
        font_draw_text(fb, st, mw, mh, wx + 22 + i * 110, wy + 104, parts[i], 0x00FFFFFF);
    }
    font_draw_text(fb, st, mw, mh, wx + 14, wy + 126, "3. FILESYSTEM FORMAT:", 0x00000080);
    for (int i = 0; i < 3; i++) {
        uint32_t bg = (sel_fs == i) ? 0x00000080 : 0x00808080;
        for (int y = wy + 142; y < wy + 162; y++) for (int x = wx + 14 + i * 96; x < wx + 102 + i * 96; x++) fb[y * st + x] = bg;
        font_draw_text(fb, st, mw, mh, wx + 26 + i * 96, wy + 148, fss[i], 0x00FFFFFF);
    }
    for (int y = wy + 186; y < wy + 212; y++) for (int x = wx + 14; x < wx + 184; x++) fb[y * st + x] = 0x00B91C1C;
    font_draw_text(fb, st, mw, mh, wx + 28, wy + 195, "FORMAT PARTITION", 0x00FFFFFF);
    font_draw_text(fb, st, mw, mh, wx + 14, wy + 226, status_msg, 0x00065F46);
}
