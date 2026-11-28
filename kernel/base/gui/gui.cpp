extern int taskbar_is_dnd(void);
extern void hxqemu_on_key(char);
extern void hypercs_on_key(char);
extern void temple_on_key(char);
#include <stdint.h>
extern "C" void classicube_on_mouse(int32_t,int32_t,uint8_t);
extern "C" void classicube_on_key(char);
extern void retro_on_key(char);
extern void voxel_on_key(char);
extern void fw_on_key(char); extern void hypercc_on_key(char);
#include <stdint.h>
extern "C" void rust_beep(uint32_t, uint32_t);
extern bool boot_setup_is_active(void); extern bool boot_setup_tick(void); extern void boot_setup_on_key(char); extern bool boot_setup_on_click(int32_t,int32_t,uint32_t,uint32_t); extern void boot_setup_draw(uint32_t*,uint32_t,uint32_t,uint32_t);
#include <stdint.h>
#include "pal256.h"
extern void widget_update_hover(int32_t, int32_t);
extern bool widget_on_click(int32_t, int32_t, int32_t, int32_t);
extern void widget_draw_panel(uint32_t*, uint32_t, uint32_t, uint32_t);
extern int widget_get_pal_scheme(void);
extern void hyperbrowse_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void hyperbrowse_on_key(char); extern bool hyperbrowse_on_click(int32_t,int32_t,int32_t,int32_t);
extern void freedoom_on_key(char);
extern void hx_ide_on_key(char);
extern void fileman_on_key(char);
extern void hex_theme_on_key(char);
#include "../software/screensaver.h"
#include <stdint.h>
extern void memetoy_apply_fx(uint32_t*,uint32_t,uint32_t,uint32_t);
#include "hx1_0d.h"
extern "C" { void* rust_kmalloc(unsigned long); void c_system_reboot(void); }
extern int32_t taskbar_get_thick();
extern "C" void c_kernel_boot_hyperos(void);
#include <stdint.h>
#include <stdint.h>
extern "C" void user_sync_primary(const char*, const char*);
extern void theme_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void theme_on_key(char); extern void theme_on_click(int32_t,int32_t,int32_t,int32_t); extern void theme_load_disk();
extern void netmgr_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void netmgr_on_click(int32_t,int32_t,int32_t,int32_t);
extern void terminal_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void terminal_on_key(char);
extern void user_on_key(char); extern void user_on_click(int32_t,int32_t,int32_t,int32_t);
extern void soundmaker_on_key(char);
#include <stdint.h>
extern void soundmaker_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t); extern void soundmaker_on_click(int32_t,int32_t,int32_t,int32_t); extern void soundmaker_tick(void);
#include <stdint.h>
#include <stdint.h>
#include <stdint.h>
#include <stddef.h>
extern void font_draw_text(uint32_t*, uint32_t, uint32_t, uint32_t, int32_t, int32_t, const char*, uint32_t);
extern uint32_t style_color256(uint8_t);
extern void wallpaper_draw(uint32_t*, uint32_t, uint32_t, uint32_t); extern void wallpaper_next_theme(); extern void wallpaper_set_id(int32_t); extern int32_t wallpaper_get_id(); extern int32_t desktop_icon_hit_test(int32_t, int32_t);
extern void taskbar_draw(uint32_t*, uint32_t, uint32_t, uint32_t); extern int taskbar_hit_test(int32_t, int32_t, uint32_t, uint32_t);
extern void taskbar_next_grad(); extern void taskbar_next_pos(); extern void taskbar_next_size(); extern int32_t taskbar_get_pos(); static uint8_t cur_grad=120; static int32_t vol=80, brt=100, fx[4]={50,180,320,90}; static bool fish=false;
extern "C" void rust_beep_old(uint32_t f, uint32_t ms) {
    if (!f) { for (uint32_t d = 0; d < ms * 900U; d++) __asm__ volatile("outb %%al, $0x80" :: "a"((uint8_t)0)); return; }
    uint32_t div = 1193180U / f;
    __asm__ volatile("outb %0, $0x43" :: "a"((uint8_t)0xB6));
    __asm__ volatile("outb %0, $0x42" :: "a"((uint8_t)(div & 0xFF)));
    __asm__ volatile("outb %0, $0x42" :: "a"((uint8_t)(div >> 8)));
    uint8_t v; __asm__ volatile("inb $0x61, %0" : "=a"(v));
    __asm__ volatile("outb %0, $0x61" :: "a"((uint8_t)(v | 3)));
    for (uint32_t d = 0; d < ms * 900U; d++) __asm__ volatile("outb %%al, $0x80" :: "a"((uint8_t)0));
    __asm__ volatile("outb %0, $0x61" :: "a"((uint8_t)(v & 0xFC)));
} extern void startmenu_set_grad(uint8_t); extern void startmenu_next_grad(); extern void startmenu_toggle_style(); extern void taskbar_set_grad(uint8_t); extern uint8_t taskbar_get_grad();
extern void texteditor_on_key(char); extern void texteditor_draw(uint32_t*, uint32_t, uint32_t, uint32_t, int32_t, int32_t, int32_t, int32_t); extern bool texteditor_on_click(int32_t, int32_t, int32_t, int32_t);
extern void fileman_draw(uint32_t*, uint32_t, uint32_t, uint32_t, int32_t, int32_t, int32_t, int32_t); extern bool fileman_on_click(int32_t, int32_t, int32_t, int32_t, int32_t);
extern void paint_draw(uint32_t*, uint32_t, uint32_t, uint32_t, int32_t, int32_t, int32_t, int32_t); extern bool paint_on_mouse(int32_t, int32_t, bool, int32_t, int32_t);
extern void user_draw(uint32_t*, uint32_t, uint32_t, uint32_t, int32_t, int32_t, int32_t, int32_t);
extern void installer_draw(uint32_t*, uint32_t, uint32_t, uint32_t, int32_t, int32_t, int32_t, int32_t); extern bool installer_on_click(int32_t, int32_t, int32_t, int32_t);

