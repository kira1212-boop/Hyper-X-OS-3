#include <stdint.h>
#include "../gui/pal256.h"

extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern "C" {
    void hw_cmos_read_datetime(uint8_t*,uint8_t*,uint8_t*,uint8_t*,uint8_t*,uint8_t*);
    int hw_battery_read(uint8_t*,uint8_t*);
    int net_e1000_init(void);
    int net_real_arp_scan(uint8_t*,uint8_t*,int);
    void rust_beep(uint32_t,uint32_t);
}

static int slide_x = 0, slide_open = 0, slide_pinned = 0, pal_scheme = 0, layout_mode = 0, bright = 100, vol = 80, muted = 0;
static int w_clk = 1, w_bat = 1, w_net = 1, w_brt = 1, w_snd = 1;
static int wifi_connected = 1, wifi_hosts = 0;
static char wifi_stat[32] = "E1000 LINK UP (10.0.2.15)";

int widget_get_pal_scheme(void) { return pal_scheme; }
int widget_get_brightness(void) { return bright; }

static void wbox(uint32_t* f, uint32_t st, uint32_t mw, uint32_t mh, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t c) {
    uint32_t q = pal256_snap(c, pal_scheme);
    for (int32_t yy = y; yy < y + h; yy++) if (yy >= 0 && yy < (int32_t)mh)
        for (int32_t xx = x; xx < x + w; xx++) if (xx >= 0 && xx < (int32_t)mw) *(f + yy * st + xx) = q;
}
static void card3d(uint32_t* f, uint32_t st, uint32_t mw, uint32_t mh, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t top_c, uint32_t bot_c, uint32_t rim_c) {
    wbox(f, st, mw, mh, x + 2, y + 2, w, h, 0x00020617);
    wbox(f, st, mw, mh, x, y, w, h, rim_c);
    int32_t half = h / 2;
    if (w > 2 && half > 1) wbox(f, st, mw, mh, x + 1, y + 1, w - 2, half, top_c);
    if (w > 2 && h - half - 2 > 0) wbox(f, st, mw, mh, x + 1, y + 1 + half, w - 2, h - half - 2, bot_c);
}
static void put2(char* b, int* p, uint8_t v) { *(b + (*p)++) = '0' + (v / 10) % 10; *(b + (*p)++) = '0' + (v % 10); }
static void put_pct(char* b, int* p, int v) { if (v >= 100) { *(b+(*p)++)='1'; *(b+(*p)++)='0'; *(b+(*p)++)='0'; } else put2(b,p,(uint8_t)v); *(b+(*p)++)='%'; }
static void set_ws(const char* s) { int i=0; while(*(s+i)&&i<30){*(wifi_stat+i)=*(s+i);i++;} *(wifi_stat+i)=0; }

void widget_update_hover(int32_t mx, int32_t mw) {
    if (mx >= mw - 10) { slide_open = 1; slide_x = 248; }
    else if (slide_open && !slide_pinned && mx < mw - 260) { slide_open = 0; slide_x = 0; }
}

