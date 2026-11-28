#include "pal256.h"
#include <stdint.h>
extern void bmp_wp_draw_extra(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t);
#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);

static int32_t wp_id = 0, icon_tint = 0;
static bool wp_logo = true;
void wallpaper_set_id(int32_t id) { wp_id = id % 10; }
int32_t wallpaper_get_id(void) { return wp_id; }
void wallpaper_toggle_logo(void) { wp_logo = !wp_logo; }
bool wallpaper_has_logo(void) { return wp_logo; }
void wallpaper_next_icon_color(void) { icon_tint = (icon_tint + 1) & 3; }
int32_t wallpaper_get_icon_color(void) { return icon_tint; }
void wallpaper_next_theme(void) { wp_id = (wp_id + 1) % 10; }
void wallpaper_next_fit(void) {}
int32_t wallpaper_get_fit(void) { return 0; }
void wallpaper_set_custom(uint32_t* b, int32_t w, int32_t h) { (void)b;(void)w;(void)h; }
uint32_t style_color256(uint8_t i) { return (uint32_t)i * 0x010101; }

static void draw_landscape(uint32_t* fb, uint32_t st, uint32_t w, uint32_t h) {
    uint32_t hy = (h * 62) / 100;
    for (uint32_t y = 0; y < h; y++) {
        uint32_t row_c;
        if (y < hy) {
            uint32_t t = (y * 140) / (hy ? hy : 1);
            row_c = ((30 + t) << 16) | ((110 + t) << 8) | 235;
        } else if (y < hy + h / 6) {
            row_c = 0x0015803D;
        } else {
            uint32_t t = ((y - hy) * 80) / (h - hy + 1);
            row_c = (15 << 16) | ((75 + t) << 8) | (165 + t / 2);
        }
        for (uint32_t x = 0; x < w; x++) {
            uint32_t c = row_c;
            int32_t sx = (int32_t)x - (int32_t)(w * 78 / 100), sy = (int32_t)y - (int32_t)(h * 20 / 100);
            if (sx*sx + sy*sy < 950) c = 0x00FDE047;
            int32_t m1 = (int32_t)hy - (120 - (((int32_t)x - (int32_t)(w/3)) < 0 ? ((int32_t)(w/3) - (int32_t)x) : ((int32_t)x - (int32_t)(w/3))) / 2);
            if ((int32_t)y >= m1 && y < hy) c = ((int32_t)y < m1 + 26) ? 0x00F8FAFC : 0x00475569;
            fb[y * st + x] = c;
        }
    }
}

static void draw_hx_logo(uint32_t* fb, uint32_t st, uint32_t w, uint32_t h) {
    int32_t cx = (int32_t)w / 2, cy = (int32_t)h / 2 - 20;
    const uint32_t cols[4] = {0x00EF4444, 0x0022C55E, 0x003B82F6, 0x00FACC15};
    const int32_t dx[4] = {0, 22, 0, -22}, dy[4] = {-22, 0, 22, 0};
    for (int d = 0; d < 4; d++) {
        for (int32_t y = -18; y <= 18; y++) {
            int32_t sp = 18 - (y < 0 ? -y : y);
            for (int32_t x = -sp; x <= sp; x++) {
                int32_t px = cx + dx[d] + x, py = cy + dy[d] + y;
                if (px >= 0 && px < (int32_t)w && py >= 0 && py < (int32_t)h) fb[py * st + px] = cols[d];
            }
        }
    }
    for (int32_t i = -7; i <= 7; i++) {
        fb[(cy + i) * st + (cx + i)] = 0x00FFFFFF; fb[(cy - i) * st + (cx + i)] = 0x00FFFFFF;
    }
    font_draw_text(fb, st, w, h, cx - 64, cy + 46, "HYPER X OS 3.00", 0x00FFFFFF);
}

