#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern "C" { int storage_has_nvme(void); int storage_has_sata(void); int storage_has_usb(void); }

static void box(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t c) {
    for (int32_t yy = y; yy < y + h; yy++) if (yy >= 0 && yy < (int32_t)mh)
        for (int32_t xx = x; xx < x + w; xx++) if (xx >= 0 && xx < (int32_t)mw) fb[yy * st + xx] = c;
}

void hxversion_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    (void)ww; (void)wh;
    box(fb, st, mw, mh, wx + 14, wy + 34, (ww - 28), 74, 0x00000080);
    int32_t cx = wx + 56, cy = wy + 71;
    const uint32_t cols[4] = {0x00EF4444, 0x0022C55E, 0x003B82F6, 0x00FACC15};
    const int32_t dx_off[4] = {0, 15, 0, -15}, dy_off[4] = {-15, 0, 15, 0};
    for (int p = 0; p < 4; p++) {
        for (int32_t dy = -12; dy <= 12; dy++) {
            int32_t sp = 12 - (dy < 0 ? -dy : dy);
            for (int32_t dx = -sp; dx <= sp; dx++)
                fb[(cy + dy_off[p] + dy) * st + (cx + dx_off[p] + dx)] = cols[p];
        }
    }
    for (int32_t i = -5; i <= 5; i++) {
        fb[(cy + i) * st + (cx + i)] = 0x00FFFFFF;
        fb[(cy - i) * st + (cx + i)] = 0x0038BDF8;
    }

    font_draw_text(fb, st, mw, mh, wx + 104, wy + 50, "HYPER X OS 3.00 [HXVERSION]", 0x00FFFFFF);
    font_draw_text(fb, st, mw, mh, wx + 104, wy + 68, "HyperNT 3.00 Monolithic Ring-0 Kernel", 0x0093C5FD);
    font_draw_text(fb, st, mw, mh, wx + 104, wy + 84, "Window Manager: HX1-0D  |  Arch: i486+", 0x00FACC15);

    box(fb, st, mw, mh, wx + 14, wy + 118, (ww - 28), 2, 0x00808080);
    font_draw_text(fb, st, mw, mh, wx + 18, wy + 130, "Logo Revision : HX-Diamond-X v3.00 (90-deg)", 0x00000000);
    font_draw_text(fb, st, mw, mh, wx + 18, wy + 148, "Filesystem    : HXFS3 + /root + PKZIP Boot", 0x00000000);
    font_draw_text(fb, st, mw, mh, wx + 18, wy + 166, storage_has_nvme() ? "Storage Bus   : NVMe + SATA + IDE + USB Live" : "Storage Bus   : SATA/IDE + CD-ROM + USB Live", 0x00000000);
    font_draw_text(fb, st, mw, mh, wx + 18, wy + 184, "Dual-OS Boot  : Hyper X OS 3.00 + HyperC JIT", 0x00000080);
    box(fb, st, mw, mh, wx + (ww / 2) - 49, wy + wh - 40, 98, 24, 0x00000080);
    font_draw_text(fb, st, mw, mh, wx + (ww / 2) - 10, wy + wh - 32, "OK", 0x00FFFFFF);
}
