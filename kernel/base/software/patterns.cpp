#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern "C" void rust_beep(uint32_t, uint32_t);

static uint8_t grid[16];
static uint8_t target[16];
static int level = 1, moves = 0;
static bool inited = false, solved = false;

static void init_level(int lv) {
    uint32_t seed = (uint32_t)lv * 0x9E3779B9U + 0x1337U;
    for (int i = 0; i < 16; i++) {
        seed = seed * 1664525U + 1013904223U;
        target[i] = (uint8_t)((seed >> 24) & 0x0F);
        grid[i] = target[i];
    }
    for (int s = 0; s < 2 + (lv % 5); s++) {
        seed = seed * 1664525U + 1013904223U;
        int idx = (seed >> 16) & 15;
        grid[idx] ^= 0x05;
        if ((idx & 3) > 0) grid[idx - 1] ^= 0x01;
        if ((idx & 3) < 3) grid[idx + 1] ^= 0x04;
    }
    moves = 0; solved = false;
}

static void check_solved(void) {
    for (int i = 0; i < 16; i++) if (grid[i] != target[i]) { solved = false; return; }
    solved = true; rust_beep(1046, 80);
}

bool patterns_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    if (!inited) { inited = true; init_level(level); }
    int32_t rx = cx - wx, ry = cy - wy;
    if (ry >= 30 && ry <= 52) {
        if (rx >= 12 && rx <= 116) { init_level(level); return true; }
        if (rx >= 124 && rx <= 236) { level++; init_level(level); return true; }
    }
    if (rx >= 16 && rx <= 272 && ry >= 62 && ry <= 254) {
        int col = (rx - 16) / 64, row = (ry - 62) / 48;
        int idx = row * 4 + col;
        if (idx >= 0 && idx < 16) {
            grid[idx] ^= 0x05;
            if (col > 0) grid[idx - 1] ^= 0x01;
            if (col < 3) grid[idx + 1] ^= 0x04;
            moves++; rust_beep(587, 20); check_solved();
            return true;
        }
    }
    return false;
}

void patterns_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    if (!inited) { inited = true; init_level(level); }
    for (int y=wy+28;y<wy+wh-8;y++) if(y>=0&&y<(int32_t)mh) for(int x=wx+8;x<wx+ww-8;x++) if(x>=0&&x<(int32_t)mw) fb[y*st+x]=0x000F172A;

    for (int y=wy+30;y<wy+52;y++) for(int x=wx+12;x<wx+116;x++) fb[y*st+x]=0x001D4ED8;
    font_draw_text(fb,st,mw,mh,wx+22,wy+37,"[RESET]",0x00FFFFFF);
    for (int y=wy+30;y<wy+52;y++) for(int x=wx+124;x<wx+236;x++) fb[y*st+x]=0x0016A34A;
    font_draw_text(fb,st,mw,mh,wx+134,wy+37,"[NEXT LVL]",0x00FFFFFF);
    font_draw_text(fb,st,mw,mh,wx+248,wy+37,solved ? "SOLVED! HEX MATCH" : "MATCH TARGET HEX", solved ? 0x004ADE80 : 0x0038BDF8);

    const char* hex_ch = "0123456789ABCDEF";
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            int i = r * 4 + c;
            int32_t bx = wx + 16 + c * 64, by = wy + 62 + r * 48;
            bool ok = (grid[i] == target[i]);
            uint32_t bg = ok ? 0x00065F46 : 0x001E293B;
            for (int y=by;y<by+42;y++) for(int x=bx;x<bx+58;x++) fb[y*st+x]=bg;
            char bstr[6] = {(char)('0'+((grid[i]>>3)&1)),(char)('0'+((grid[i]>>2)&1)),(char)('0'+((grid[i]>>1)&1)),(char)('0'+(grid[i]&1)),0};
            char hstr[8] = {'0','x',hex_ch[grid[i]&15],'>',hex_ch[target[i]&15],0};
            font_draw_text(fb,st,mw,mh,bx+10,by+8,bstr,0x00FFFFFF);
            font_draw_text(fb,st,mw,mh,bx+6,by+24,hstr,ok ? 0x004ADE80 : 0x00FACC15);
        }
        char rsig[12] = {'R',(char)('0'+r),':',' ',hex_ch[target[r*4]],hex_ch[target[r*4+1]],hex_ch[target[r*4+2]],hex_ch[target[r*4+3]],0};
        font_draw_text(fb,st,mw,mh,wx+284,wy+76+r*48,rsig,0x0038BDF8);
    }
}
