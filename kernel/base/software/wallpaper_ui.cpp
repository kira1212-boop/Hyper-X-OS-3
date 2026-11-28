#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern void wallpaper_set_id(int32_t);
extern int32_t wallpaper_get_id(void);
extern void wallpaper_next_fit(void);
extern int32_t wallpaper_get_fit(void);
extern void wallpaper_toggle_logo(void);
extern bool wallpaper_has_logo(void);

static void box(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t c) {
    for (int32_t yy = y; yy < y + h; yy++) if (yy >= 0 && yy < (int32_t)mh)
        for (int32_t xx = x; xx < x + w; xx++) if (xx >= 0 && xx < (int32_t)mw) fb[yy * st + xx] = c;
}

void wallpaper_ui_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    int32_t rx = cx - wx, ry = cy - wy;
    if (ry >= 134 && ry <= 216 && rx >= 16 && rx <= 220) {
        int idx = (ry - 134) / 14;
        if (idx >= 0 && idx < 6) wallpaper_set_id(idx);
    }
    if (ry >= 134 && ry <= 160 && rx >= 236 && rx <= 410) wallpaper_toggle_logo();
    if (ry >= 170 && ry <= 196 && rx >= 236 && rx <= 410) wallpaper_next_fit();
}

void wallpaper_ui_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    (void)ww; (void)wh;
    // Retro CRT Monitor Preview Frame
    box(fb, st, mw, mh, wx + 136, wy + 34, 156, 88, 0x00808080);
    const uint32_t cols[6] = {0x00008080, 0x002B5B84, 0x0060A5FA, 0x000F172A, 0x00064E3B, 0x00334155};
    box(fb, st, mw, mh, wx + 144, wy + 40, 140, 72, cols[wallpaper_get_id() % 6]);
    if (wallpaper_has_logo()) {
        box(fb, st, mw, mh, wx + 202, wy + 64, 10, 10, 0x00EF4444);
        box(fb, st, mw, mh, wx + 214, wy + 64, 10, 10, 0x0022C55E);
        box(fb, st, mw, mh, wx + 202, wy + 76, 10, 10, 0x003B82F6);
        box(fb, st, mw, mh, wx + 214, wy + 76, 10, 10, 0x00FACC15);
    }

    box(fb, st, mw, mh, wx + 16, wy + 132, 204, 88, 0x00FFFFFF);
    const char* names[6] = {"Classic Teal 95", "ReactOS Sky Blue", "Win95 Retro Clouds", "NT4 Matrix Grid", "Emerald Workstation", "Custom Paint Canvas"};
    for (int i = 0; i < 6; i++) {
        int32_t ry = wy + 134 + i * 14;
        if (wallpaper_get_id() == i) box(fb, st, mw, mh, wx + 17, ry, 202, 13, 0x00000080);
        font_draw_text(fb, st, mw, mh, wx + 22, ry + 3, names[i], (wallpaper_get_id() == i) ? 0x00FFFFFF : 0x00000000);
    }

    box(fb, st, mw, mh, wx + 236, wy + 134, 174, 26, wallpaper_has_logo() ? 0x00000080 : 0x00808080);
    font_draw_text(fb, st, mw, mh, wx + 246, wy + 143, wallpaper_has_logo() ? "HX EMBLEM LOGO: ON" : "HX EMBLEM LOGO: OFF", 0x00FFFFFF);

    const char* fits[3] = {"DISPLAY: STRETCH", "DISPLAY: TILE", "DISPLAY: CENTER"};
    box(fb, st, mw, mh, wx + 236, wy + 170, 174, 26, 0x00008080);
    font_draw_text(fb, st, mw, mh, wx + 246, wy + 179, fits[wallpaper_get_fit() % 3], 0x00FFFFFF);
}
