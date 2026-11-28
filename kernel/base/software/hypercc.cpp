#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern bool hxpa_load_bytes(const uint8_t* data, uint32_t len);
extern void hx1_0d_open(int32_t app_id, uint32_t scr_w, uint32_t scr_h);

static char cc_src[800] =
    "// Hyper X OS C/C++ Program -> .hxpa\n"
    "int main() {\n"
    "  draw_text(24, 68, \"MY FIRST C++ APP!\", 0x004ADE80);\n"
    "  draw_text(24, 90, \"COMPILED IN HYPERCC!\", 0x0038BDF8);\n"
    "  return 0;\n"
    "}\n";
static int cc_len = 158;
static char cc_status[64] = "READY: Type C/C++ & Click COMPILE+RUN";
static uint8_t hxpa_out[2048];

static void cc_set_status(const char* s) {
    int i = 0; while (s[i] && i < 62) { cc_status[i] = s[i]; i++; } cc_status[i] = 0;
}

static uint32_t parse_num(const char* p, int* adv) {
    int i = 0; while (p[i] == ' ' || p[i] == '\t') i++;
    uint32_t v = 0;
    if (p[i] == '0' && (p[i+1] == 'x' || p[i+1] == 'X')) {
        i += 2;
        while ((p[i]>='0'&&p[i]<='9')||(p[i]>='a'&&p[i]<='f')||(p[i]>='A'&&p[i]<='F')) {
            char c = p[i++]; v <<= 4;
            v |= (c<='9')?(c-'0'):((c<='F')?(c-'A'+10):(c-'a'+10));
        }
    } else {
        while (p[i] >= '0' && p[i] <= '9') v = v * 10 + (uint32_t)(p[i++] - '0');
    }
    *adv = i; return v;
}

static void compile_and_run_hxpa(void) {
    // Emit x86 32-bit machine code calling hxpa_api_print(x, y, str_ptr, color)
    // Entry signature: void entry(void (*print_fn)(int,int,const char*,unsigned int))
    // [ebp+8] = print_fn
    uint8_t* code = hxpa_out + 48;
    uint8_t* str_pool = hxpa_out + 1024;
    int cp = 0, sp = 0, calls = 0;

    // Prologue: push ebp; mov ebp, esp; push ebx; mov ebx, [ebp+8]
    code[cp++] = 0x55;
    code[cp++] = 0x89; code[cp++] = 0xE5;
    code[cp++] = 0x53;
    code[cp++] = 0x8B; code[cp++] = 0x5D; code[cp++] = 0x08;

    for (int i = 0; i < cc_len; i++) {
        if (cc_src[i]=='d' && cc_src[i+1]=='r' && cc_src[i+2]=='a' && cc_src[i+3]=='w' &&
            cc_src[i+4]=='_' && cc_src[i+5]=='t' && cc_src[i+6]=='e' && cc_src[i+7]=='x' && cc_src[i+8]=='t') {
            int p = i + 9;
            while (p < cc_len && cc_src[p] != '(') p++;
            if (p >= cc_len) break;
            p++;
            int adv = 0;
            uint32_t x = parse_num(cc_src + p, &adv); p += adv;
            while (p < cc_len && cc_src[p] != ',') p++;
            p++;
            uint32_t y = parse_num(cc_src + p, &adv); p += adv;
            while (p < cc_len && cc_src[p] != '"') p++;
            if (p >= cc_len) break;
            p++;
            uint8_t* s_dst = str_pool + sp;
            while (p < cc_len && cc_src[p] != '"' && sp < 950) str_pool[sp++] = (uint8_t)cc_src[p++];
            str_pool[sp++] = 0;
            while (p < cc_len && cc_src[p] != ',') p++;
            uint32_t col = 0x004ADE80;
            if (p < cc_len && cc_src[p] == ',') { p++; col = parse_num(cc_src + p, &adv); }

            // Emit: push col; push s_dst; push y; push x; call ebx; add esp, 16
            code[cp++] = 0x68; *(uint32_t*)(code + cp) = col; cp += 4;
            code[cp++] = 0x68; *(uint32_t*)(code + cp) = (uint32_t)(uintptr_t)s_dst; cp += 4;
            code[cp++] = 0x68; *(uint32_t*)(code + cp) = y; cp += 4;
            code[cp++] = 0x68; *(uint32_t*)(code + cp) = x; cp += 4;
            code[cp++] = 0xFF; code[cp++] = 0xD3; // call ebx
            code[cp++] = 0x83; code[cp++] = 0xC4; code[cp++] = 0x10; // add esp, 16
            calls++;
        }
    }

    // Epilogue: pop ebx; pop ebp; ret
    code[cp++] = 0x5B;
    code[cp++] = 0x5D;
    code[cp++] = 0xC3;

    // Build HXPA Header
    for (int i = 0; i < 48; i++) hxpa_out[i] = 0;
    hxpa_out[0] = 'H'; hxpa_out[1] = 'X'; hxpa_out[2] = 'P'; hxpa_out[3] = 'A';
    hxpa_out[4] = 1; // C++ Native x86
    *(uint32_t*)(hxpa_out + 8) = 48;
    *(uint32_t*)(hxpa_out + 12) = (uint32_t)(1024 + sp);
    const char* ttl = "My C/C++ .HXPA Program";
    for (int i = 0; ttl[i]; i++) hxpa_out[16 + i] = (uint8_t)ttl[i];

    if (calls == 0) { cc_set_status("ERR: Add draw_text(x,y,\"txt\",col);"); return; }
    cc_set_status("OK! Compiled C++ -> .hxpa & Launched!");
    hxpa_load_bytes(hxpa_out, (uint32_t)(1024 + sp));
    hx1_0d_open(37, 1024, 768);
}

