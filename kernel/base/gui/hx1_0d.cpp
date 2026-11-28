#include <stdint.h>
extern void hxqemu_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void hxqemu_on_click(int32_t,int32_t,int32_t,int32_t); extern void hxqemu_on_key(char);

extern void hypercs_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void hypercs_on_click(int32_t,int32_t,int32_t,int32_t); extern void hypercs_on_key(char);

extern void temple_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void temple_on_click(int32_t,int32_t,int32_t,int32_t); extern void temple_on_key(char);

extern "C" void classicube_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern "C" void classicube_on_click(int32_t,int32_t,int32_t,int32_t); extern "C" void classicube_on_key(char);

extern void retro_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void retro_on_click(int32_t,int32_t,int32_t,int32_t); extern void retro_on_key(char);

extern void usbmnt_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void usbmnt_on_click(int32_t,int32_t,int32_t,int32_t);
extern void voxel_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void voxel_on_click(int32_t,int32_t,int32_t,int32_t); extern void voxel_on_key(char);

extern void condot_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void condot_on_click(int32_t,int32_t,int32_t,int32_t);
extern void fw_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void fw_on_click(int32_t,int32_t,int32_t,int32_t); extern void fw_on_key(char);
extern void ww_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void ww_on_click(int32_t,int32_t,int32_t,int32_t);
extern void hxpa_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern void hypercc_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void hypercc_on_click(int32_t,int32_t,int32_t,int32_t); extern void hypercc_on_key(char);

extern void hypercc_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void hypercc_on_click(int32_t,int32_t,int32_t,int32_t); extern void hypercc_on_key(char);
#include "pal256.h"
extern int widget_get_pal_scheme(void);
#include <stdint.h>
extern void freedoom_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool freedoom_on_click(int32_t,int32_t,int32_t,int32_t);

extern void patterns_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool patterns_on_click(int32_t,int32_t,int32_t,int32_t);

extern void digital_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool digital_on_click(int32_t,int32_t,int32_t,int32_t);

extern void hx_ide_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern bool hx_ide_on_click(int32_t,int32_t,int32_t,int32_t);
extern uint32_t hex_get_win_color(void);
extern void styles_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool styles_on_click(int32_t,int32_t,int32_t,int32_t);
#include <stdint.h>
extern void freedoom_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool freedoom_on_click(int32_t,int32_t,int32_t,int32_t);

extern void patterns_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool patterns_on_click(int32_t,int32_t,int32_t,int32_t);

extern void digital_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool digital_on_click(int32_t,int32_t,int32_t,int32_t);

extern void hx_ide_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern bool hx_ide_on_click(int32_t,int32_t,int32_t,int32_t);
extern uint32_t hex_get_win_color(void);
extern void resolution_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void resolution_on_click(int32_t,int32_t,int32_t,int32_t);
extern void bootset_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void bootset_on_click(int32_t,int32_t,int32_t,int32_t);
#include <stdint.h>
extern void freedoom_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool freedoom_on_click(int32_t,int32_t,int32_t,int32_t);

extern void patterns_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool patterns_on_click(int32_t,int32_t,int32_t,int32_t);

extern void digital_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool digital_on_click(int32_t,int32_t,int32_t,int32_t);

extern void hx_ide_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern bool hx_ide_on_click(int32_t,int32_t,int32_t,int32_t);
extern uint32_t hex_get_win_color(void);
extern void font_set_clip_box(int32_t,int32_t);
#include <stdint.h>
extern void freedoom_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool freedoom_on_click(int32_t,int32_t,int32_t,int32_t);

extern void patterns_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool patterns_on_click(int32_t,int32_t,int32_t,int32_t);

extern void digital_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool digital_on_click(int32_t,int32_t,int32_t,int32_t);

extern void hx_ide_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern bool hx_ide_on_click(int32_t,int32_t,int32_t,int32_t);
extern uint32_t hex_get_win_color(void);
extern void sysmon_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
#include <stdint.h>
extern void freedoom_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool freedoom_on_click(int32_t,int32_t,int32_t,int32_t);