static void draw_icon(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t x, int32_t y, const char* lbl) {
    int pal = widget_get_pal_scheme();
    auto px = [&](int32_t dx, int32_t dy, uint32_t c) {
        if (y + dy >= 0 && y + dy < (int32_t)mh && x + dx >= 0 && x + dx < (int32_t)mw)
            fb[(y + dy) * st + (x + dx)] = pal256_snap(c, pal);
    };
    char c0 = *lbl, c1 = *(lbl + 1);
    uint32_t ic_ov = (icon_tint & 3)==1?0x000F766E:((icon_tint & 3)==2?0x006D28D9:((icon_tint & 3)==3?0x00B91C1C:0)); uint32_t top_c = ic_ov?ic_ov:((c0=='M')?0x000284C7:(c0=='H'&&*(lbl+5)=='B')?0x000EA5E9:(c0=='T'&&*(lbl+2)=='x')?0x003B82F6:(c0=='P'&&*(lbl+2)=='i')?0x00EC4899:(c0=='S'&&c1=='o')?0x00F59E0B:(c0=='T')?0x0010B981:(c0=='C')?0x008B5CF6:0x006366F1);
    uint32_t bot_c = (c0=='M')?0x000369A1:(c0=='H'&&*(lbl+5)=='B')?0x000369A1:(c0=='T'&&*(lbl+2)=='x')?0x001D4ED8:(c0=='P'&&*(lbl+2)=='i')?0x00BE185D:(c0=='S'&&c1=='o')?0x00B45309:(c0=='T')?0x00047857:(c0=='C')?0x005B21B6:0x003730A3;
    // 3D Drop Shadow + Extruded 3D Glass Tile (x+8..x+44, y+2..y+34)
    for (int dy=5; dy<37; dy++) for (int dx=11; dx<47; dx++) px(dx, dy, 0x00020617);
    for (int dy=2; dy<34; dy++) for (int dx=8; dx<44; dx++) {
        uint32_t c = (dy==2 || dx==8) ? 0x007DD3FC : ((dy==33 || dx==43) ? 0x000F172A : ((dy < 18) ? top_c : bot_c));
        px(dx, dy, c);
    }
    // Crisp White 3D Emblem Inside Tile
    if (c0=='M' && c1=='y') { // 3D Monitor
        for (int dy=8; dy<22; dy++) for (int dx=15; dx<37; dx++) px(dx, dy, (dy>9&&dy<20&&dx>16&&dx<36)?0x000F172A:0x00FFFFFF);
        for (int dx=21; dx<31; dx++) { px(dx, 23, 0x00E2E8F0); px(dx, 25, 0x00FFFFFF); }
    } else if (c0=='H' && *(lbl+5)=='B') { // 3D Globe
        for (int dy=-8; dy<=8; dy++) for (int dx=-8; dx<=8; dx++) if (dx*dx+dy*dy<=64) px(26+dx, 18+dy, ((dx+dy)&4)?0x004ADE80:0x00FFFFFF);
    } else if (c0=='T' && *(lbl+2)=='x') { // Document Lines
        for (int dy=8; dy<28; dy++) for (int dx=17; dx<35; dx++) px(dx, dy, 0x00FFFFFF);
        for (int r=12; r<=24; r+=4) for (int dx=19; dx<33; dx++) px(dx, r, 0x001D4ED8);
    } else if (c0=='P' && *(lbl+2)=='i') { // 3D Color Cubes
        for (int dy=9; dy<16; dy++) for (int dx=15; dx<22; dx++) { px(dx, dy, 0x00FACC15); px(dx+13, dy, 0x0038BDF8); px(dx+6, dy+10, 0x00FFFFFF); }
    } else if (c0=='S' && c1=='o') { // Audio Wave
        for (int dy=14; dy<22; dy++) for (int dx=15; dx<20; dx++) px(dx, dy, 0x00FFFFFF);
        for (int dy=10; dy<26; dy++) for (int dx=20; dx<25; dx++) px(dx, dy, 0x00FEF08A);
        for (int dy=11; dy<25; dy+=3) { px(28, dy, 0x00FFFFFF); px(32, dy, 0x00FFFFFF); }
    } else if (c0=='T') { // Terminal >_
        for (int i=0; i<5; i++) { px(16+i, 13+i, 0x00FFFFFF); px(20-i, 17+i, 0x00FFFFFF); px(24+i, 21, 0x004ADE80); }
    } else { // 3D Tech Core
        for (int dy=11; dy<25; dy++) for (int dx=19; dx<33; dx++) px(dx, dy, (dy==11||dx==19||dy==24||dx==32)?0x00FFFFFF:0x000F172A);
        for (int dy=15; dy<21; dy++) for (int dx=23; dx<29; dx++) px(dx, dy, 0x0038BDF8);
    }
    font_draw_text(fb, st, mw, mh, x + 1, y + 40, lbl, pal256_snap(0x00020617, pal));
    font_draw_text(fb, st, mw, mh, x, y + 39, lbl, pal256_snap(0x00FFFFFF, pal));
}

