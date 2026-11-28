#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern uint32_t style_color256(uint8_t);
extern void wallpaper_set_id(int32_t); extern void taskbar_set_grad(uint8_t); extern void startmenu_set_grad(uint8_t);
extern void taskbar_next_pos(); extern void taskbar_next_size(); extern void startmenu_toggle_style();
extern "C" void rust_beep(uint32_t,uint32_t);
extern void gui_set_visual_mode(int mode, int alpha_pct, int scale_pct);
extern void gui_apply_theme(uint8_t wp, uint8_t tb, uint8_t win, uint8_t sm, uint8_t cur, uint8_t cls, uint8_t mx);

static int t_mode = 3, target = 0, scale_pct = 100, alpha_pct = 72, nlen = 9;
static char cname[18] = "MY DESIGN";
static uint8_t c_wp=0, c_win=29, c_tb=29, c_sm=74, c_cls=196, c_max=76, c_cur=120;

static void box(uint32_t* f,uint32_t s,int32_t x,int32_t y,int32_t w,int32_t h,uint32_t c){for(int32_t yy=y;yy<y+h;yy++)for(int32_t xx=x;xx<x+w;xx++)f[yy*s+xx]=c;}
static void grad(uint32_t* f,uint32_t s,int32_t x,int32_t y,int32_t w,int32_t h,uint8_t b){for(int32_t yy=0;yy<h;yy++)box(f,s,x,y+yy,w,1,style_color256((uint8_t)(b+(yy*16)/(h>0?h:1))));}
static void u16s(char* o,int* p,int v){if(v>=100)o[(*p)++]='0'+(v/100);if(v>=10)o[(*p)++]='0'+((v/10)%10);o[(*p)++]='0'+(v%10);}

extern "C" int c_ata_write_sector(uint32_t, const uint8_t*);
extern "C" int c_ata_read_sector(uint32_t, uint8_t*);
extern int user_get_active(); extern void user_select_idx(int);
static bool thm_loaded = false;
static void theme_save_disk() {
    uint8_t s[512] = {'H','X','T','2',(uint8_t)t_mode,(uint8_t)c_wp,(uint8_t)c_win,(uint8_t)c_tb,(uint8_t)c_sm,(uint8_t)c_cls,(uint8_t)c_max,(uint8_t)c_cur,(uint8_t)alpha_pct,(uint8_t)scale_pct,(uint8_t)user_get_active()};
    for (int i=0; i<16; i++) s[16+i] = (uint8_t)cname[i];
    c_ata_write_sector(120, s);
}
void theme_load_disk() {
    if (thm_loaded) return; thm_loaded = true;
    uint8_t s[512];
    if (c_ata_read_sector(120, s) && s[0]=='H' && s[1]=='X' && s[2]=='T' && s[3]=='2') {
        t_mode=s[4]; c_wp=s[5]; c_win=s[6]; c_tb=s[7]; c_sm=s[8]; c_cls=s[9]; c_max=s[10]; c_cur=s[11];
        alpha_pct=s[12]; scale_pct=s[13]; user_select_idx(s[14]);
        for (int i=0; i<16; i++) cname[i] = (char)s[16+i];
        gui_set_visual_mode(t_mode, alpha_pct, scale_pct);
        gui_apply_theme(c_wp, c_tb, c_win, c_sm, c_cur, c_cls, c_max); theme_save_disk();
    }
}
void theme_on_key(char c) {
    if ((c == '\b' || c == 127) && nlen > 0) cname[--nlen] = 0;
    else if (c >= 32 && c < 127 && nlen < 15) { cname[nlen++] = c; cname[nlen] = 0; }
}

void theme_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    const char* ms[4] = {"1990 RETRO", "2000 GLASS", "CYBERPUNK", cname};
    const uint8_t mg[4] = {146, 29, 201, c_win};
    for (int i = 0; i < 4; i++) {
        int32_t bx = wx + 10 + i * 100;
        grad(fb, st, bx, wy + 34, 96, 18, mg[i]);
        if (t_mode == i) box(fb, st, bx, wy + 50, 96, 2, 0x00FACC15);
        font_draw_text(fb, st, mw, mh, bx + 6, wy + 39, ms[i], 0x00FFFFFF);
    }
    const char* tg[8] = {"WALLPAPER","WINDOW COL","TASKBAR","START BTN","CLOSE X","MAX []","CURSOR","TRANS %"};
    for (int i = 0; i < 8; i++) {
        int32_t bx = wx + 10 + (i % 4) * 100, by = wy + 56 + (i / 4) * 20;
        box(fb, st, bx, by, 96, 17, (target == i) ? 0x002563EB : 0x00334155);
        font_draw_text(fb, st, mw, mh, bx + 6, by + 5, tg[i], 0x00FFFFFF);
    }
    for (int i = 0; i < 256; i++)
        box(fb, st, wx + 10 + (i % 32) * 12, wy + 100 + (i / 32) * 9, 11, 8, style_color256((uint8_t)i));

    char sc[24] = "SCALE: "; int p = 7; u16s(sc, &p, scale_pct); sc[p++] = '%'; sc[p] = 0;
    box(fb, st, wx + 10, wy + 176, 86, 18, 0x00475569); font_draw_text(fb, st, mw, mh, wx + 16, wy + 181, "TB POS", 0x00FFFFFF);
    box(fb, st, wx + 100, wy + 176, 86, 18, 0x00475569); font_draw_text(fb, st, mw, mh, wx + 106, wy + 181, "TB SIZE", 0x00FFFFFF);
    box(fb, st, wx + 190, wy + 176, 102, 18, 0x00475569); font_draw_text(fb, st, mw, mh, wx + 196, wy + 181, "XP/COMPACT", 0x00FFFFFF);
    box(fb, st, wx + 296, wy + 176, 104, 18, 0x00059669); font_draw_text(fb, st, mw, mh, wx + 306, wy + 181, "SAVE DESIGN", 0x00FFFFFF);

    box(fb, st, wx + 10, wy + 198, 56, 18, 0x00DC2626); font_draw_text(fb, st, mw, mh, wx + 20, wy + 203, "-10%", 0x00FFFFFF);
    box(fb, st, wx + 70, wy + 198, 120, 18, 0x000F172A); font_draw_text(fb, st, mw, mh, wx + 78, wy + 203, sc, 0x0038BDF8);
    box(fb, st, wx + 194, wy + 198, 56, 18, 0x00059669); font_draw_text(fb, st, mw, mh, wx + 204, wy + 203, "+10%", 0x00FFFFFF);
    box(fb, st, wx + 256, wy + 198, 144, 18, 0x007C3AED); font_draw_text(fb, st, mw, mh, wx + 272, wy + 203, "NAME & BEEP", 0x00FFFFFF);
}