extern void patterns_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool patterns_on_click(int32_t,int32_t,int32_t,int32_t);

extern void digital_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool digital_on_click(int32_t,int32_t,int32_t,int32_t);

extern void hx_ide_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern bool hx_ide_on_click(int32_t,int32_t,int32_t,int32_t);
extern uint32_t hex_get_win_color(void);
extern void font_set_clip(int32_t);
#include <stdint.h>
extern void freedoom_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool freedoom_on_click(int32_t,int32_t,int32_t,int32_t);

extern void patterns_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool patterns_on_click(int32_t,int32_t,int32_t,int32_t);

extern void digital_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool digital_on_click(int32_t,int32_t,int32_t,int32_t);

extern void hx_ide_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern bool hx_ide_on_click(int32_t,int32_t,int32_t,int32_t);
extern uint32_t hex_get_win_color(void);
extern void hxversion_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
#include <stdint.h>
extern void freedoom_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool freedoom_on_click(int32_t,int32_t,int32_t,int32_t);

extern void patterns_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool patterns_on_click(int32_t,int32_t,int32_t,int32_t);

extern void digital_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool digital_on_click(int32_t,int32_t,int32_t,int32_t);

extern void hx_ide_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern bool hx_ide_on_click(int32_t,int32_t,int32_t,int32_t);
extern uint32_t hex_get_win_color(void);
extern void wallpaper_ui_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void wallpaper_ui_on_click(int32_t,int32_t,int32_t,int32_t);
#include "../software/screensaver.h"
#include <stdint.h>
extern void freedoom_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool freedoom_on_click(int32_t,int32_t,int32_t,int32_t);

extern void patterns_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool patterns_on_click(int32_t,int32_t,int32_t,int32_t);

extern void digital_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern bool digital_on_click(int32_t,int32_t,int32_t,int32_t);

extern void hx_ide_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern bool hx_ide_on_click(int32_t,int32_t,int32_t,int32_t);
extern uint32_t hex_get_win_color(void);
extern void diskmgr_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void diskmgr_on_click(int32_t,int32_t,int32_t,int32_t);
extern void memetoy_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void memetoy_on_click(int32_t,int32_t,int32_t,int32_t);
#include "hx1_0d.h"

extern void font_draw_text(uint32_t*, uint32_t, uint32_t, uint32_t, int32_t, int32_t, const char*, uint32_t);
extern uint32_t style_color256(uint8_t);
extern void fileman_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern void texteditor_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern void paint_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern void theme_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern void user_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern void netmgr_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern void terminal_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern void soundmaker_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern void installer_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern void soundmaker_on_click(int32_t,int32_t,int32_t,int32_t);
extern bool fileman_on_click(int32_t,int32_t,int32_t,int32_t,int32_t);
extern bool texteditor_on_click(int32_t,int32_t,int32_t,int32_t);
extern bool paint_on_mouse(int32_t,int32_t,bool,int32_t,int32_t);
extern void theme_on_click(int32_t,int32_t,int32_t,int32_t);
extern void user_on_click(int32_t,int32_t,int32_t,int32_t);
extern void netmgr_on_click(int32_t,int32_t,int32_t,int32_t);
extern bool installer_on_click(int32_t,int32_t,int32_t,int32_t);

static HX1Window wm_wins[12];
static int wm_z[12];
static int wm_count = 0, wm_drag = -1, wm_dox = 0, wm_doy = 0, wm_paint_win = -1, wm_res = -1, wm_rmode = 0;

static void wm_rect(uint32_t* d, uint32_t st, uint32_t gw, uint32_t gh, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t col) {
    for (int32_t yy = y; yy < y + h; yy++) if (yy >= 0 && yy < (int32_t)gh)
        for (int32_t xx = x; xx < x + w; xx++) if (xx >= 0 && xx < (int32_t)gw) d[yy * st + xx] = col;
}