bool widget_on_click(int32_t cx, int32_t cy, int32_t mw, int32_t mh) {
    if (cy >= mh - 32 && cx >= mw - 318) { slide_open = !slide_open; slide_pinned = slide_open; slide_x = slide_open ? 248 : 0; return true; }
    if (!slide_open || slide_x <= 0) return false;
    int32_t px = mw - slide_x; if (cx < px) { if (slide_pinned) { slide_open = 0; slide_pinned = 0; slide_x = 0; return true; } return false; }
    if (cy >= 32 && cy <= 52) {
        int m = (cx - (px + 10)) / 76;
        if (m == 0) { layout_mode=0; w_clk=w_bat=w_net=w_brt=w_snd=1; }
        else if (m == 1) { layout_mode=1; w_clk=w_bat=w_net=1; w_brt=w_snd=0; }
        else if (m == 2) { layout_mode=2; w_clk=1; w_bat=w_net=w_brt=w_snd=0; }
        return true;
    }
    if (cy >= 58 && cy <= 78) { int i = (cx - (px + 10)) / 57; if (i >= 0 && i < 4) pal_scheme = i; return true; }
    if (cy >= 84 && cy <= 104) {
        int t = (cx - (px + 10)) / 46;
        if (t==0) w_clk=!w_clk; else if (t==1) w_bat=!w_bat; else if (t==2) w_net=!w_net; else if (t==3) w_brt=!w_brt; else if (t==4) w_snd=!w_snd;
        return true;
    }
    int32_t wy = 114;
    if (w_clk) wy += 32;
    if (w_bat) wy += 32;
    if (w_net) {
        if (cy >= wy && cy <= wy + 54) {
            if (cx <= px + 122) {
                uint8_t ips[32]; uint8_t macs[48];
                wifi_hosts = net_real_arp_scan(ips, macs, 8);
                set_ws(wifi_hosts > 0 ? "SCAN: QEMU-GW + DNS FOUND" : "SCAN: 0 EXTRA APs");
            } else {
                wifi_connected = !wifi_connected;
                set_ws(wifi_connected ? "CONNECTED: E1000 10.0.2.15" : "DISCONNECTED");
            }
            return true;
        }
        wy += 60;
    }
    if (w_brt) {
        if (cy >= wy && cy <= wy + 34) {
            bright = 25 + ((cx - (px + 18)) * 75) / 204;
            if (bright < 25) bright = 25; if (bright > 100) bright = 100;
            return true;
        }
        wy += 40;
    }
    if (w_snd && cy >= wy && cy <= wy + 34) {
        if (cx <= px + 58) muted = !muted;
        else { vol = ((cx - (px + 66)) * 100) / 156; if (vol < 0) vol = 0; if (vol > 100) vol = 100; muted = (vol == 0); }
        if (!muted) rust_beep(320 + (uint32_t)vol * 5U, 20);
        return true;
    }
    return true;
}

