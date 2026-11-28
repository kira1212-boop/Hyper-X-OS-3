#include <stdint.h>
extern int hx_exec_hxb(const uint8_t*, uint32_t);

static uint32_t parse_num(const char* s, int* idx) {
    int i = *idx; uint32_t v = 0;
    while (s[i] == ' ' || s[i] == '\t') i++;
    if (s[i] == '0' && (s[i+1] == 'x' || s[i+1] == 'X')) {
        i += 2;
        while ((s[i]>='0'&&s[i]<='9')||(s[i]>='a'&&s[i]<='f')||(s[i]>='A'&&s[i]<='F')) {
            char c = s[i++];
            v = (v << 4) | (uint32_t)(c<='9' ? c-'0' : (c<='F' ? c-'A'+10 : c-'a'+10));
        }
    } else {
        while (s[i] >= '0' && s[i] <= '9') v = v * 10 + (uint32_t)(s[i++] - '0');
    }
    *idx = i; return v;
}

static void emit32(uint8_t* b, uint32_t* p, uint32_t v) {
    b[(*p)++] = (uint8_t)(v & 0xFF); b[(*p)++] = (uint8_t)((v >> 8) & 0xFF);
    b[(*p)++] = (uint8_t)((v >> 16) & 0xFF); b[(*p)++] = (uint8_t)((v >> 24) & 0xFF);
}

int nasm_assemble_and_run(const char* src, int* out_eax) {
    uint8_t hxb[256] = {'H','X','B','I','N',3, 16,0, 0,0,0,0, 0,0,0,0};
    uint32_t p = 16; int i = 0;
    while (src[i] && p < 240) {
        while (src[i]==' '||src[i]=='\n'||src[i]=='\r'||src[i]==';'||src[i]=='\t') i++;
        if (!src[i]) break;
        if (src[i]=='m'&&src[i+1]=='o'&&src[i+2]=='v') {
            while (src[i] && src[i]!=',') i++; if (src[i]==',') i++;
            hxb[p++] = 0xB8; emit32(hxb, &p, parse_num(src, &i));
        } else if (src[i]=='a'&&src[i+1]=='d'&&src[i+2]=='d') {
            while (src[i] && src[i]!=',') i++; if (src[i]==',') i++;
            hxb[p++] = 0x05; emit32(hxb, &p, parse_num(src, &i));
        } else if (src[i]=='s'&&src[i+1]=='u'&&src[i+2]=='b') {
            while (src[i] && src[i]!=',') i++; if (src[i]==',') i++;
            hxb[p++] = 0x2D; emit32(hxb, &p, parse_num(src, &i));
        } else if (src[i]=='x'&&src[i+1]=='o'&&src[i+2]=='r') {
            while (src[i] && src[i]!=',') i++; if (src[i]==',') i++;
            hxb[p++] = 0x35; emit32(hxb, &p, parse_num(src, &i));
        } else if (src[i]=='i'&&src[i+1]=='n'&&src[i+2]=='c') {
            hxb[p++] = 0x40; i += 3;
        } else if (src[i]=='d'&&src[i+1]=='e'&&src[i+2]=='c') {
            hxb[p++] = 0x48; i += 3;
        } else if (src[i]=='n'&&src[i+1]=='o'&&src[i+2]=='p') {
            hxb[p++] = 0x90; i += 3;
        } else if (src[i]=='r'&&src[i+1]=='e'&&src[i+2]=='t') {
            hxb[p++] = 0xC3; i += 3; break;
        } else { while (src[i] && src[i]!=';' && src[i]!='\n') i++; }
    }
    if (p == 16 || hxb[p - 1] != 0xC3) hxb[p++] = 0xC3;
    hxb[8] = (uint8_t)(p - 16);
    int res = hx_exec_hxb(hxb, p);
    if (out_eax) *out_eax = res;
    return (int)(p - 16);
}

int hex_lang_run(const char* hex_src, int* out_eax) {
    uint8_t hxb[256] = {'H','X','B','I','N',3, 16,0, 0,0,0,0, 0,0,0,0};
    uint32_t p = 16; int i = 0;
    while (hex_src[i] && p < 240) {
        while (hex_src[i]==' '||hex_src[i]=='\n'||hex_src[i]=='\r'||hex_src[i]==','||hex_src[i]==';') i++;
        if (!hex_src[i] || !hex_src[i+1]) break;
        char c1 = hex_src[i], c2 = hex_src[i+1];
        int hi = (c1>='0'&&c1<='9')?c1-'0':(c1>='A'&&c1<='F'?c1-'A'+10:(c1>='a'&&c1<='f'?c1-'a'+10:-1));
        int lo = (c2>='0'&&c2<='9')?c2-'0':(c2>='A'&&c2<='F'?c2-'A'+10:(c2>='a'&&c2<='f'?c2-'a'+10:-1));
        if (hi < 0 || lo < 0) { i++; continue; }
        hxb[p++] = (uint8_t)((hi << 4) | lo); i += 2;
    }
    if (p == 16 || hxb[p - 1] != 0xC3) hxb[p++] = 0xC3;
    hxb[8] = (uint8_t)(p - 16);
    int res = hx_exec_hxb(hxb, p);
    if (out_eax) *out_eax = res;
    return (int)(p - 16);
}
