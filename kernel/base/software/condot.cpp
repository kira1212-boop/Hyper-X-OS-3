#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
static int cd_lvl = 1, cd_cnt = 5, cd_cur = 0, cd_edit = 0;
static int32_t cd_x[12] = {60, 260, 260, 60, 160, 110, 210, 160, 90, 230, 160, 160};
static int32_t cd_y[12] = {60, 60, 190, 190, 125, 95, 95, 160, 140, 140, 50, 200};
static void cd_gen(int l) {
    cd_cnt = 4 + (l % 9); if (cd_cnt > 12) cd_cnt = 12;
    uint32_t s = (uint32_t)(l * 1103515245U + 12345U);
    for (int i = 0; i < cd_cnt; i++) { s = s * 1664525U + 1013904223U; cd_x[i] = 35 + (int32_t)((s >> 16) % 250); s = s * 1664525U + 1013904223U; cd_y[i] = 48 + (int32_t)((s >> 16) % 145); }
    cd_cur = 0;
}
void condot_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    int32_t rx = cx - wx, ry = cy - wy;
    if (ry >= 22 && ry <= 42) {
        if (rx >= 10 && rx <= 95) { cd_edit = !cd_edit; cd_cur = 0; return; }
        if (rx >= 105 && rx <= 185) { cd_lvl++; cd_gen(cd_lvl); return; }
        if (rx >= 195 && rx <= 275 && cd_edit) { cd_cnt = 0; cd_cur = 0; return; }
        if (rx >= 280 && rx <= 325) { cd_cur = 0; return; }
    }
    if (cd_edit && ry > 45 && ry < 205 && cd_cnt < 12) { cd_x[cd_cnt] = rx; cd_y[cd_cnt] = ry; cd_cnt++; return; }
    if (!cd_edit && cd_cur < cd_cnt) {
        int32_t dx = rx - cd_x[cd_cur], dy = ry - cd_y[cd_cur];
        if (dx*dx + dy*dy <= 225) { cd_cur++; if (cd_cur >= cd_cnt) { cd_lvl++; cd_gen(cd_lvl); } }
    }
}
void condot_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    for (int32_t y = wy + 20; y < wy + wh - 2; y++) for (int32_t x = wx + 2; x < wx + ww - 2; x++) if (x >= 0 && y >= 0 && (uint32_t)x < mw && (uint32_t)y < mh) fb[y * st + x] = 0x000F172A;
    for (int32_t y = wy + 22; y <= wy + 40; y++) for (int32_t x = wx + 10; x <= wx + 325; x++) if (x >= 0 && y >= 0 && (uint32_t)x < mw && (uint32_t)y < mh) fb[y * st + x] = (x < wx + 98) ? (cd_edit ? 0x00F59E0B : 0x002563EB) : (x < wx + 188 ? 0x0016A34A : (x < wx + 276 ? 0x00DC2626 : 0x00475569));
    font_draw_text(fb, st, mw, mh, wx + 16, wy + 27, cd_edit ? "MODE:EDIT" : "MODE:PLAY", 0x00FFFFFF);
    font_draw_text(fb, st, mw, mh, wx + 112, wy + 27, "INF NEXT+", 0x00FFFFFF);
    font_draw_text(fb, st, mw, mh, wx + 204, wy + 27, "CLR DOTS", 0x00FFFFFF);
    font_draw_text(fb, st, mw, mh, wx + 286, wy + 27, "RST", 0x00FFFFFF);
    for (int i = 0; i < cd_cnt; i++) {
        uint32_t dc = (i < cd_cur) ? 0x004ADE80 : ((i == cd_cur && !cd_edit) ? 0x00FACC15 : 0x00F43F5E);
        for (int32_t dy = -6; dy <= 6; dy++) for (int32_t dx = -6; dx <= 6; dx++) if (dx*dx + dy*dy <= 36 && wx+cd_x[i]+dx>=0 && wy+cd_y[i]+dy>=0 && (uint32_t)(wx+cd_x[i]+dx)<mw && (uint32_t)(wy+cd_y[i]+dy)<mh) fb[(wy+cd_y[i]+dy)*st+(wx+cd_x[i]+dx)] = dc;
        char nb[2] = {(char)('1' + (i % 9)), 0}; font_draw_text(fb, st, mw, mh, wx + cd_x[i] - 3, wy + cd_y[i] - 3, nb, 0x00000000);
    }
    char stxt[36] = "CONNECTING DOTS: INF LEVEL 001";
    stxt[27] = (char)('0' + ((cd_lvl / 100) % 10)); stxt[28] = (char)('0' + ((cd_lvl / 10) % 10)); stxt[29] = (char)('0' + (cd_lvl % 10));
    font_draw_text(fb, st, mw, mh, wx + 12, wy + wh - 16, stxt, 0x0093C5FD);
}
