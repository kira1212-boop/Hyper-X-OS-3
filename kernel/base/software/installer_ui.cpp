extern "C" int c_installer_format_and_install(void);
extern "C" void gui_set_installed();
#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern "C" {
    int c_ata_read_sector(uint32_t, uint8_t*);
    int c_ata_write_sector(uint32_t, const uint8_t*);
    void rust_beep(uint32_t, uint32_t);
}

struct RealPart { bool used; uint8_t type; uint32_t lba, sectors; };
static RealPart parts[4];
static bool scanned = false, installed_ok = false;
static int sel_part = 0, fs_type = 0;

static void scan_real_mbr() {
    uint8_t mbr[512] = {0};
    c_ata_read_sector(0, mbr);
    bool sig = (mbr[510] == 0x55 && mbr[511] == 0xAA);
    for (int i = 0; i < 4; i++) {
        int o = 446 + i * 16;
        uint8_t t = sig ? mbr[o + 4] : 0;
        uint32_t lba = (uint32_t)(mbr[o+8] | (mbr[o+9]<<8) | (mbr[o+10]<<16) | (mbr[o+11]<<24));
        uint32_t sec = (uint32_t)(mbr[o+12] | (mbr[o+13]<<8) | (mbr[o+14]<<16) | (mbr[o+15]<<24));
        parts[i] = {t != 0 && sec > 0, t, lba, sec};
    }
    scanned = true;
}

static void box(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t c) {
    for (int32_t yy = y; yy < y + h; yy++) if (yy >= 0 && yy < (int32_t)mh)
        for (int32_t xx = x; xx < x + w; xx++) if (xx >= 0 && xx < (int32_t)mw) fb[yy * st + xx] = c;
}

bool installer_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    int32_t rx = cx - wx, ry = cy - wy;
    if (ry >= 114 && ry <= 214) { int r = (ry - 114) / 24; if (r >= 0 && r < 4) sel_part = r; return true; }
    if (ry >= 224 && ry <= 246 && rx >= 14 && rx <= 148) { fs_type = (fs_type + 1) % 3; return true; }
    if (ry >= 224 && ry <= 246 && rx >= 156 && rx <= 278) { scan_real_mbr(); return true; }
    if (ry >= 224 && ry <= 246 && rx >= 286 && rx <= 420) {
        uint8_t mbr[512] = {0};
        c_ata_read_sector(0, mbr);
        int o = 446 + sel_part * 16;
        mbr[o] = 0x80;
        mbr[o + 4] = (fs_type == 0) ? 0x7F : ((fs_type == 1) ? 0x0C : 0x83);
        mbr[o + 8] = 0x00; mbr[o + 9] = 0x08; mbr[o + 10] = 0; mbr[o + 11] = 0;
        mbr[o + 12] = 0x00; mbr[o + 13] = 0x00; mbr[o + 14] = 0x02; mbr[o + 15] = 0;
        mbr[510] = 0x55; mbr[511] = 0xAA;
        c_ata_write_sector(0, mbr);
        scan_real_mbr();
        installed_ok = true;
        rust_beep(880, 40);
        return true;
    }
    return false;
}

void installer_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    if (!scanned) scan_real_mbr();
    box(fb, st, mw, mh, wx + 6, wy + 28, ww - 12, wh - 34, 0x00000080);
    font_draw_text(fb, st, mw, mh, wx + 14, wy + 36, "Hyper X OS 3.00 Real MBR Partition Setup", 0x00FFFFFF);
    font_draw_text(fb, st, mw, mh, wx + 14, wy + 52, "Select MBR slot (0-3) on attached disk:", 0x00CBD5E1);

    box(fb, st, mw, mh, wx + 14, wy + 74, ww - 28, 138, 0x000F172A);
    font_draw_text(fb, st, mw, mh, wx + 20, wy + 82, "SLOT   TYPE          LBA START    SIZE", 0x0038BDF8);
    for (int i = 0; i < 4; i++) {
        int32_t ry = wy + 106 + i * 24;
        if (sel_part == i) box(fb, st, mw, mh, wx + 16, ry - 2, ww - 32, 20, 0x00C0C0C0);
        uint32_t tc = (sel_part == i) ? 0x00000080 : 0x00FFFFFF;
        const char* tname = !parts[i].used ? "EMPTY / FREE" : (parts[i].type == 0x7F ? "HXFS3 (0x7F)" : (parts[i].type == 0x0C ? "FAT32 (0x0C)" : "EXT2  (0x83)"));
        char row[44] = {'P','A','R','T',' ',(char)('1'+i),' ',' ',0};
        int k = 8; for (int j = 0; tname[j]; j++) row[k++] = tname[j];
        row[k++] = ' '; row[k++] = ' ';
        const char* sz = !parts[i].used ? "0 MB" : (parts[i].sectors >= 131072 ? "64 MB" : "32 MB");
        for (int j = 0; sz[j]; j++) row[k++] = sz[j]; row[k] = 0;
        font_draw_text(fb, st, mw, mh, wx + 20, ry + 3, row, tc);
    }

    const char* fsl[] = {"FS: HXFS3", "FS: FAT32", "FS: EXT2"};
    box(fb, st, mw, mh, wx + 14, wy + 222, 110, 22, 0x00C0C0C0);
    font_draw_text(fb, st, mw, mh, wx + 22, wy + 229, fsl[fs_type], 0x00000000);
    box(fb, st, mw, mh, wx + 132, wy + 222, 110, 22, 0x00C0C0C0);
    font_draw_text(fb, st, mw, mh, wx + 144, wy + 229, "RESCAN MBR", 0x00000000);
    box(fb, st, mw, mh, wx + 250, wy + 222, ww - 264, 22, 0x0016A34A);
    font_draw_text(fb, st, mw, mh, wx + 260, wy + 229, "WRITE & INSTALL", 0x00FFFFFF);

    if (installed_ok) font_draw_text(fb, st, mw, mh, wx + 14, wy + 252, "MBR + PARTITION WRITTEN TO DISK!", 0x00FACC15);
}