void widget_draw_panel(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh) {
    uint8_t hh, mm, ss, dd, mo, yy, bp, bc;
    hw_cmos_read_datetime(&hh, &mm, &ss, &dd, &mo, &yy);
    int hb = hw_battery_read(&bp, &bc), nu = net_e1000_init();

    card3d(fb, st, mw, mh, mw - 316, mh - 29, 68, 23, slide_open ? 0x000284C7 : 0x00334155, slide_open ? 0x000369A1 : 0x001E293B, 0x0038BDF8);
    font_draw_text(fb, st, mw, mh, mw - 309, mh - 21, "Widgets", 0x00FFFFFF);

    char tr[48]; int tp = 0;
    const char* wf = (nu && wifi_connected) ? "NET:ETH " : "WIFI:OFF "; while (*wf) *(tr + tp++) = *wf++;
    if (hb) { *(tr+tp++)='B'; *(tr+tp++)='A'; *(tr+tp++)='T'; *(tr+tp++)=':'; put_pct(tr,&tp,bp); *(tr+tp++)=' '; }
    else { const char* a="AC:100% "; while(*a)*(tr+tp++)=*a++; }
    put2(tr, &tp, hh); *(tr + tp++) = ':'; put2(tr, &tp, mm); *(tr + tp++) = ':'; put2(tr, &tp, ss); *(tr + tp) = 0;

    card3d(fb, st, mw, mh, mw - 242, mh - 29, 236, 23, 0x001E293B, 0x000F172A, 0x00475569);
    font_draw_text(fb, st, mw, mh, mw - 234, mh - 21, tr, 0x0038BDF8);

    if (!slide_open || slide_x <= 0) return;
    int32_t px = mw - slide_x;
    wbox(fb, st, mw, mh, px - 4, 0, 4, mh - 34, 0x00020617);
    card3d(fb, st, mw, mh, px, 0, slide_x, mh - 34, 0x001E293B, 0x000F172A, 0x0038BDF8);
    card3d(fb, st, mw, mh, px + 4, 4, slide_x - 8, 22, 0x000EA5E9, 0x000369A1, 0x007DD3FC);
    font_draw_text(fb, st, mw, mh, px + 12, 11, "3D CONTROL & 256-PAL", 0x00FFFFFF);

    const char* ln[3] = {"FULL", "COMPACT", "MINIMAL"};
    for (int i = 0; i < 3; i++) { card3d(fb, st, mw, mh, px + 10 + i * 76, 32, 72, 20, layout_mode == i ? 0x000284C7 : 0x00334155, layout_mode == i ? 0x000369A1 : 0x001E293B, 0x0064748B); font_draw_text(fb, st, mw, mh, px + 17 + i * 76, 38, *(ln + i), 0x00FFFFFF); }

    const char* pn[4] = {"STD", "AMB", "COB", "MTX"};
    uint32_t pc[4] = {0x000284C7, 0x00D97706, 0x001D4ED8, 0x0015803D};
    for (int i = 0; i < 4; i++) { card3d(fb, st, mw, mh, px + 10 + i * 57, 58, 53, 20, *(pc + i), 0x000F172A, pal_scheme == i ? 0x00FFFFFF : 0x00475569); font_draw_text(fb, st, mw, mh, px + 23 + i * 57, 64, *(pn + i), 0x00FFFFFF); }

    const char* ch[5] = {"CLK", "BAT", "NET", "BRT", "SND"}; int cv[5] = {w_clk, w_bat, w_net, w_brt, w_snd};
    for (int i = 0; i < 5; i++) { card3d(fb, st, mw, mh, px + 10 + i * 46, 84, 42, 20, *(cv + i) ? 0x0010B981 : 0x00334155, *(cv + i) ? 0x00047857 : 0x001E293B, 0x0064748B); font_draw_text(fb, st, mw, mh, px + 18 + i * 46, 90, *(ch + i), 0x00FFFFFF); }

    int32_t wy = 114;
    if (w_clk) {
        char dt[32]; int dp = 0; const char* l="CMOS "; while(*l)*(dt+dp++)=*l++;
        put2(dt,&dp,hh); *(dt+dp++)=':'; put2(dt,&dp,mm); *(dt+dp++)=':'; put2(dt,&dp,ss);
        *(dt+dp++)=' '; put2(dt,&dp,dd); *(dt+dp++)='/'; put2(dt,&dp,mo); *(dt+dp)=0;
        card3d(fb,st,mw,mh,px+10,wy,228,26,0x001E293B,0x000F172A,0x0022C55E); font_draw_text(fb,st,mw,mh,px+18,wy+9,dt,0x004ADE80); wy+=32;
    }
    if (w_bat) {
        card3d(fb,st,mw,mh,px+10,wy,228,26,0x001E293B,0x000F172A,0x00FACC15);
        font_draw_text(fb,st,mw,mh,px+18,wy+9,hb?"ACPI BATTERY: ONLINE":"POWER: AC / QEMU 100%",0x00FDE047); wy+=32;
    }
    if (w_net) {
        card3d(fb,st,mw,mh,px+10,wy,228,54,0x001E293B,0x000F172A,0x0038BDF8);
        card3d(fb,st,mw,mh,px+16,wy+6,104,20,0x000284C7,0x000369A1,0x007DD3FC); font_draw_text(fb,st,mw,mh,px+26,wy+12,"SCAN WIFI",0x00FFFFFF);
        card3d(fb,st,mw,mh,px+126,wy+6,104,20,wifi_connected?0x00059669:0x00334155,wifi_connected?0x00047857:0x001E293B,0x006EE7B7); font_draw_text(fb,st,mw,mh,px+138,wy+12,wifi_connected?"CONNECTED":"CONNECT",0x00FFFFFF);
        font_draw_text(fb,st,mw,mh,px+18,wy+34,wifi_stat,0x007DD3FC);
        wy+=60;
    }
    if (w_brt) {
        card3d(fb,st,mw,mh,px+10,wy,228,34,0x001E293B,0x000F172A,0x00F59E0B);
        font_draw_text(fb,st,mw,mh,px+18,wy+6,"BRIGHTNESS",0x00FDE68A);
        wbox(fb,st,mw,mh,px+18,wy+20,204,8,0x00020617);
        int bw = ((bright-25)*204)/75;
        wbox(fb,st,mw,mh,px+18,wy+20,bw,4,0x00FBBF24); wbox(fb,st,mw,mh,px+18,wy+24,bw,4,0x00D97706); wy+=40;
    }
    if (w_snd) {
        card3d(fb,st,mw,mh,px+10,wy,228,34,0x001E293B,0x000F172A,0x00A855F7);
        card3d(fb,st,mw,mh,px+16,wy+6,42,22,muted?0x00DC2626:0x009333EA,muted?0x00991B1B:0x006B21A8,0x00E9D5FF); font_draw_text(fb,st,mw,mh,px+21,wy+13,muted?"MUTE":"VOL",0x00FFFFFF);
        wbox(fb,st,mw,mh,px+66,wy+13,156,8,0x00020617);
        if(!muted) { int vw=(vol*156)/100; wbox(fb,st,mw,mh,px+66,wy+13,vw,4,0x00D8B4FE); wbox(fb,st,mw,mh,px+66,wy+17,vw,4,0x009333EA); }
    }
}