static void wm_grad(uint32_t* d, uint32_t st, uint32_t gw, uint32_t gh, int32_t x, int32_t y, int32_t w, int32_t h, uint8_t base) {
    for (int32_t yy = 0; yy < h; yy++) if (y + yy >= 0 && y + yy < (int32_t)gh) {
        uint32_t c = style_color256((uint8_t)(base + (yy * 14) / (h > 0 ? h : 1)));
        for (int32_t xx = x; xx < x + w; xx++) if (xx >= 0 && xx < (int32_t)gw) d[(y + yy) * st + xx] = c;
    }
}

static const char* wm_title(int32_t app) {
    if (app == 1) return "MY COMPUTER [HX1-0D]";
    if (app == 2) return "TEXT EDIT [HX1-0D]";
    if (app == 3) return "PAINT [HX1-0D]";
    if (app == 6) return "CUSTOMIZE HYPER X OS";
    if (app == 30) return "HYPER X STUDIO IDE";
    if (app == 31) return "HYPER-JVM 32 [JAVA / DIGITAL.JAR]";
    if (app == 32) return "PATTERNS [BIN / HEX CUBES]";
    if (app == 33) return "NETSURF 3.11 [E1000] 1.0 [DOOMGENERIC]";
    if (app == 7) return "INSTALL HYPERNT 3.00";
    if (app == 15) return "USERS & LOGON";
    if (app == 18) return "NETWORK [E1000]";
    if (app == 19) return "TERMINAL [GCC-I386]";
    if (app == 20) return "SOUND MAKER 1.00";
    if (app == 21) return "USB & PARTITION FORMATTER";
    if (app == 22) return "RETRO DESKTOP TOY";
    if (app == 23) return "SCREEN SAVER SETTINGS";
    if (app == 24) return "WALLPAPER & HX EMBLEM";
    if (app == 25) return "ABOUT HYPER X OS [HXVERSION]";
    if (app == 26) return "SYSTEM MONITOR [CPU / RAM / GPU]";
    if (app == 27) return "HEX THEME & RESOLUTION CFG";
    if (app == 28) return "DISPLAY RESOLUTION";
    if (app == 29) return "BOOTSET SOUND CONFIG";
    if (app == 34) return "CONNECTING DOTS [INFINITE]";
    if (app == 35) return "FLYING WARFARE [ARCADE]";
    if (app == 36) return "WORLD WAR [STRATEGY]";
    if (app == 37) return "HXPA RUNTIME [C++/JAVA]";
    if (app == 38) return "HYPERCC C/C++ COMPILER";
    if (app == 39) return "USB DRIVE MOUNTER";
    if (app == 40) return "HYPERCRAFT VOXEL 3D";
    if (app == 41) return "RETRO ARCADE [SNAKE/INVADERS/BREAKOUT]";
    if (app == 42) return "CLASSICUBE [MINECRAFT CLASSIC]";
    if (app == 43) return "TEMPLE ORACLE [KJV BIBLE & HOLYC]";
    if (app == 44) return "HYPERC STUDIO (.HC)";
    if (app == 45) return "HX-QEMU [HYPER-C OS EMULATOR]";
    return "HX1-0D WINDOW";
}

void hx1_0d_init(void) { wm_count = 0; wm_drag = -1; wm_paint_win = -1; for (int i = 0; i < 12; i++) wm_wins[i].active = false; }
void hx1_0d_close_all(void) { hx1_0d_init(); }

int32_t hx1_0d_focused_app(void) {
    for (int i = wm_count - 1; i >= 0; i--)
        if (wm_wins[wm_z[i]].active && !wm_wins[wm_z[i]].minimized) return wm_wins[wm_z[i]].app_id;
    return 0;
}

