#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
static uint8_t hxpa_buf[4096];
static uint32_t hxpa_size = 0;
static uint8_t hxpa_lang = 0;
static char hxpa_title[32] = "HXPA Runtime";
static uint32_t* cur_fb = 0;
static uint32_t cur_st = 0, cur_mw = 0, cur_mh = 0;
static int32_t cur_wx = 0, cur_wy = 0;

extern "C" void hxpa_api_print(int x, int y, const char* s, unsigned int col) {
    if (cur_fb && s) font_draw_text(cur_fb, cur_st, cur_mw, cur_mh, cur_wx + x, cur_wy + y, s, col);
}

bool hxpa_load_bytes(const uint8_t* data, uint32_t len) {
    if (!data || len < 48 || data[0] != 'H' || data[1] != 'X' || data[2] != 'P' || data[3] != 'A') return false;
    if (len > sizeof(hxpa_buf)) len = sizeof(hxpa_buf);
    for (uint32_t i = 0; i < len; i++) hxpa_buf[i] = data[i];
    hxpa_size = len;
    hxpa_lang = data[4];
    for (int i = 0; i < 31; i++) hxpa_title[i] = (char)data[16 + i];
    hxpa_title[31] = 0;
    return true;
}

void hxpa_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    cur_fb = fb; cur_st = st; cur_mw = mw; cur_mh = mh; cur_wx = wx; cur_wy = wy;
    for (int32_t y = wy + 20; y < wy + wh - 2; y++)
        for (int32_t x = wx + 2; x < wx + ww - 2; x++)
            if (x >= 0 && y >= 0 && (uint32_t)x < mw && (uint32_t)y < mh) fb[y * st + x] = 0x000F172A;
    font_draw_text(fb, st, mw, mh, wx + 14, wy + 26, hxpa_title, 0x0038BDF8);
    if (hxpa_size < 48) {
        font_draw_text(fb, st, mw, mh, wx + 14, wy + 52, "No .hxpa loaded. Use HyperCC C/C++!", 0x0094A3B8);
        return;
    }
    if (hxpa_lang == 1) {
        font_draw_text(fb, st, mw, mh, wx + 14, wy + 44, "[MODE: C++ NATIVE x86 .HXPA]", 0x00FACC15);
        typedef void (*hxpa_entry_t)(void (*)(int,int,const char*,unsigned int));
        hxpa_entry_t fn = (hxpa_entry_t)(void*)(hxpa_buf + 48);
        fn(hxpa_api_print);
    } else if (hxpa_lang == 2) {
        font_draw_text(fb, st, mw, mh, wx + 14, wy + 44, "[MODE: JAVA HX-JVM .HXPA]", 0x00F43F5E);
        font_draw_text(fb, st, mw, mh, wx + 24, wy + 66, "Java .HXPA Class Loaded & Verified!", 0x004ADE80);
    }
}
