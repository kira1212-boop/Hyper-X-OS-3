#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
static int32_t fw_py = 110, fw_bx = -1, fw_by = 0, fw_ex = 290, fw_ey = 80; static int fw_sc = 0, fw_t = 0;
void fw_on_key(char c) { if ((c=='w'||c=='W')&&fw_py>32) fw_py-=12; if ((c=='s'||c=='S')&&fw_py<185) fw_py+=12; if (c==' '&&fw_bx<0) { fw_bx=52; fw_by=fw_py+4; } }
void fw_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) { (void)cx; fw_py = cy - wy; if (fw_py<32) fw_py=32; if (fw_py>185) fw_py=185; if (fw_bx<0) { fw_bx=52; fw_by=fw_py+4; } }
void fw_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    fw_t++; if (fw_bx >= 0) { fw_bx += 14; if (fw_bx > ww - 14) fw_bx = -1; } fw_ex -= 4; if (fw_ex < 16) { fw_ex = ww - 28; fw_ey = 36 + ((fw_t * 37) % 145); }
    if (fw_bx >= 0 && fw_bx >= fw_ex - 10 && fw_bx <= fw_ex + 18 && fw_by >= fw_ey - 10 && fw_by <= fw_ey + 16) { fw_sc += 10; fw_bx = -1; fw_ex = ww - 28; fw_ey = 36 + ((fw_t * 53) % 145); }
    for (int32_t y = wy + 20; y < wy + wh - 2; y++) for (int32_t x = wx + 2; x < wx + ww - 2; x++) if (x>=0&&y>=0&&(uint32_t)x<mw&&(uint32_t)y<mh) fb[y*st+x] = 0x000284C7;
    for (int32_t y = wy + fw_py; y < wy + fw_py + 10; y++) for (int32_t x = wx + 22; x < wx + 48; x++) if (x>=0&&y>=0&&(uint32_t)x<mw&&(uint32_t)y<mh) fb[y*st+x] = 0x00F8FAFC;
    for (int32_t y = wy + fw_ey; y < wy + fw_ey + 12; y++) for (int32_t x = wx + fw_ex; x < wx + fw_ex + 22; x++) if (x>=0&&y>=0&&(uint32_t)x<mw&&(uint32_t)y<mh) fb[y*st+x] = 0x00EF4444;
    if (fw_bx >= 0) for (int32_t y = wy + fw_by; y < wy + fw_by + 3; y++) for (int32_t x = wx + fw_bx; x < wx + fw_bx + 12; x++) if (x>=0&&y>=0&&(uint32_t)x<mw&&(uint32_t)y<mh) fb[y*st+x] = 0x00FACC15;
    char sc[40] = "FLYING WARFARE [W/S/SPACE] SCORE: 000"; sc[34]=(char)('0'+((fw_sc/100)%10)); sc[35]=(char)('0'+((fw_sc/10)%10)); sc[36]=(char)('0'+(fw_sc%10));
    font_draw_text(fb, st, mw, mh, wx + 10, wy + 24, sc, 0x00FFFFFF);
}
