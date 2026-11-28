#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
static int ww_g = 120, ww_a = 3, ww_e = 4, ww_t = 0;
void ww_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    int32_t rx = cx - wx, ry = cy - wy;
    if (ry >= 175 && ry <= 198) {
        if (rx >= 12 && rx <= 115 && ww_g >= 30) { ww_g -= 30; ww_a++; }
        if (rx >= 125 && rx <= 230 && ww_a > 0) { if (ww_e > 0) ww_e--; if (ww_e == 0) { ww_e = 4 + (ww_t % 4); ww_g += 80; } else if ((ww_t & 1) && ww_a > 1) ww_a--; }
        if (rx >= 240 && rx <= 325) { ww_g = 120; ww_a = 3; ww_e = 4; }
    }
}
void ww_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    ww_t++; if ((ww_t % 45) == 0) ww_g += 5;
    for (int32_t y = wy + 20; y < wy + wh - 2; y++) for (int32_t x = wx + 2; x < wx + ww - 2; x++) if (x>=0&&y>=0&&(uint32_t)x<mw&&(uint32_t)y<mh) fb[y*st+x] = 0x0014532D;
    for (int i = 0; i < ww_a && i < 6; i++) for (int32_t y = wy+52+i*18; y < wy+64+i*18; y++) for (int32_t x = wx+40; x < wx+72; x++) if (x>=0&&y>=0&&(uint32_t)x<mw&&(uint32_t)y<mh) fb[y*st+x] = 0x0038BDF8;
    for (int i = 0; i < ww_e && i < 6; i++) for (int32_t y = wy+52+i*18; y < wy+64+i*18; y++) for (int32_t x = wx+240; x < wx+272; x++) if (x>=0&&y>=0&&(uint32_t)x<mw&&(uint32_t)y<mh) fb[y*st+x] = 0x00F87171;
    for (int32_t y = wy+175; y <= wy+196; y++) for (int32_t x = wx+12; x <= wx+324; x++) if (x>=0&&y>=0&&(uint32_t)x<mw&&(uint32_t)y<mh) fb[y*st+x] = (x<wx+118)?0x002563EB:(x<wx+232?0x00DC2626:0x00475569);
    font_draw_text(fb, st, mw, mh, wx + 18, wy + 182, "BUILD TANK(30G)", 0x00FFFFFF);
    font_draw_text(fb, st, mw, mh, wx + 136, wy + 182, "STRIKE FRONT!", 0x00FFFFFF);
    font_draw_text(fb, st, mw, mh, wx + 252, wy + 182, "RESET WAR", 0x00FFFFFF);
    char hd[36] = "WORLD WAR | GOLD:000 ALLY:0 AXIS:0"; hd[17]=(char)('0'+((ww_g/100)%10)); hd[18]=(char)('0'+((ww_g/10)%10)); hd[19]=(char)('0'+(ww_g%10)); hd[26]=(char)('0'+(ww_a%10)); hd[33]=(char)('0'+(ww_e%10));
    font_draw_text(fb, st, mw, mh, wx + 12, wy + 25, hd, 0x00FEF08A);
}
