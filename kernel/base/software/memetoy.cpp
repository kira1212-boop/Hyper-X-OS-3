#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern uint32_t style_color256(uint8_t);

static int toy_mode = 0;
static uint32_t toy_t = 0;

void memetoy_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    int32_t rx = cx - wx, ry = cy - wy;
    if (ry >= 60 && ry <= 86) {
        int m = (rx - 14) / 96;
        if (m >= 0 && m <= 3) toy_mode = m;
    }
}

void memetoy_apply_fx(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh) {
    if (toy_mode == 0 || !fb) return;
    toy_t++;
    if (toy_mode == 1) {
        for (uint32_t y = 0; y < mh - 38; y += 2)
            for (uint32_t x = 0; x < mw; x += 2) fb[y * st + x] ^= 0x00FFFFFF;
    } else if (toy_mode == 2) {
        for (uint32_t y = 0; y < mh - 38; y++) {
            uint32_t c = style_color256((uint8_t)((y + toy_t * 4) & 255));
            for (uint32_t x = 0; x < mw; x += 4) fb[y * st + x] ^= c;
        }
    } else if (toy_mode == 3) {
        for (int i = 0; i < 6; i++) {
            int32_t bx = (int32_t)((toy_t * (5 + i) + i * 130) % (mw - 120));
            int32_t by = (int32_t)((toy_t * (3 + i) + i * 70) % (mh - 80));
            font_draw_text(fb, st, mw, mh, bx, by, "HYPERNT 3.00!", 0x00FFFF00);
        }
    }
}

void memetoy_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    (void)ww; (void)wh;
    const char* modes[4] = {"NORMAL", "INVERT", "RAINBOW", "BOUNCE"};
    font_draw_text(fb, st, mw, mh, wx + 14, wy + 38, "RETRO DESKTOP VISUAL TOY (SAFE VRAM FX):", 0x00000080);
    for (int i = 0; i < 4; i++) {
        uint32_t bg = (toy_mode == i) ? 0x007C3AED : 0x00475569;
        for (int y = wy + 60; y < wy + 86; y++) for (int x = wx + 14 + i * 96; x < wx + 102 + i * 96; x++) fb[y * st + x] = bg;
        font_draw_text(fb, st, mw, mh, wx + 24 + i * 96, wy + 68, modes[i], 0x00FFFFFF);
    }
    font_draw_text(fb, st, mw, mh, wx + 14, wy + 106, "ZERO DISK ACCESS - PURE SCREEN SHADER TOY", 0x001E293B);
}