static uint32_t *g_fb=0, *g_buf=0, g_w=1024, g_h=768, g_st=1024, g_ram=0, g_disk=0;
static bool logged_in = false, os_installed = false, edit_pass = true;
static char u_name[16] = "ADMIN", u_pass[16] = "", in_pass[16] = "";
static int un_l = 5, up_l = 0, ip_l = 0, login_theme = 0;
extern void user_load_disk(); extern void user_save_disk(); extern int user_get_count(); extern const char* user_get_name(int); extern const char* user_get_pass(int); extern int user_get_active(); extern void user_select_idx(int);
extern "C" bool gui_is_installed() { return os_installed; }
extern "C" void gui_mark_installed_boot() { os_installed = true; }
static bool cap=false, dirty=true;
extern "C" void gui_liveboot_enter() { logged_in = true; os_installed = false; dirty = true; }
extern "C" void gui_sync_login_user(const char* n) { int i=0; while(n[i]&&i<15){u_name[i]=n[i];i++;} u_name[i]=0; un_l=i; u_pass[0]=0; up_l=0; in_pass[0]=0; ip_l=0; edit_pass=true; }
extern "C" void gui_set_installed() { os_installed = true; logged_in = false; edit_pass = true; const char* s = user_get_name(0); int i=0; while(s[i]&&i<15){u_name[i]=s[i];i++;} u_name[i]=0; un_l=i; }
static char login_err[32] = "";
extern "C" int c_ata_write_sector(uint32_t, const uint8_t*); extern "C" void boot_setup_reopen(void);
extern "C" void gui_delete_os(void) { uint8_t z[512]={0}; c_ata_write_sector(0,z); c_ata_write_sector(1,z); c_ata_write_sector(2048U,z); c_ata_write_sector(50200U,z); os_installed=false; logged_in=false; login_err[0]=0; boot_setup_reopen(); dirty=true; }

static void try_login() {
    if (!os_installed) { logged_in = true; return; }
    const char* saved = user_get_pass(user_get_active());
    if (saved[0] != 0) {
        int i = 0; bool ok = true;
        while (saved[i] || u_pass[i]) { if (saved[i] != u_pass[i]) { ok = false; break; } i++; }
        if (!ok) {
            const char* e = "WRONG PASSWORD! ACCESS DENIED";
            int k = 0; while (e[k]) { login_err[k] = e[k]; k++; } login_err[k] = 0;
            u_pass[0] = 0; up_l = 0; edit_pass = true; return;
        }
    } else if (up_l > 0) {
        user_sync_primary(u_name, u_pass);
    }
    login_err[0] = 0; logged_in = true; user_save_disk();
}

static int32_t mouse_pct=125;
static uint8_t win_grad=29, max_grad=76, cls_grad=196, style_target=0;
struct Win { bool a, m; int32_t app, x, y, w, h, sx, sy, sw, sh; };
static Win* wins=0; static int *z=0, wc=0, drag=-1, dox=0, doy=0;
static uint8_t pbtn=0; static int32_t cx=512, cy=384;