void hx1_0d_open(int32_t app_id, uint32_t scr_w, uint32_t scr_h) {
    (void)scr_w; (void)scr_h;
    if (app_id == 11) app_id = 19;
    for (int i = 0; i < wm_count; i++) {
        int id = wm_z[i];
        if (wm_wins[id].active && wm_wins[id].app_id == app_id) {
            wm_wins[id].minimized = false;
            for (int k = i; k < wm_count - 1; k++) wm_z[k] = wm_z[k + 1];
            wm_z[wm_count - 1] = id;
            return;
        }
    }
    for (int i = 0; i < 12; i++) if (!wm_wins[i].active) {
        int32_t off = (wm_count * 22) % 132;
        wm_wins[i] = {true, false, false, app_id, 110 + off, 42 + off, 430, 272, 110 + off, 42 + off, 430, 272};
        wm_z[wm_count++] = i;
        return;
    }
}

int hx1_0d_cursor_mode(int32_t cx, int32_t cy) {
    if (wm_res != -1) return wm_rmode;
    for (int i = wm_count - 1; i >= 0; i--) {
        HX1Window* w = &wm_wins[wm_z[i]];
        if (!w->active || w->minimized || w->maximized) continue;
        bool rx = (cx >= w->x + w->w - 8 && cx <= w->x + w->w + 4 && cy >= w->y && cy <= w->y + w->h + 4);
        bool by = (cy >= w->y + w->h - 8 && cy <= w->y + w->h + 4 && cx >= w->x && cx <= w->x + w->w + 4);
        if (rx && by) return 3;
        if (rx) return 1;
        if (by) return 2;
        if (cx >= w->x && cx <= w->x + w->w && cy >= w->y && cy <= w->y + w->h) return 0;
    }
    return 0;
}

bool hx1_0d_handle_mouse(int32_t cx, int32_t cy, bool down, bool prev_down, uint32_t gw, uint32_t gh, int32_t tp, int32_t tt) {
    if (!down) { wm_drag = -1; wm_res = -1; wm_paint_win = -1; paint_on_mouse(cx, cy, false, 0, 0); return false; }
    if (wm_res != -1) { HX1Window* w = &wm_wins[wm_res]; if (wm_rmode & 1) { int32_t nw = cx - w->x; if (nw >= 240 && w->x + nw <= (int32_t)gw) w->w = nw; } if (wm_rmode & 2) { int32_t nh = cy - w->y; if (nh >= 160 && w->y + nh <= (int32_t)gh) w->h = nh; } return true; }
    if (wm_drag != -1) {
        int32_t nx = cx - wm_dox, ny = cy - wm_doy;
        if (nx < 0) nx = 0; if (ny < 0) ny = 0;
        if (nx > (int32_t)gw - 80) nx = (int32_t)gw - 80;
        if (ny > (int32_t)gh - 40) ny = (int32_t)gh - 40;
        wm_wins[wm_drag].x = nx; wm_wins[wm_drag].y = ny;
        return true;
    }
    if (wm_paint_win != -1 && wm_wins[wm_paint_win].active) {
        paint_on_mouse(cx, cy, true, wm_wins[wm_paint_win].x, wm_wins[wm_paint_win].y);
        return true;
    }
    if (down && !prev_down) {
        for (int i = wm_count - 1; i >= 0; i--) {
            int id = wm_z[i]; HX1Window* w = &wm_wins[id];
            if (!w->active || w->minimized || cx < w->x || cx > w->x + w->w || cy < w->y || cy > w->y + w->h) continue;
            for (int k = i; k < wm_count - 1; k++) wm_z[k] = wm_z[k + 1];
            wm_z[wm_count - 1] = id;
            if (!w->maximized) {
                int cm = hx1_0d_cursor_mode(cx, cy);
                if (cm > 0) { wm_res = id; wm_rmode = cm; return true; }
            }
            if (cy <= w->y + 28) {
                if (cx >= w->x + w->w - 24) { w->active = false; wm_count--; return true; }
                if (cx >= w->x + w->w - 46) {
                    if (!w->maximized) {
                        w->ox = w->x; w->oy = w->y; w->ow = w->w; w->oh = w->h;
                        w->x = (tp == 2) ? tt + 50 : 0; w->y = (tp == 1) ? tt : 0;
                        w->w = (int32_t)gw - ((tp >= 2) ? tt + 50 : 0);
                        w->h = (int32_t)gh - 38;
                        w->maximized = true;
                    } else {
                        w->x = w->ox; w->y = w->oy; w->w = w->ow; w->h = w->oh; w->maximized = false;
                    }
                    return true;
                }
                if (cx >= w->x + w->w - 68) { w->minimized = true; return true; }
                if (!w->maximized) { wm_drag = id; wm_dox = cx - w->x; wm_doy = cy - w->y; }
                return true;
            }
            if (w->app_id == 1) fileman_on_click(cx, cy, w->x, w->y, w->w);
            else if (w->app_id == 2) texteditor_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 3) { wm_paint_win = id; paint_on_mouse(cx, cy, true, w->x, w->y); }
            else if (w->app_id == 6) styles_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 30) hx_ide_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 31) digital_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 32) patterns_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 33) freedoom_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 7) installer_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 15) user_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 18) netmgr_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 20) soundmaker_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 28) resolution_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 29) bootset_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 21) diskmgr_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 22) memetoy_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 23) ss_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 24) wallpaper_ui_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 34) condot_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 35) fw_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 36) ww_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 38) hypercc_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 39) usbmnt_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 40) voxel_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 41) retro_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 42) classicube_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 43) temple_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 44) hypercs_on_click(cx, cy, w->x, w->y);
            else if (w->app_id == 45) hxqemu_on_click(cx, cy, w->x, w->y);
            return true;
        }
    }
    return false;
}

