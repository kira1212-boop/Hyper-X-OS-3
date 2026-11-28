#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern void gui_set_ui_scale(int32_t pct);
static int res_idx = 4, sc_idx = 1;
void resolution_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    int32_t rx = cx - wx, ry = cy - wy;
    if (ry >= 58 && ry <= 84) {
        int i = (rx - 14) / 76;
        if (i >= 0 && i <= 4) {
            res_idx = i;
            const int32_t sc[5] = {75, 90, 100, 115, 100};
            gui_set_ui_scale(*(sc + i));
        }
    }
    if (ry >= 112 && ry <= 138) {
        int i = (rx - 14) / 92;
        if (i >= 0 && i <= 3) {
            sc_idx = i;
            const int32_t pct[4] = {75, 100, 125, 150};
            gui_set_ui_scale(*(pct + i));
        }
    }
}
void resolution_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    (void)ww; (void)wh;
    const char* lbls[5] = {"800x600", "1024x768", "1280x720", "1366x768", "AUTO FIT"};
    const char* slbls[4] = {"75%", "100%", "125%", "150%"};
    font_draw_text(fb, st, mw, mh, wx + 14, wy + 38, "1. DISPLAY RESOLUTION PRESET:", 0x00000080);
    for (int i = 0; i < 5; i++) {
        uint32_t bg = (res_idx == i) ? 0x001D4ED8 : 0x0064748B;
        for (int y = wy + 58; y < wy + 84; y++) for (int x = wx + 14 + i * 76; x < wx + 86 + i * 76; x++) *(fb + y * st + x) = bg;
        font_draw_text(fb, st, mw, mh, wx + 18 + i * 76, wy + 67, *(lbls + i), 0x00FFFFFF);
    }
    font_draw_text(fb, st, mw, mh, wx + 14, wy + 94, "2. GLOBAL UI SCALE (WINDOWS, ICONS, TASKBAR):", 0x00000080);
    for (int i = 0; i < 4; i++) {
        uint32_t bg = (sc_idx == i) ? 0x0015803D : 0x0064748B;
        for (int y = wy + 112; y < wy + 138; y++) for (int x = wx + 14 + i * 92; x < wx + 98 + i * 92; x++) *(fb + y * st + x) = bg;
        font_draw_text(fb, st, mw, mh, wx + 36 + i * 92, wy + 121, *(slbls + i), 0x00FFFFFF);
    }
    font_draw_text(fb, st, mw, mh, wx + 14, wy + 152, "ACTIVE: 32-BIT LINEAR VBE FRAMEBUFFER", 0x000F172A);
}