static int visual_mode = 3, ui_alpha_pct = 72, ui_scale_pct = 100;
int gui_get_scale_pct() { return ui_scale_pct; }
int gui_get_visual_mode() { return visual_mode; }
int gui_get_alpha_pct() { return ui_alpha_pct; }
void gui_set_visual_mode(int mode, int alpha_pct, int scale_pct) {
    ui_alpha_pct = alpha_pct;
    visual_mode = mode; ui_scale_pct = (scale_pct < 1) ? 1 : ((scale_pct > 250) ? 250 : scale_pct);
    if (mode == 0) { wallpaper_set_id(4); taskbar_set_grad(146); win_grad = 18; startmenu_set_grad(146); }
    else if (mode == 1) { wallpaper_set_id(0); taskbar_set_grad(29); win_grad = 29; startmenu_set_grad(74); }
    else if (mode == 2) { wallpaper_set_id(3); taskbar_set_grad(201); win_grad = 201; startmenu_set_grad(51); }
    dirty = true;
}
void gui_set_part_color(int part, uint8_t idx) {
    if (idx == 255) {
        if (part == 1) win_grad += 17; else if (part == 4) cls_grad += 19; else if (part == 5) max_grad += 19; else if (part == 9) cur_grad += 19;
    } else {
        if (part == 0) wallpaper_set_id(idx); else if (part == 1) win_grad = idx; else if (part == 2) taskbar_set_grad(idx);
        else if (part == 3) startmenu_set_grad(idx); else if (part == 4) cls_grad = idx; else if (part == 5) max_grad = idx; else if (part == 9) cur_grad = idx;
    }
    dirty = true;
}
static void alpha_rect(uint32_t* d, int32_t sx, int32_t sy, int32_t w, int32_t h, uint32_t c, uint32_t a) {
    uint32_t ia = 256 - a, sr = (c >> 16) & 255, sg = (c >> 8) & 255, sb = c & 255;
    for (int32_t y = sy; y < sy + h; y++) if (y >= 0 && y < (int32_t)g_h)
        for (int32_t x = sx; x < sx + w; x++) if (x >= 0 && x < (int32_t)g_w) {
            uint32_t bg = d[y * g_st + x];
            d[y * g_st + x] = ((((sr * a + ((bg >> 16) & 255) * ia) >> 8) << 16) | (((sg * a + ((bg >> 8) & 255) * ia) >> 8) << 8) | ((sb * a + (bg & 255) * ia) >> 8));
        }
}
static void alpha_grad_rect(uint32_t* d, int32_t sx, int32_t sy, int32_t w, int32_t h, uint8_t base, uint32_t a) {
    for (int32_t y = 0; y < h; y++)
        alpha_rect(d, sx, sy + y, w, 1, style_color256((uint8_t)(base + (y * 18) / (h > 0 ? h : 1))), a);
}
static void rect(uint32_t* d, int32_t sx, int32_t sy, int32_t w, int32_t h, uint32_t c) {
    for (int32_t y=sy; y<sy+h; y++) if (y>=0 && y<(int32_t)g_h)
        for (int32_t x=sx; x<sx+w; x++) if (x>=0 && x<(int32_t)g_w) d[y*g_st+x]=c;
}
static void grad_rect(uint32_t* d, int32_t sx, int32_t sy, int32_t w, int32_t h, uint8_t base) {
    for (int32_t y=0; y<h; y++) rect(d, sx, sy+y, w, 1, style_color256((uint8_t)(base + (y*16)/(h>0?h:1))));
}
extern void terminal_on_key(char); extern void terminal_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern void theme_on_key(char); extern void theme_load_disk();
extern void theme_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern void theme_on_click(int32_t,int32_t,int32_t,int32_t);
void gui_apply_theme(uint8_t wp, uint8_t tb, uint8_t win, uint8_t sm, uint8_t cur, uint8_t cls, uint8_t mx) {
    wallpaper_set_id(wp); taskbar_set_grad(tb); win_grad = win;
    startmenu_set_grad(sm); cur_grad = cur; cls_grad = cls; max_grad = mx; dirty = true;
}
static int ff_tab = 0, ff_fetched = -1;
static char ff_lines[8][48] = {0};
static void open_app(int32_t a) { hx1_0d_open(a, g_w, g_h); return;
    for (int i=0; i<wc; i++) if (wins[z[i]].a && wins[z[i]].app==a) {
        int id=z[i]; for (int k=i; k<wc-1; k++) z[k]=z[k+1]; z[wc-1]=id; return;
    }
    for (int i=0; i<8; i++) if (!wins[i].a) {
        int32_t o=(wc*24)%120, ww=(a==5)?648:420, wh=(a==5)?436:265;
        wins[i]={true,false,a,90+o,50+o,ww,wh,90+o,50+o,ww,wh}; z[wc++]=i; return;
    }
}
static int32_t old_cx = -1, old_cy = -1;
static void draw_arrow_cursor(uint32_t*, int32_t, int32_t);
static void blit_cursor_only(int32_t nx, int32_t ny) {
    if (!g_buf || !g_fb) return;
    if (old_cx >= 0) {
        for (int r = 0; r < 16; r++) {
            int32_t py = old_cy + r; if (py < 0 || py >= (int32_t)g_h) continue;
            for (int c = 0; c < 12; c++) {
                int32_t px = old_cx + c; if (px >= 0 && px < (int32_t)g_w) g_fb[py * g_st + px] = g_buf[py * g_st + px];
            }
        }
    }
    draw_arrow_cursor(g_fb, nx, ny);
    old_cx = nx; old_cy = ny;
}
extern "C" void gui_install_tick(uint32_t cur, uint32_t tot) {
    if (!g_fb) return;
    int32_t bx = g_w / 2 - 140, by = g_h / 2 + 86, bw = (tot > 0) ? (int32_t)((cur * 280) / tot) : 0;
    for (int y = by; y < by + 16; y++) for (int x = bx; x < bx + 280; x++) g_fb[y * g_st + x] = (x < bx + bw) ? 0x0022C55E : 0x00334155;
}

