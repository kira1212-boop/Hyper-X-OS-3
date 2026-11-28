extern void theme_save_disk(void);
extern void taskbar_next_grad(void); extern void taskbar_next_size(void);
#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern void wallpaper_next_theme(void);
extern void wallpaper_set_id(int32_t);
extern int32_t wallpaper_get_id(void);
extern void wallpaper_toggle_logo(void);
extern bool wallpaper_has_logo(void);
extern void wallpaper_next_icon_color(void);
extern int32_t wallpaper_get_icon_color(void);
extern void taskbar_next_pos(void);
extern int32_t taskbar_get_pos(void);

static int tb_cidx = 0, win_cidx = 0, dragged_wp = -1;
uint32_t hex_get_tb_color(void) { const uint32_t c[4] = {0x00C0C0C0, 0x0093C5FD, 0x00A7F3D0, 0x00CBD5E1}; return c[tb_cidx & 3]; }
uint32_t hex_get_win_color(void) { const uint32_t c[4] = {0x00000080, 0x000F766E, 0x006D28D9, 0x00B91C1C}; return c[win_cidx & 3]; }
void styles_set_drag_wp(int id) { dragged_wp = id; }

bool styles_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    int32_t rx = cx - wx, ry = cy - wy;
    if (rx >= 16 && rx <= 360) {
        if (ry >= 44 && ry <= 68)   { tb_cidx = (tb_cidx + 1) & 3; return true; }
        if (ry >= 76 && ry <= 100)  { wallpaper_next_theme(); return true; }
        if (ry >= 108 && ry <= 132) { wallpaper_toggle_logo(); return true; }
        if (ry >= 140 && ry <= 164) { wallpaper_next_icon_color(); return true; }
        if (ry >= 172 && ry <= 196) { taskbar_next_pos(); theme_save_disk(); return true; }
        if (ry >= 204 && ry <= 228) { win_cidx = (win_cidx + 1) & 3; return true; }
        if (ry >= 236 && ry <= 274) {
            if (dragged_wp >= 0) { wallpaper_set_id(dragged_wp); dragged_wp = -1; }
            else wallpaper_next_theme();
            return true;
        }
    }
    return false;
}

void styles_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    (void)ww; (void)wh;
    const char* tbn[4] = {"TASKBAR COLOR : CLASSIC SILVER", "TASKBAR COLOR : SKY BLUE", "TASKBAR COLOR : MINT GREEN", "TASKBAR COLOR : SLATE GRAY"};
    const char* wpn[6] = {"WALLPAPER     : RETRO LANDSCAPE", "WALLPAPER     : CLASSIC TEAL", "WALLPAPER     : PHOTO 1 (BMP)", "WALLPAPER     : PHOTO 2 (BMP)", "WALLPAPER     : PHOTO 3 (BMP)", "WALLPAPER     : PHOTO 4 (BMP)"};
    const char* icn[4] = {"ICON COLORS   : CLASSIC NAVY", "ICON COLORS   : TEAL BADGE", "ICON COLORS   : VIOLET BADGE", "ICON COLORS   : CRIMSON BADGE"};
    const char* psn[4] = {"TASKBAR POS   : BOTTOM", "TASKBAR POS   : TOP", "TASKBAR POS   : LEFT", "TASKBAR POS   : RIGHT"};
    const char* wcn[4] = {"WINDOW COLOR  : CLASSIC NAVY", "WINDOW COLOR  : DEEP TEAL", "WINDOW COLOR  : ROYAL VIOLET", "WINDOW COLOR  : CRIMSON RED"};
    const char* rows[6] = {tbn[tb_cidx & 3], wpn[wallpaper_get_id() % 6], wallpaper_has_logo() ? "WALLPAPER LOGO: ON (HX DIAMOND)" : "WALLPAPER LOGO: OFF", icn[wallpaper_get_icon_color() & 3], psn[taskbar_get_pos() & 3], wcn[win_cidx & 3]};
    for (int i = 0; i < 6; i++) {
        int32_t y0 = wy + 44 + i * 32;
        for (int32_t y = y0; y < y0 + 24; y++) for (int32_t x = wx + 16; x < wx + 360; x++) fb[y * st + x] = 0x00000080;
        font_draw_text(fb, st, mw, mh, wx + 24, y0 + 8, rows[i], 0x00FFFFFF);
    }
    for (int32_t y = wy + 236; y < wy + 274; y++) for (int32_t x = wx + 16; x < wx + 360; x++) fb[y * st + x] = (dragged_wp >= 0) ? 0x0016A34A : 0x000F172A;
    font_draw_text(fb, st, mw, mh, wx + 24, wy + 251, (dragged_wp >= 0) ? "DROP READY! CLICK TO APPLY BMP" : "DRAG .BMP FROM MY COMPUTER HERE", 0x0038BDF8);
}