void theme_on_click(int32_t mx, int32_t my, int32_t wx, int32_t wy) {
    if (my >= wy + 34 && my <= wy + 52) {
        int m = (mx - (wx + 10)) / 100;
        if (m >= 0 && m < 4) {
            t_mode = m;
            if (m == 0) { alpha_pct = 100; gui_set_visual_mode(0, 100, scale_pct); gui_apply_theme(4, 146, 18, 146, 146, 196, 76); }
            else if (m == 1) { alpha_pct = 72; gui_set_visual_mode(1, 72, scale_pct); gui_apply_theme(0, 29, 29, 74, 120, 196, 76); }
            else if (m == 2) { alpha_pct = 84; gui_set_visual_mode(2, 84, scale_pct); gui_apply_theme(3, 201, 201, 51, 51, 201, 51); }
            else { gui_set_visual_mode(3, 100, scale_pct); gui_apply_theme(c_wp, c_tb, c_win, c_sm, c_cur, c_cls, c_max); theme_save_disk(); }
        }
        return;
    }
    if (my >= wy + 56 && my <= wy + 94) {
        int col = (mx - (wx + 10)) / 100, row = (my - (wy + 56)) / 20;
        if (col >= 0 && col < 4 && row >= 0 && row < 2) {
            target = row * 4 + col;
            if (target == 0) c_wp++; else if (target == 1) c_win += 17; else if (target == 2) c_tb += 17;
            else if (target == 3) c_sm += 19; else if (target == 4) c_cls += 19; else if (target == 5) c_max += 19;
            else if (target == 6) c_cur += 19; else { alpha_pct = (alpha_pct <= 45) ? 95 : alpha_pct - 12; gui_set_visual_mode(t_mode, alpha_pct, scale_pct); }
            gui_apply_theme(c_wp, c_tb, c_win, c_sm, c_cur, c_cls, c_max); theme_save_disk();
        }
        return;
    }
    if (mx >= wx + 10 && mx < wx + 394 && my >= wy + 100 && my < wy + 172) {
        uint8_t idx = (uint8_t)(((my - (wy + 100)) / 9) * 32 + (mx - (wx + 10)) / 12);
        if (target == 0) c_wp = idx; else if (target == 1) c_win = idx; else if (target == 2) c_tb = idx;
        else if (target == 3) c_sm = idx; else if (target == 4) c_cls = idx; else if (target == 5) c_max = idx;
        else if (target == 6) c_cur = idx; else { alpha_pct = 35 + (idx % 66); gui_set_visual_mode(t_mode, alpha_pct, scale_pct); }
        gui_apply_theme(c_wp, c_tb, c_win, c_sm, c_cur, c_cls, c_max); theme_save_disk(); return;
    }
    if (my >= wy + 176 && my <= wy + 194) {
        if (mx < wx + 98) taskbar_next_pos(); else if (mx < wx + 188) taskbar_next_size();
        else if (mx < wx + 294) startmenu_toggle_style(); else gui_apply_theme(c_wp, c_tb, c_win, c_sm, c_cur, c_cls, c_max); theme_save_disk();
        return;
    }
    if (my >= wy + 198 && my <= wy + 216) {
        if (mx < wx + 68) { scale_pct = (scale_pct > 10) ? scale_pct - 10 : 1; gui_set_visual_mode(t_mode, alpha_pct, scale_pct); }
        else if (mx >= wx + 194 && mx < wx + 252) { scale_pct = (scale_pct < 241) ? scale_pct + 10 : 250; gui_set_visual_mode(t_mode, alpha_pct, scale_pct); }
        else if (mx >= wx + 256) rust_beep(660, 45);
    }
}