void hypercc_on_key(char c) {
    if (c == '\b' || c == 127) { if (cc_len > 0) cc_src[--cc_len] = 0; return; }
    if (c == '\r') c = '\n';
    if ((c == '\n' || (c >= 32 && c <= 126)) && cc_len < 780) {
        cc_src[cc_len++] = c; cc_src[cc_len] = 0;
    }
}

void hypercc_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    int32_t rx = cx - wx, ry = cy - wy;
    if (ry >= 22 && ry <= 42) {
        if (rx >= 10 && rx <= 145) { compile_and_run_hxpa(); return; }
        if (rx >= 155 && rx <= 235) { cc_len = 0; cc_src[0] = 0; cc_set_status("CLEARED SOURCE BUFFER"); return; }
    }
}

void hypercc_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    for (int32_t y = wy + 20; y < wy + wh - 2; y++)
        for (int32_t x = wx + 2; x < wx + ww - 2; x++)
            if (x >= 0 && y >= 0 && (uint32_t)x < mw && (uint32_t)y < mh) fb[y * st + x] = 0x000F172A;
    for (int32_t y = wy + 22; y <= wy + 40; y++) for (int32_t x = wx + 10; x <= wx + 235; x++) {
        uint32_t c = (x < wx + 148) ? 0x0016A34A : 0x00DC2626;
        if (x >= 0 && y >= 0 && (uint32_t)x < mw && (uint32_t)y < mh) fb[y * st + x] = c;
    }
    font_draw_text(fb, st, mw, mh, wx + 18, wy + 27, "COMPILE + RUN .HXPA", 0x00FFFFFF);
    font_draw_text(fb, st, mw, mh, wx + 170, wy + 27, "CLEAR", 0x00FFFFFF);

    // Render C/C++ lines
    int32_t lx = wx + 12, ly = wy + 48;
    char line[48]; int lp = 0;
    for (int i = 0; i <= cc_len; i++) {
        if (cc_src[i] == '\n' || cc_src[i] == 0) {
            line[lp] = 0;
            if (ly < wy + wh - 24) font_draw_text(fb, st, mw, mh, lx, ly, line, 0x00E2E8F0);
            ly += 13; lp = 0;
        } else if (lp < 44) {
            line[lp++] = cc_src[i];
        }
    }
    font_draw_text(fb, st, mw, mh, wx + 10, wy + wh - 16, cc_status, 0x00FACC15);
}
