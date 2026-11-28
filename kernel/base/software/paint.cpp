#include <stdint.h>
extern "C" { int c_ata_write_sector(uint32_t, const uint8_t*); int c_ata_read_sector(uint32_t, uint8_t*); }
static uint32_t saved_art[64 * 48];
#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern uint32_t style_color256(uint8_t);

static uint32_t canvas[960 * 640];
static bool p_init = false, p_down = false;
static uint32_t p_col = 0x00000000;
static int p_tool = 0, p_size = 2, sx = 0, sy = 0;

static void p_set(int x, int y, uint32_t c) {
    if (x >= 0 && x < 960 && y >= 0 && y < 640) canvas[y * 960 + x] = c;
}
static void p_dot(int cx, int cy, uint32_t c) {
    for (int dy = -p_size; dy <= p_size; dy++)
        for (int dx = -p_size; dx <= p_size; dx++) p_set(cx + dx, cy + dy, c);
}
static void p_line(int x0, int y0, int x1, int y1, uint32_t c) {
    int dx = x1 > x0 ? x1 - x0 : x0 - x1, sx = x0 < x1 ? 1 : -1;
    int dy = y1 > y0 ? y0 - y1 : y1 - y0, sy = y0 < y1 ? 1 : -1, err = dx + dy;
    for (;;) {
        p_dot(x0, y0, c);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}
static void p_cube(int x0, int y0, int x1, int y1, uint32_t c) {
    int w = x1 - x0, h = y1 - y0, d = w / 3;
    p_line(x0, y0, x0 + w, y0, c); p_line(x0 + w, y0, x0 + w, y0 + h, c);
    p_line(x0 + w, y0 + h, x0, y0 + h, c); p_line(x0, y0 + h, x0, y0, c);
    p_line(x0 + d, y0 - d, x0 + w + d, y0 - d, c); p_line(x0 + w + d, y0 - d, x0 + w + d, y0 + h - d, c);
    p_line(x0 + w + d, y0 + h - d, x0 + d, y0 + h - d, c); p_line(x0 + d, y0 + h - d, x0 + d, y0 - d, c);
    p_line(x0, y0, x0 + d, y0 - d, c); p_line(x0 + w, y0, x0 + w + d, y0 - d, c);
    p_line(x0 + w, y0 + h, x0 + w + d, y0 + h - d, c); p_line(x0, y0 + h, x0 + d, y0 + h - d, c);
}

bool paint_on_mouse(int32_t cx, int32_t cy, bool down, int32_t wx, int32_t wy) {
    if (!p_init) { p_init = true; for (int i = 0; i < 960 * 640; i++) canvas[i] = 0x00FFFFFF; }
    if (!down) { p_down = false; return false; }
    int32_t rx = cx - wx, ry = cy - wy;
    if (ry >= 28 && ry <= 44) {
        int t = (rx - 10) / 38;
        if (t >= 0 && t <= 6) p_tool = t;
        else if (t == 7) p_size = (p_size >= 4) ? 1 : p_size + 1;
        else if (t == 8) { for (int i = 0; i < 960 * 640; i++) canvas[i] = 0x00FFFFFF; }
        else if (t == 9) { for (int y=0;y<48;y++) for (int x=0;x<64;x++) saved_art[y*64+x]=canvas[y*4*960+x*4]; }
        else if (t == 10) { for (int y=0;y<192;y++) for (int x=0;x<256;x++) canvas[y*960+x]=saved_art[(y/4)*64+(x/4)]; }
        return true;
    }
    if (ry >= 46 && ry <= 64 && rx >= 10 && rx <= 394) {
        p_col = style_color256((uint8_t)(((rx - 10) * 255) / 384));
        return true;
    }
    int px = rx - 10, py = ry - 68;
    if (px >= 0 && px < 960 && py >= 0 && py < 640) {
        if (!p_down) { p_down = true; sx = px; sy = py; }
        if (p_tool == 0) { p_line(sx, sy, px, py, p_col); sx = px; sy = py; }
        else if (p_tool == 1) { p_line(sx, sy, px, py, 0x00FFFFFF); sx = px; sy = py; }
        else if (p_tool == 2) p_line(sx, sy, px, py, p_col);
        else if (p_tool == 3) { p_line(sx, sy, px, sy, p_col); p_line(px, sy, px, py, p_col); p_line(px, py, sx, py, p_col); p_line(sx, py, sx, sy, p_col); }
        else if (p_tool == 4) { int r = px > sx ? px - sx : sx - px; for (int a = -r; a <= r; a++) for (int b = -r; b <= r; b++) if (a*a + b*b <= r*r && a*a + b*b >= (r-2)*(r-2)) p_dot(sx + a, sy + b, p_col); }
        else if (p_tool == 5) p_cube(sx, sy, px, py, p_col);
        else if (p_tool == 6) { p_line(sx, sy - 20, sx + 14, sy + 18, p_col); p_line(sx + 14, sy + 18, sx - 20, sy - 5, p_col); p_line(sx - 20, sy - 5, sx + 20, sy - 5, p_col); p_line(sx + 20, sy - 5, sx - 14, sy + 18, p_col); p_line(sx - 14, sy + 18, sx, sy - 20, p_col); }
        return true;
    }
    return false;
}

void paint_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    if (!p_init) { p_init = true; for (int i = 0; i < 960 * 640; i++) canvas[i] = 0x00FFFFFF; }
    const char* tools[11] = {"BRSH", "ERAS", "LINE", "RECT", "CIRC", "CUBE", "STAR", "SIZE", "CLR!", "SAVE", "OPEN"};
    for (int i = 0; i < 11; i++)
        font_draw_text(fb, st, mw, mh, wx + 10 + i * 38, wy + 32, tools[i], (p_tool == i) ? 0x00000080 : 0x001E293B);
    for (int32_t y = wy + 46; y < wy + 62; y++) if (y >= 0 && y < (int32_t)mh)
        for (int32_t x = wx + 10; x < wx + 394 && x < wx + ww - 10; x++) if (x >= 0 && x < (int32_t)mw)
            fb[y * st + x] = style_color256((uint8_t)(((x - (wx + 10)) * 255) / 384));
    int32_t cw = ww - 20, ch = wh - 78;
    if (cw > 960) cw = 960; if (ch > 640) ch = 640;
    for (int32_t y = 0; y < ch; y++) if (wy + 68 + y >= 0 && wy + 68 + y < (int32_t)mh)
        for (int32_t x = 0; x < cw; x++) if (wx + 10 + x >= 0 && wx + 10 + x < (int32_t)mw)
            fb[(wy + 68 + y) * st + (wx + 10 + x)] = canvas[y * 960 + x];
}