void wallpaper_draw(uint32_t* fb, uint32_t st, uint32_t w, uint32_t h) {
    if (wp_id == 0) draw_landscape(fb, st, w, h);
    else if (wp_id >= 2) bmp_wp_draw_extra(fb, st, w, h, wp_id);
    else {
        const uint32_t bgs[4] = {0x00008080, 0x00008080, 0x001E3A8A, 0x00064E3B};
        uint32_t bg = bgs[wp_id & 3];
        for (uint32_t y = 0; y < h; y++) for (uint32_t x = 0; x < w; x++) fb[y * st + x] = bg;
    }
    if (wp_logo) draw_hx_logo(fb, st, w, h);
    draw_icon(fb, st, w, h, 16, 18,  "My Computer");
    draw_icon(fb, st, w, h, 16, 78,  "Text Editor");
    draw_icon(fb, st, w, h, 16, 138, "Paint Studio");
    draw_icon(fb, st, w, h, 16, 198, "Sound Maker");
    draw_icon(fb, st, w, h, 16, 258, "Terminal");
    draw_icon(fb, st, w, h, 16, 318, "Customize");
    draw_icon(fb, st, w, h, 148, 18, "Sys Monitor");
    draw_icon(fb, st, w, h, 148, 78, "Resolution");
    draw_icon(fb, st, w, h, 148, 138, "BootSet");
    draw_icon(fb, st, w, h, 148, 198, "About HyperX");
    draw_icon(fb, st, w, h, 148, 258, "HyperX IDE");
    draw_icon(fb, st, w, h, 148, 318, "HyperJVM Java");
    draw_icon(fb, st, w, h, 148, 378, "Patterns");
    draw_icon(fb, st, w, h, 276, 18, "HyperBrowse");
}

int32_t desktop_icon_hit_test(int32_t cx, int32_t cy) {
    if (cx >= 148 && cx <= 204) {
        if (cy >= 18 && cy <= 68) return 26;
        if (cy >= 78 && cy <= 128) return 28;
        if (cy >= 138 && cy <= 188) return 29;
        if (cy >= 198 && cy <= 248) return 25;
        if (cy >= 258 && cy <= 308) return 30;
        if (cy >= 318 && cy <= 368) return 31;
        if (cy >= 378 && cy <= 428) return 32;
    }
    if (cx >= 276 && cx <= 346 && cy >= 18 && cy <= 68) return 33;
    if (0) {
        return 0;
    }
    if (cx < 16 || cx > 102) return 0;
    if (cy >= 18 && cy <= 68) return 1;
    if (cy >= 78 && cy <= 128) return 2;
    if (cy >= 138 && cy <= 188) return 3;
    if (cy >= 198 && cy <= 248) return 20;
    if (cy >= 258 && cy <= 308) return 19;
    if (cy >= 318 && cy <= 368) return 6;
    return 0;
}
void desktop_add_app(int32_t id) { (void)id; }