void hx1_0d_render_all(uint32_t* d, uint32_t st, uint32_t gw, uint32_t gh, int visual_mode, int alpha_pct, uint8_t win_grad, uint8_t max_grad, uint8_t cls_grad) {
    (void)visual_mode; (void)alpha_pct;
    font_draw_text(d, st, gw, gh, (int32_t)gw - 178, 28, "WM: HX1-0D Active", 0x00FACC15);
    for (int i = 0; i < wm_count; i++) {
        HX1Window* w = &wm_wins[wm_z[i]];
        if (!w->active || w->minimized) continue;
        bool focused = (i == wm_count - 1);
        wm_rect(d, st, gw, gh, w->x - 2, w->y - 2, w->w + 4, w->h + 4, 0x00000000);
        wm_rect(d, st, gw, gh, w->x - 2, w->y - 2, w->w + 3, 1, 0x00DFDFDF);
        wm_rect(d, st, gw, gh, w->x - 2, w->y - 2, 1, w->h + 3, 0x00DFDFDF);
        wm_rect(d, st, gw, gh, w->x - 1, w->y - 1, w->w + 1, 1, 0x00FFFFFF);
        wm_rect(d, st, gw, gh, w->x - 1, w->y - 1, 1, w->h + 1, 0x00FFFFFF);
        wm_rect(d, st, gw, gh, w->x - 1, w->y + w->h, w->w + 2, 1, 0x00808080);
        wm_rect(d, st, gw, gh, w->x + w->w, w->y - 1, 1, w->h + 2, 0x00808080);
        wm_rect(d, st, gw, gh, w->x, w->y, w->w, w->h, pal256_snap(0x00DCE6F2, widget_get_pal_scheme()));
        wm_rect(d, st, gw, gh, w->x + 3, w->y + 3, w->w - 6, 11, pal256_snap(focused ? hex_get_win_color() : 0x0094A3B8, widget_get_pal_scheme())); wm_rect(d, st, gw, gh, w->x + 3, w->y + 14, w->w - 6, 11, pal256_snap(focused ? ((hex_get_win_color() >> 1) & 0x007F7F7F) : 0x0064748B, widget_get_pal_scheme()));
        font_draw_text(d, st, gw, gh, w->x + 8, w->y + 10, wm_title(w->app_id), focused ? 0x00FFFFFF : 0x00C0C0C0);
        int32_t bx[3] = {w->x + w->w - 66, w->x + w->w - 46, w->x + w->w - 24};
        const char* bl[3] = {"_", "+", "X"};
        for (int b = 0; b < 3; b++) {
            wm_rect(d, st, gw, gh, bx[b], w->y + 5, 18, 17, 0x00000000);
            wm_rect(d, st, gw, gh, bx[b], w->y + 5, 17, 1, 0x00FFFFFF);
            wm_rect(d, st, gw, gh, bx[b], w->y + 5, 1, 16, 0x00FFFFFF);
            wm_rect(d, st, gw, gh, bx[b] + 1, w->y + 6, 15, 7, pal256_snap(b==2 ? 0x00F87171 : 0x0093C5FD, widget_get_pal_scheme())); wm_rect(d, st, gw, gh, bx[b] + 1, w->y + 13, 15, 7, pal256_snap(b==2 ? 0x00DC2626 : 0x002563EB, widget_get_pal_scheme()));
            font_draw_text(d, st, gw, gh, bx[b] + 5, w->y + 9, bl[b], 0x00FFFFFF);
        }
        wm_rect(d, st, gw, gh, w->x+4, w->y+27, w->w-8, w->h-31, 0x00808080);
        wm_rect(d, st, gw, gh, w->x+5, w->y+28, w->w-9, w->h-32, 0x00FFFFFF);
        wm_rect(d, st, gw, gh, w->x+5, w->y+28, w->w-10, w->h-33, 0x00C0C0C0);
        wm_rect(d, st, gw, gh, w->x+4, w->y+27, w->w-8, w->h-31, 0x00808080);
        wm_rect(d, st, gw, gh, w->x+5, w->y+28, w->w-9, w->h-32, 0x00FFFFFF);
        wm_rect(d, st, gw, gh, w->x+5, w->y+28, w->w-10, w->h-33, 0x00C0C0C0);
        font_set_clip_box(w->x + w->w - 8, w->y + w->h - 6);
        if (w->app_id == 1) fileman_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 2) texteditor_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 3) paint_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 6) styles_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 30) hx_ide_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 31) digital_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 32) patterns_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 33) freedoom_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 15) user_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 18) netmgr_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 19) terminal_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 20) soundmaker_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 21) diskmgr_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 22) memetoy_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 23) ss_draw_settings(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 24) wallpaper_ui_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 25) hxversion_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 26) sysmon_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 28) resolution_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 29) bootset_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 34) condot_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 35) fw_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 36) ww_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 37) hxpa_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 38) hypercc_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 39) usbmnt_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 40) voxel_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 41) retro_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 42) classicube_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 43) temple_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 44) hypercs_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else if (w->app_id == 45) hxqemu_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        else installer_draw(d, st, gw, gh, w->x, w->y, w->w, w->h);
        font_set_clip_box(99999, 99999);
        font_set_clip_box(99999, 99999);
    }
}

int hx1_0d_tb_count(void) {
    int c = 0; for (int i = 0; i < 12; i++) if (wm_wins[i].active) c++; return c;
}
const char* hx1_0d_tb_title(int slot, bool* is_focused) {
    int c = 0;
    for (int i = 0; i < 12; i++) if (wm_wins[i].active) {
        if (c == slot) { if (is_focused) *is_focused = (wm_count > 0 && wm_z[wm_count - 1] == i && !wm_wins[i].minimized); return wm_title(wm_wins[i].app_id); }
        c++;
    }
    return "";
}
void hx1_0d_tb_activate(int slot) {
    int c = 0;
    for (int i = 0; i < 12; i++) if (wm_wins[i].active) {
        if (c == slot) {
            if (wm_count > 0 && wm_z[wm_count - 1] == i && !wm_wins[i].minimized) wm_wins[i].minimized = true;
            else {
                wm_wins[i].minimized = false;
                for (int k = 0; k < wm_count; k++) if (wm_z[k] == i) {
                    for (int m = k; m < wm_count - 1; m++) wm_z[m] = wm_z[m + 1];
                    wm_z[wm_count - 1] = i; break;
                }
            }
            return;
        }
        c++;
    }
}
