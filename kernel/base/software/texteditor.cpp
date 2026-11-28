#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern "C" {
    int c_ata_write_sector(uint32_t, const uint8_t*);
    int c_ata_read_sector(uint32_t, uint8_t*);
    int nasm_assemble_and_run(const char*, int*);
    int hex_lang_run(const char*, int*);
}

static char doc[512] = "mov eax, 0x100\nadd eax, 0x37\nsub eax, 0x10\nret\n";
static int dlen = 46;
static char status_line[48] = "READY: NASM x86 & HEX LANG";

static void fmt_eax(const char* prefix, int val, int bytes) {
    int k = 0; while (prefix[k]) { status_line[k] = prefix[k]; k++; }
    status_line[k++] = '0'; status_line[k++] = 'x';
    const char* hx = "0123456789ABCDEF";
    for (int s = 12; s >= 0; s -= 4) status_line[k++] = hx[(val >> s) & 0xF];
    status_line[k++] = ' '; status_line[k++] = '(';
    status_line[k++] = (char)('0' + (bytes / 10)); status_line[k++] = (char)('0' + (bytes % 10));
    status_line[k++] = 'B'; status_line[k++] = ')'; status_line[k] = 0;
}

void texteditor_on_key(char c) {
    if ((c == '\b' || c == 127) && dlen > 0) doc[--dlen] = 0;
    else if ((c == '\n' || c == '\r' || (c >= 32 && c < 127)) && dlen < 500) {
        doc[dlen++] = (c == '\r') ? '\n' : c; doc[dlen] = 0;
    }
}

bool texteditor_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    int32_t rx = cx - wx, ry = cy - wy;
    if (ry >= 30 && ry <= 48) {
        if (rx >= 10 && rx <= 58)  { dlen = 0; doc[0] = 0; fmt_eax("CLEARED EAX=", 0, 0); return true; }
        if (rx >= 62 && rx <= 114) { c_ata_write_sector(120, (const uint8_t*)doc); fmt_eax("SAVED EAX=", 0, dlen); return true; }
        if (rx >= 118 && rx <= 170){ c_ata_read_sector(120, (uint8_t*)doc); doc[0] = 0; dlen = 0; while (doc[dlen]) dlen++; fmt_eax("OPENED LEN=", dlen, dlen); return true; }
        if (rx >= 174 && rx <= 232){ int eax = 0; int b = nasm_assemble_and_run(doc, &eax); fmt_eax("NASM EAX=", eax, b); return true; }
        if (rx >= 236 && rx <= 290){ int eax = 0; int b = hex_lang_run(doc, &eax); fmt_eax("HEX EAX=", eax, b); return true; }
    }
    return false;
}

void texteditor_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    const char* btns[5] = {"[NEW]", "[SAVE]", "[OPEN]", "[NASM]", "[HEX]"};
    for (int i = 0; i < 5; i++) font_draw_text(fb, st, mw, mh, wx + 12 + i * 56, wy + 34, btns[i], 0x00000080);
    font_draw_text(fb, st, mw, mh, wx + 12, wy + wh - 20, status_line, 0x00065F46);
    for (int32_t y = wy + 52; y < wy + wh - 26; y++) if (y >= 0 && y < (int32_t)mh)
        for (int32_t x = wx + 10; x < wx + ww - 10; x++) if (x >= 0 && x < (int32_t)mw) fb[y * st + x] = 0x00FFFFFF;
    int32_t lx = wx + 16, ly = wy + 58;
    for (int i = 0; doc[i] && ly < wy + wh - 34; i++) {
        if (doc[i] == '\n') { lx = wx + 16; ly += 14; continue; }
        char ch[2] = {doc[i], 0};
        font_draw_text(fb, st, mw, mh, lx, ly, ch, 0x00000000);
        lx += 8; if (lx > wx + ww - 22) { lx = wx + 16; ly += 14; }
    }
}
