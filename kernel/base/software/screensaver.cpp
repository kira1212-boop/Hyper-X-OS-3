#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern "C" uint32_t sys_get_ticks(void);

static bool ss_active = false;
static uint32_t last_idle_tick = 0, ss_sec = 60, ss_mode = 0;
static int32_t bx = 180, by = 140, vx = 3, vy = 2;

void ss_reset_idle(void) {
    last_idle_tick = sys_get_ticks();
    ss_active = false;
}

bool ss_is_active(void) {
    uint32_t now = sys_get_ticks();
    if (last_idle_tick == 0) { last_idle_tick = now; return false; }
    if (!ss_active && ss_sec > 0 && (now - last_idle_tick) >= ss_sec * 100U) ss_active = true;
    return ss_active;
}

void ss_render_fullscreen(uint32_t* fb, uint32_t st, uint32_t w, uint32_t h) {
    for (uint32_t y = 0; y < h; y++) for (uint32_t x = 0; x < w; x++) fb[y * st + x] = 0x00020617;
    if (ss_mode == 0) {
        bx += vx; by += vy;
        if (bx <= 8 || bx >= (int32_t)w - 156) vx = -vx;
        if (by <= 8 || by >= (int32_t)h - 32) vy = -vy;
        for (int32_t y = by; y < by + 26; y++) for (int32_t x = bx; x < bx + 148; x++) fb[y * st + x] = 0x00000080;
        font_draw_text(fb, st, w, h, bx + 12, by + 9, "HYPER X OS 3.00", 0x0038BDF8);
    } else {
        uint32_t t = sys_get_ticks() / 3;
        for (int i = 0; i < 40; i++) {
            uint32_t sx = ((i * 97 + t * 5) % (w - 4));
            uint32_t sy = ((i * 53 + t * 3) % (h - 4));
            fb[sy * st + sx] = 0x00FFFFFF; fb[sy * st + sx + 1] = 0x0038BDF8;
        }
    }
}

bool screensaver_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    int32_t rx = cx - wx, ry = cy - wy;
    if (ry >= 52 && ry <= 78) {
        if (rx >= 16 && rx <= 166) {
            if (ss_sec == 15) ss_sec = 30; else if (ss_sec == 30) ss_sec = 60;
            else if (ss_sec == 60) ss_sec = 300; else if (ss_sec == 300) ss_sec = 0; else ss_sec = 15;
            ss_reset_idle(); return true;
        }
        if (rx >= 176 && rx <= 316) { ss_mode = (ss_mode + 1) & 1; return true; }
        if (rx >= 326 && rx <= 416) { ss_active = true; return true; }
    }
    return false;
}

void screensaver_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    (void)ww; (void)wh;
    const char* tl = (ss_sec == 15) ? "WAIT: 15 SEC" : (ss_sec == 30) ? "WAIT: 30 SEC" : (ss_sec == 60) ? "WAIT: 1 MIN" : (ss_sec == 300) ? "WAIT: 5 MIN" : "WAIT: OFF";
    for (int y = wy + 52; y < wy + 78; y++) for (int x = wx + 16; x < wx + 166; x++) fb[y * st + x] = 0x00000080;
    font_draw_text(fb, st, mw, mh, wx + 26, wy + 61, tl, 0x00FFFFFF);
    for (int y = wy + 52; y < wy + 78; y++) for (int x = wx + 176; x < wx + 316; x++) fb[y * st + x] = 0x000F766E;
    font_draw_text(fb, st, mw, mh, wx + 186, wy + 61, ss_mode ? "FX: STARFIELD" : "FX: BOUNCE HX", 0x00FFFFFF);
    for (int y = wy + 52; y < wy + 78; y++) for (int x = wx + 326; x < wx + 416; x++) fb[y * st + x] = 0x0016A34A;
    font_draw_text(fb, st, mw, mh, wx + 338, wy + 61, "PREVIEW", 0x00FFFFFF);
}

void ss_tick(void) { (void)ss_is_active(); }
extern "C" int c_ata_is_ready(void) { return 1; }
bool ss_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) { return screensaver_on_click(cx, cy, wx, wy); }
void ss_draw_settings(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) { screensaver_draw(fb, st, mw, mh, wx, wy, ww, wh); }