static void draw_arrow_cursor(uint32_t* dst, int32_t mx, int32_t my) {
    int cm = hx1_0d_cursor_mode(mx, my);
    if (cm == 1) { rect(dst, mx-7, my-1, 15, 3, 0x00FFFFFF); rect(dst, mx-5, my, 11, 1, 0x00000000); return; }
    if (cm == 2) { rect(dst, mx-1, my-7, 3, 15, 0x00FFFFFF); rect(dst, mx, my-5, 1, 11, 0x00000000); return; }
    if (cm == 3) { for (int i=-6; i<=6; i++) { rect(dst, mx+i-1, my+i-1, 3, 3, 0x00FFFFFF); rect(dst, mx+i, my+i, 1, 1, 0x00000000); } return; }
    static const uint16_t mask[16] = {0x8000,0xC000,0xE000,0xF000,0xF800,0xFC00,0xFE00,0xFF00,0xFF80,0xFFC0,0xFE00,0xEF00,0xCF00,0x8780,0x0780,0x0300};
    static const uint16_t fill[16] = {0x0000,0x4000,0x6000,0x7000,0x7800,0x7C00,0x7E00,0x7F00,0x7F80,0x7C00,0x6C00,0x4600,0x0600,0x0300,0x0300,0x0000};
    for (int r = 0; r < 16; r++) {
        int32_t py = my + r; if (py < 0 || py >= (int32_t)g_h) continue;
        uint32_t gcol = style_color256((uint8_t)(cur_grad + r * 2));
        for (int c = 0; c < 12; c++) {
            int32_t px = mx + c; if (px < 0 || px >= (int32_t)g_w) continue;
            uint16_t bit = 0x8000 >> c;
            if (fill[r] & bit) dst[py * g_st + px] = pal256_snap(gcol, widget_get_pal_scheme());
            else if (mask[r] & bit) dst[py * g_st + px] = 0x000F172A;
        }
    }
}
extern void netsurf_on_key(char);
extern void netsurf_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern void netsurf_on_click(int32_t,int32_t,int32_t,int32_t,int32_t);
extern void netmgr_on_key(char);
extern void netmgr_draw(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,int32_t,int32_t);
extern void netmgr_on_click(int32_t,int32_t,int32_t,int32_t);
extern "C" void c_system_shutdown(void);
extern "C" void c_system_reboot(void);
static int power_mode = 0; // 0=none, 1=saving->shutdown, 2=saving->reboot, 3=sleep
void gui_trigger_power(int mode) {
    if (mode == 4) { logged_in = false; dirty = true; return; } // Logout
    power_mode = mode; dirty = true;
}
static void draw_power_overlay(uint32_t* d) {
    if (power_mode == 0) return;
    rect(d, 0, 0, g_w, g_h, (power_mode == 3) ? 0x00020617 : 0x00000080);
    if (power_mode == 3) {
        font_draw_text(d, g_st, g_w, g_h, g_w/2 - 120, g_h/2 - 8, "HYPER X OS SLEEP MODE - CLICK OR PRESS KEY", 0x0038BDF8);
        return;
    }
    rect(d, g_w/2 - 190, g_h/2 - 55, 380, 110, 0x00C0C0C0);
    rect(d, g_w/2 - 186, g_h/2 - 51, 372, 22, 0x00000080);
    font_draw_text(d, g_st, g_w, g_h, g_w/2 - 178, g_h/2 - 44, "HyperNT 3.00 Session Manager", 0x00FFFFFF);
    font_draw_text(d, g_st, g_w, g_h, g_w/2 - 140, g_h/2 - 12, "Saving your settings & /root data...", 0x00000000);
    for (int p = 0; p <= 320; p += 16) {
        rect(d, g_w/2 - 160, g_h/2 + 16, p, 18, 0x00000080);
        for (uint32_t y = 0; y < g_h; y++) for (uint32_t x = 0; x < g_w; x++) g_fb[y * g_st + x] = d[y * g_st + x];
        rust_beep(0, 15);
    }
    if (power_mode == 1) c_system_shutdown();
    else if (power_mode == 2) c_system_reboot();
}
static void redraw() {
    theme_load_disk();
    if (!dirty) return;
    dirty = false;
    uint32_t* d = g_buf ? g_buf : g_fb;
    if (!boot_setup_is_active()) wallpaper_draw(d, g_st, g_w, g_h);
    
    if(fish) for(int f=0;f<4;f++){rect(d,fx[f],110+f*85,18,10,style_color256(f*55+15)); rect(d,fx[f]-5,112+f*85,5,6,style_color256(f*55+15));}
    hx1_0d_render_all(d, g_st, g_w, g_h, visual_mode, ui_alpha_pct, win_grad, max_grad, cls_grad);
    for (int i=0; i<0; i++) {
        Win* w = &wins[z[i]]; if (!w->a) continue;
        if (visual_mode == 0) {
            rect(d, w->x-2, w->y-2, w->w+4, w->h+4, 0x00FFFFFF);
            rect(d, w->x, w->y, w->w+2, w->h+2, 0x00475569);
            rect(d, w->x, w->y, w->w, w->h, 0x00CBD5E1);
            grad_rect(d, w->x+2, w->y+2, w->w-4, 26, win_grad);
        } else if (visual_mode == 1) {
            alpha_rect(d, w->x, w->y, w->w, w->h, 0x00F8FAFC, (uint32_t)((ui_alpha_pct * 255) / 100));
            alpha_grad_rect(d, w->x, w->y, w->w, 30, win_grad, 220);
        } else {
            rect(d, w->x, w->y, w->w, w->h, (visual_mode == 2) ? 0x000F172A : 0x00F1F5F9);
            grad_rect(d, w->x, w->y, w->w, 30, win_grad);
        }
        const char* ttl = "HXOS3 APP";
        if(w->app==1)ttl="FILES"; else if(w->app==2)ttl="TEXT EDIT"; else if(w->app==3)ttl="PAINT"; else if(w->app==4)ttl="3D CUBE";
        else if(w->app==5)ttl="HYPERBROWSE WAD"; else if(w->app==6)ttl="SETTINGS & STYLE 256"; else if(w->app==7)ttl="INSTALL HXOS3";
        else if(w->app==11)ttl="TERMINAL"; else if(w->app==12)ttl="FIREFOX.EXE"; else if(w->app==14)ttl="HYPERIDE";
        else if(w->app==15)ttl="USERS & INSTALL"; else if(w->app==16)ttl="BAD APPLE!!"; else if(w->app==17)ttl="HYPERBROWSE"; else if(w->app==18)ttl="NETWORK & ETHERNET"; else if(w->app==19)ttl="XTERM + GCC-I386"; else if(w->app==20)ttl="SOUND MAKER 1.00";
        font_draw_text(d, g_st, g_w, g_h, w->x+10, w->y+11, ttl, 0x00FFFFFF);
        
        grad_rect(d, w->x+w->w-50, w->y+5, 20, 20, max_grad);
        grad_rect(d, w->x+w->w-25, w->y+5, 20, 20, cls_grad);
        if (w->app==1) fileman_draw(d,g_st,g_w,g_h,w->x,w->y,w->w,w->h);
        else if (w->app==2) texteditor_draw(d,g_st,g_w,g_h,w->x,w->y,w->w,w->h);
        else if (w->app==3) paint_draw(d,g_st,g_w,g_h,w->x,w->y,w->w,w->h);
        else if (w->app==6) theme_draw(d,g_st,g_w,g_h,w->x,w->y,w->w,w->h);
        else if (w->app==8) { rect(d,w->x+12,w->y+42,w->w-24,w->h-54,0x00052E16); for(int s=0;s<6;s++) rect(d,w->x+40+s*18,w->y+90,14,14,0x0022C55E); rect(d,w->x+190,w->y+90,14,14,0x00EF4444); }
        else if (w->app==9) { rect(d,w->x+16,w->y+40,w->w-32,32,0x000F172A); font_draw_text(d,g_st,g_w,g_h,w->x+24,w->y+52,"256 * 23 = 5888",0x0038BDF8); for(int b=0;b<12;b++) rect(d,w->x+16+(b%4)*52,w->y+82+(b/4)*32,46,26,0x00334155); }
        else if (w->app==15) user_draw(d,g_st,g_w,g_h,w->x,w->y,w->w,w->h);
        else if (w->app==18) netmgr_draw(d,g_st,g_w,g_h,w->x,w->y,w->w,w->h);
        else if (w->app==33) hyperbrowse_draw(d,g_st,g_w,g_h,w->x,w->y,w->w,w->h);
        else if (w->app==19) terminal_draw(d,g_st,g_w,g_h,w->x,w->y,w->w,w->h);
        else if (w->app==20) soundmaker_draw(d,g_st,g_w,g_h,w->x,w->y,w->w,w->h);
        else if (w->app==10) { rect(d,w->x+8,w->y+36,w->w-16,w->h-44,0x00020617); for(int m=0;m<18;m++) rect(d,w->x+16+m*20,w->y+44+((m*17)&63),6,48,0x0022C55E); }
        else installer_draw(d,g_st,g_w,g_h,w->x,w->y,w->w,w->h);
    }
    memetoy_apply_fx(d, g_st, g_w, g_h);
    taskbar_draw(d, g_st, g_w, g_h);
    int br_lvl = widget_get_brightness();
    if (br_lvl < 100) {
        uint32_t mul = (uint32_t)br_lvl;
        for (uint32_t yy = 0; yy < g_h; yy++) {
            uint32_t* row = d + yy * g_st;
            for (uint32_t xx = 0; xx < g_w; xx++) {
                uint32_t c = *(row + xx);
                uint32_t r = (((c >> 16) & 0xFF) * mul) / 100U;
                uint32_t gr = (((c >> 8) & 0xFF) * mul) / 100U;
                uint32_t b = ((c & 0xFF) * mul) / 100U;
                *(row + xx) = (r << 16) | (gr << 8) | b;
            }
        }
    }
    if (!taskbar_is_dnd()) widget_draw_panel(d, g_st, g_w, g_h);
    if (ss_is_active()) ss_render_fullscreen(d, g_st, g_w, g_h); 
    if (boot_setup_is_active()) { boot_setup_draw(d, g_st, g_w, g_h); } else if (!logged_in) {
        if (login_theme != 0) rect(d, 0, 0, g_w, g_h, style_color256((uint8_t)login_theme));
        rect(d,g_w/2-212,g_h/2-117,424,234,0x00FFFFFF); rect(d,g_w/2-210,g_h/2-115,422,232,0x00404040); rect(d,g_w/2-210,g_h/2-115,420,230,0x00C0C0C0);
        rect(d,g_w/2-207,g_h/2-112,414,12,0x0060A5FA); rect(d,g_w/2-207,g_h/2-100,414,12,0x001D4ED8);
        font_draw_text(d,g_st,g_w,g_h,g_w/2-198,g_h/2-104,os_installed?"HyperNT 3.00 - SYSTEM LOGIN":"HyperNT 3.00 - LIVE LOGIN",0x00FFFFFF);
        font_draw_text(d,g_st,g_w,g_h,g_w/2-190,g_h/2-74,"USERNAME:",0x00000000);
        rect(d,g_w/2-191,g_h/2-61,212,26,0x00404040); rect(d,g_w/2-190,g_h/2-60,210,24,(!edit_pass)?0x00FEF08A:0x00FFFFFF);
        font_draw_text(d,g_st,g_w,g_h,g_w/2-182,g_h/2-52,u_name[0]?u_name:"ADMIN",0x00000000);
        font_draw_text(d,g_st,g_w,g_h,g_w/2-190,g_h/2-33,"PASSWORD:",0x00000000);
        rect(d,g_w/2-191,g_h/2-21,212,26,0x00404040); rect(d,g_w/2-190,g_h/2-20,210,24,(edit_pass)?0x00FEF08A:0x00FFFFFF);
        char msk[16]={0}; int ml=os_installed?up_l:(ip_l>up_l?ip_l:up_l); for(int m=0;m<ml&&m<15;m++)msk[m]='*';
        font_draw_text(d,g_st,g_w,g_h,g_w/2-182,g_h/2-12,msk,0x00000000);
        rect(d,g_w/2-190,g_h/2+16,100,26,0x00FFFFFF); rect(d,g_w/2-189,g_h/2+17,99,25,0x00404040); rect(d,g_w/2-189,g_h/2+17,98,24,0x00008080);
        font_draw_text(d,g_st,g_w,g_h,g_w/2-160,g_h/2+25,"ENTER",0x00FFFFFF);
        rect(d,g_w/2-80,g_h/2+16,100,26,0x00FFFFFF); rect(d,g_w/2-79,g_h/2+17,99,25,0x00404040); rect(d,g_w/2-79,g_h/2+17,98,24,0x00000080);
        font_draw_text(d,g_st,g_w,g_h,g_w/2-50,g_h/2+25,"THEME",0x00FFFFFF);
        for (int t=0; t<8; t++) { rect(d,g_w/2-191+t*26,g_h/2+51,24,16,0x00404040); rect(d,g_w/2-190+t*26,g_h/2+52,22,14,style_color256((uint8_t)(t*31+36))); }
        font_draw_text(d,g_st,g_w,g_h,g_w/2-190,g_h/2+78,login_err[0]?login_err:(os_installed?"SELECT USER & ENTER PASS":"LIVE MODE: CLICK ENTER"),login_err[0]?0x00DC2626:0x00000000);
        rect(d,g_w/2+34,g_h/2-78,162,174,0x00404040); rect(d,g_w/2+35,g_h/2-77,160,172,0x00E2E8F0);
        font_draw_text(d,g_st,g_w,g_h,g_w/2+45,g_h/2-69,"USERS LIST",0x00000080);
        for (int u=0; u<user_get_count() && u<4; u++) {
            int32_t by = g_h/2 - 52 + u * 28;
            rect(d,g_w/2+43,by,144,22,(u==user_get_active())?0x00000080:0x0064748B);
            font_draw_text(d,g_st,g_w,g_h,g_w/2+52,by+7,user_get_name(u),0x00FFFFFF);
        }
        rect(d,g_w/2+43,g_h/2+66,144,22,0x00DC2626); font_draw_text(d,g_st,g_w,g_h,g_w/2+68,g_h/2+73,"DELETE OS",0x00FFFFFF);
    }
    draw_power_overlay(d);
    if (!cap) { draw_arrow_cursor(d, cx, cy); old_cx = cx; old_cy = cy; }
    if (g_buf) {
        brt = widget_get_brightness();
        uint32_t s = (brt * 256) / 100;
        for (uint32_t y = 0; y < g_h; y++) {
            uint32_t sy = (ui_scale_pct == 100) ? y : ((y * 100) / (uint32_t)ui_scale_pct);
            for (uint32_t x = 0; x < g_w; x++) {
                uint32_t sx = (ui_scale_pct == 100) ? x : ((x * 100) / (uint32_t)ui_scale_pct);
                if (sy >= g_h || sx >= g_w) { g_fb[y * g_st + x] = 0x000F172A; continue; }
                uint32_t p = g_buf[sy * g_st + sx];
                if (ui_scale_pct < 100 && sx + 1 < g_w && sy + 1 < g_h) {
                    uint32_t p2 = g_buf[sy * g_st + sx + 1], p3 = g_buf[(sy + 1) * g_st + sx];
                    if (p2 == 0x00FFFFFF || p3 == 0x00FFFFFF) p = 0x00FFFFFF;
                    else if (p2 == 0x000F172A || p3 == 0x000F172A) p = 0x000F172A;
                }
                g_fb[y * g_st + x] = ((((p >> 16) & 255) * s >> 8) << 16) | ((((p >> 8) & 255) * s >> 8) << 8) | (((p & 255) * s) >> 8);
            }
        }
    }
}
extern "C" void gui_force_redraw(void) { dirty = true; redraw(); }
extern "C" uint32_t* gui_get_fb(uint32_t* st, uint32_t* w, uint32_t* h) { *st=g_st; *w=g_w; *h=g_h; return g_fb; }
extern "C" void cpp_gui_set_hw_info(uint32_t r, uint32_t s) { g_ram=r; g_disk=s; }
extern "C" void cpp_gui_render(uint32_t* fb, uint32_t w, uint32_t h, uint32_t p, uint32_t) {
    g_fb=fb; g_w=w; g_h=h; g_st=p/4; rust_kmalloc(65536); g_buf=(uint32_t*)rust_kmalloc(h*p);
    hx1_0d_init(); dirty=true; static bool u_init=false; if(!u_init){u_init=true; user_load_disk(); if(os_installed){const char* s=user_get_name(0);int i=0;while(s[i]&&i<15){u_name[i]=s[i];i++;}u_name[i]=0;un_l=i;}} redraw();
}
extern "C" void cpp_gui_on_key(char c) { if (ss_is_active()) { if (power_mode == 3) { power_mode = 0; dirty = true; redraw(); return; } ss_reset_idle(); dirty = true; redraw(); return; } if (power_mode == 3) { power_mode = 0; dirty = true; redraw(); return; } ss_reset_idle();
    dirty=true;
    if (boot_setup_is_active()) { boot_setup_on_key(c); dirty = true; redraw(); return; }
    if (!logged_in) {
        if (c == '\t') { edit_pass = !edit_pass; }
        else if (c == '\n' || c == '\r') { try_login(); }
        else if (c == '\b' || c == 127) {
            if (!edit_pass && un_l > 0) u_name[--un_l] = 0;
            else { if (up_l > 0) u_pass[--up_l] = 0; if (ip_l > 0) in_pass[--ip_l] = 0; }
        } else if (c >= 32 && c < 127) {
            if (!edit_pass && un_l < 14) { u_name[un_l++] = c; u_name[un_l] = 0; }
            else { if (up_l < 14) { u_pass[up_l++] = c; u_pass[up_l] = 0; } if (ip_l < 14) { in_pass[ip_l++] = c; in_pass[ip_l] = 0; } }
        }
        redraw(); return;
    }
    if (hx1_0d_focused_app()==1) { fileman_on_key(c); redraw(); return; }
    if (hx1_0d_focused_app()==30) { hx_ide_on_key(c); redraw(); return; }
    if (hx1_0d_focused_app()==33) { hyperbrowse_on_key(c); redraw(); return; }
    if (hx1_0d_focused_app()==6) { theme_on_key(c); redraw(); return; }
    if (hx1_0d_focused_app()==20) { soundmaker_on_key(c); dirty=true; redraw(); return; }
    if (hx1_0d_focused_app()==18) { netmgr_on_key(c); redraw(); return; }
    if (hx1_0d_focused_app()==35) { fw_on_key(c); redraw(); return; }
    if (hx1_0d_focused_app()==45) { hxqemu_on_key(c); redraw(); return; }
    if (hx1_0d_focused_app()==44) { hypercs_on_key(c); redraw(); return; }
    if (hx1_0d_focused_app()==43) { temple_on_key(c); redraw(); return; }
    if (hx1_0d_focused_app()==42) { classicube_on_key(c); redraw(); return; }
    if (hx1_0d_focused_app()==41) { retro_on_key(c); redraw(); return; }
    if (hx1_0d_focused_app()==40) { voxel_on_key(c); redraw(); return; }
    if (hx1_0d_focused_app()==38) { hypercc_on_key(c); redraw(); return; }
    if (hx1_0d_focused_app()==19) { terminal_on_key(c); redraw(); return; }
    if (hx1_0d_focused_app()==15) { user_on_key(c); static bool u_init=false; if(!u_init){u_init=true; user_load_disk(); if(os_installed){const char* s=user_get_name(0);int i=0;while(s[i]&&i<15){u_name[i]=s[i];i++;}u_name[i]=0;un_l=i;}} redraw(); return; }
    texteditor_on_key(c); static bool u_init=false; if(!u_init){u_init=true; user_load_disk(); if(os_installed){const char* s=user_get_name(0);int i=0;while(s[i]&&i<15){u_name[i]=s[i];i++;}u_name[i]=0;un_l=i;}} redraw();
}
extern "C" void cpp_gui_tick() { if (boot_setup_tick()) { dirty = true; redraw(); }  ss_tick(); if (ss_is_active()) { dirty = true; redraw(); } soundmaker_tick(); int32_t fa = hx1_0d_focused_app(); if (fa==42 || fa==41 || fa==35) dirty = true;
    
    if(fish){for(int f=0;f<4;f++){fx[f]+=2+(f&1);if(fx[f]>(int32_t)g_w)fx[f]=-20;}dirty=true;}
    if (dirty) { static bool u_init=false; if(!u_init){u_init=true; user_load_disk(); if(os_installed){const char* s=user_get_name(0);int i=0;while(s[i]&&i<15){u_name[i]=s[i];i++;}u_name[i]=0;un_l=i;}} redraw(); dirty = false; }
}
static void clear_wins_on_login(){wc=0;}
extern "C" void cpp_gui_on_mouse(int32_t dx, int32_t dy, uint8_t btn) { if (ss_is_active() && (dx || dy || btn)) { if (power_mode == 3) { power_mode = 0; dirty = true; redraw(); return; } ss_reset_idle(); dirty = true; redraw(); return; } if (dx || dy || btn) if (power_mode == 3) { power_mode = 0; dirty = true; redraw(); return; } ss_reset_idle();
    dirty=true; cx+=(dx*mouse_pct)/100; cy+=(dy*mouse_pct)/100; if (cx<0) cx=0; if (cy<0) cy=0; if (cx>=(int32_t)g_w) cx=g_w-1; if (cy>=(int32_t)g_h) cy=g_h-1;
    if (logged_in) {
        widget_update_hover(cx, (int32_t)g_w);
        if ((btn & 1) && !(pbtn & 1) && (!taskbar_is_dnd() && widget_on_click(cx, cy, (int32_t)g_w, (int32_t)g_h))) { dirty=true; pbtn=btn; redraw(); return; }
    }
    if (logged_in && hx1_0d_focused_app()==42 && (dx||dy||btn)) classicube_on_mouse(dx, dy, btn);
    if (logged_in && hx1_0d_handle_mouse(cx, cy, btn, pbtn, g_w, g_h, taskbar_get_pos(), taskbar_get_thick())) { dirty=true; pbtn=btn; redraw(); return; }
    if (boot_setup_is_active()) { if ((btn & 1) && !(pbtn & 1)) boot_setup_on_click(cx, cy, g_w, g_h); pbtn = btn; dirty = true; redraw(); return; }
    if (!logged_in) {
    if (btn && !pbtn) {
            int32_t hx = g_w / 2, hy = g_h / 2;
            if (cx >= hx - 190 && cx <= hx + 20 && cy >= hy - 60 && cy <= hy - 36) edit_pass = false;
            else if (cx >= hx - 195 && cx <= hx + 30 && cy >= hy - 28 && cy <= hy + 12) edit_pass = true;
            else if (cx >= hx - 190 && cx <= hx - 90 && cy >= hy + 16 && cy <= hy + 42) { try_login(); } else if (false) {
                try_login();
            } else if (cx >= hx - 80 && cx <= hx + 20 && cy >= hy + 16 && cy <= hy + 42) {
                login_theme = (login_theme + 23) & 255;
            } else if (cx >= hx - 190 && cx <= hx + 18 && cy >= hy + 52 && cy <= hy + 66) {
                login_theme = (((cx - (hx - 190)) / 26) * 31 + 12) & 255;
            } else if (cx >= hx + 43 && cx <= hx + 187 && cy >= hy + 66 && cy <= hy + 88) {
                gui_delete_os();
            } else if (cx >= hx + 43 && cx <= hx + 187 && cy >= hy - 64 && cy <= hy + 62) {
                int u = (cy - (hy - 64)) / 30;
                if (u >= 0 && u < user_get_count()) {
                    user_select_idx(u); const char* s = user_get_name(u);
                    int i = 0; while (s[i] && i < 15) { u_name[i] = s[i]; i++; } u_name[i] = 0; un_l = i;
                    u_pass[0] = 0; up_l = 0; in_pass[0] = 0; ip_l = 0; login_err[0] = 0; edit_pass = true;
                }
            }
        }
        pbtn = btn; redraw(); return;
    }
    if (hx1_0d_handle_mouse(cx, cy, btn, pbtn, g_w, g_h, taskbar_get_pos(), taskbar_get_thick())) { dirty=true; pbtn=btn; redraw(); return; }
    if (btn && !pbtn) {
        int hit = taskbar_hit_test(cx, cy, g_w, g_h);
        if (hit > 0) { hx1_0d_open(hit, g_w, g_h); dirty=true; pbtn=btn; redraw(); return; }
        if (hit==13) c_system_reboot();
        else if (hit>=1 && hit<=20) open_app(hit);
        else {
            bool hit_win = false;
            for (int i=wc-1; i>=0; i--) {
                Win* tw = &wins[z[i]];
                if (tw->a && cx >= tw->x && cx <= tw->x + tw->w && cy >= tw->y && cy <= tw->y + tw->h) { hit_win = true; break; }
            }
            if (desktop_icon_hit_test(cx, cy) > 0) open_app(desktop_icon_hit_test(cx, cy));
            else for (int i=wc-1; i>=0; i--) {
            Win* w = &wins[z[i]]; if (!w->a || cx<w->x || cx>w->x+w->w || cy<w->y || cy>w->y+w->h) continue;
            int id=z[i]; for (int k=i; k<wc-1; k++) z[k]=z[k+1]; z[wc-1]=id;
            if (w->app == 20) soundmaker_on_click(cx, cy, w->x, w->y);
            if (cy<=w->y+30) {
                if (cx>=w->x+w->w-25) { w->a=false; wc--; }
                else if (cx>=w->x+w->w-50) {
                    if (!w->m) {
                        int32_t tp = taskbar_get_pos();
                        w->sx=w->x; w->sy=w->y; w->sw=w->w; w->sh=w->h;
                        w->x = (tp==2) ? 88 : 0; w->y = (tp==1) ? 38 : 0;
                        w->w = g_w - ((tp==2 || tp==3) ? 88 : 0);
                        w->h = g_h - ((tp==0 || tp==1) ? 38 : 0);
                        w->m=true;
                    }
                    else { w->x=w->sx; w->y=w->sy; w->w=w->sw; w->h=w->sh; w->m=false; }
                } else if (!w->m) { drag=id; dox=cx-w->x; doy=cy-w->y; }
            } else if (w->app==5) cap=true;
            else if (w->app==1) fileman_on_click(cx,cy,w->x,w->y,w->w);
            else if (w->app==2) texteditor_on_click(cx,cy,w->x,w->y);
            else if (w->app==6) { theme_on_click(cx,cy,w->x,w->y); dirty=true; }
            else if (w->app==7) installer_on_click(cx,cy,w->x,w->y);
            else if (w->app==15) user_on_click(cx,cy,w->x,w->y);
            else if (w->app==18) netmgr_on_click(cx,cy,w->x,w->y);
            else if (w->app==33) hyperbrowse_on_click(cx,cy,w->x,w->y);
            else if (w->app==12 && cy>=w->y+34 && cy<=w->y+54) { int t=(cx-(w->x+10))/112; if (t>=0 && t<3) { ff_tab=t; ff_fetched=-1; } }
            break;
        }
        }
    }
    if (btn && drag!=-1) { wins[drag].x=cx-dox; wins[drag].y=cy-doy; }
    if (!btn) drag=-1; pbtn=btn; static bool u_init=false; if(!u_init){u_init=true; user_load_disk(); if(os_installed){const char* s=user_get_name(0);int i=0;while(s[i]&&i<15){u_name[i]=s[i];i++;}u_name[i]=0;un_l=i;}} redraw();
}

extern "C" void gui_open_firefox() { open_app(12); dirty = true; }

extern "C" uint32_t gui_get_total_ram_kb(void) { return g_ram ? g_ram : 131072; }
void gui_set_ui_scale(int32_t s) { ui_scale_pct = s; dirty = true; }
