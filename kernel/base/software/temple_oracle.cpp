#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
static inline void outb(uint16_t p, uint8_t v){__asm__ volatile("outb %0,%1"::"a"(v),"Nd"(p));}
static inline uint8_t inb(uint16_t p){uint8_t r;__asm__ volatile("inb %1,%0":"=a"(r):"Nd"(p));return r;}
static void temple_beep(uint32_t freq) {
    uint32_t d = 1193180 / (freq ? freq : 528);
    outb(0x43, 0xB6); outb(0x42, (uint8_t)d); outb(0x42, (uint8_t)(d >> 8));
    outb(0x61, inb(0x61) | 3);
    for (volatile int i = 0; i < 180000; i = i + 1) {}
    outb(0x61, inb(0x61) & 0xFC);
}

static int to_tab = 0, to_page = 0, to_hc_len = 58;
static uint32_t to_seed = 0x1337BEEF;
static char to_oracle_out[96] = "Click [GODSPEAK F7] for Oracle Verse & Words";
static char to_hc_src[128] = "U0 Main() { Print(\"God said, Let there be light!\"); Beep; }";
static char to_hc_out[96] = "Ready: HolyC JIT Compiler v1.0";

static const char* BIBLE_TITLES[5] = {
    "GENESIS 1:1-5 (KJV)", "PSALM 23:1-4 (KJV)", "PROVERBS 3:5-6 (KJV)", "JOHN 1:1-5 (KJV)", "REVELATION 21:1-4 (KJV)"
};
static const char* BIBLE_LINES[5][4] = {
    {"1 In the beginning God created the heaven and the earth.", "2 And the earth was without form, and void; and darkness was", "upon the face of the deep. And the Spirit of God moved.", "3 And God said, Let there be light: and there was light."},
    {"1 The LORD is my shepherd; I shall not want.", "2 He maketh me to lie down in green pastures:", "he leadeth me beside the still waters.", "3 He restoreth my soul: he leadeth me in paths of righteousness."},
    {"5 Trust in the LORD with all thine heart;", "and lean not unto thine own understanding.", "6 In all thy ways acknowledge him,", "and he shall direct thy paths."},
    {"1 In the beginning was the Word, and the Word was with God,", "and the Word was God. 2 The same was in the beginning with God.", "3 All things were made by him; and without him was not any thing.", "4 In him was life; and the life was the light of men."},
    {"1 And I saw a new heaven and a new earth:", "for the first heaven and the first earth were passed away.", "4 And God shall wipe away all tears from their eyes;", "and there shall be no more death, neither sorrow, nor crying."}
};
static const char* ORACLE_WORDS[16] = {
    "LIGHT", "WISDOM", "SPIRIT", "TRUTH", "PEACE", "CREATION", "HARMONY", "COVENANT",
    "SHEPHERD", "ETERNAL", "GLORY", "STRENGTH", "MERCY", "FAITH", "KINGDOM", "TEMPLE"
};

static uint32_t rdtsc_rand(void) {
    uint32_t lo, hi;
    __asm__ volatile ("rdtsc" : "=a"(lo), "=d"(hi));
    to_seed ^= lo ^ (hi << 7) ^ (to_seed << 13); to_seed ^= (to_seed >> 17); to_seed ^= (to_seed << 5);
    return to_seed;
}

static void run_godspeak(void) {
    int p = 0; const char* pre = "ORACLE: ";
    for (int i = 0; pre[i]; i = i + 1) to_oracle_out[p++] = pre[i];
    for (int w = 0; w < 5; w++) {
        const char* word = ORACLE_WORDS[rdtsc_rand() & 15];
        for (int i = 0; word[i] && p < 88; i = i + 1) to_oracle_out[p++] = word[i];
        if (w < 4 && p < 88) to_oracle_out[p++] = ' ';
    }
    to_oracle_out[p] = 0; to_page = (int)(rdtsc_rand() % 5); temple_beep(528);
}

static void run_holyc(void) {
    int q1 = -1, q2 = -1;
    for (int i = 0; i < to_hc_len; i = i + 1) if (to_hc_src[i] == '"') { if (q1 < 0) q1 = i + 1; else { q2 = i; break; } }
    int p = 0; const char* tag = "HOLYC OUT> ";
    for (int i = 0; tag[i]; i = i + 1) to_hc_out[p++] = tag[i];
    if (q1 >= 0 && q2 > q1) { for (int i = q1; i < q2 && p < 76; i = i + 1) to_hc_out[p++] = to_hc_src[i]; }
    else { const char* ok = "U0 Main() Executed OK"; for (int i = 0; ok[i] && p < 76; i = i + 1) to_hc_out[p++] = ok[i]; }
    to_hc_out[p] = 0; temple_beep(660);
}

void temple_on_key(char c) {
    if (c == '\t') { to_tab = (to_tab + 1) % 3; return; }
    if (to_tab == 1) { run_godspeak(); return; }
    if (to_tab == 2) {
        if (c == '\n' || c == '\r') { run_holyc(); return; }
        if ((c == '\b' || c == 127) && to_hc_len > 0) { to_hc_src[--to_hc_len] = 0; return; }
        if (c >= 32 && c < 127 && to_hc_len < 120) { to_hc_src[to_hc_len++] = c; to_hc_src[to_hc_len] = 0; }
    } else {
        if (c == 'a' || c == 'A') to_page = (to_page + 4) % 5;
        if (c == 'd' || c == 'D' || c == ' ') to_page = (to_page + 1) % 5;
    }
}

void temple_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    int32_t rx = cx - wx, ry = cy - wy;
    if (ry >= 24 && ry <= 44) {
        if (rx < 110) to_tab = 0;
        else if (rx < 225) { to_tab = 1; run_godspeak(); }
        else to_tab = 2;
        return;
    }
    if (to_tab == 0 && ry >= 165 && ry <= 188) { to_page = (rx < 120) ? ((to_page + 4) % 5) : ((to_page + 1) % 5); }
    else if (to_tab == 1) run_godspeak();
    else if (to_tab == 2 && ry >= 165 && ry <= 188) run_holyc();
}

void temple_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    for (int32_t y = wy + 20; y < wy + wh - 2; y++)
        for (int32_t x = wx + 2; x < wx + ww - 2; x++)
            if (x >= 0 && y >= 0 && (uint32_t)x < mw && (uint32_t)y < mh) fb[y * st + x] = 0x00000088;
    for (int32_t y = wy + 24; y <= wy + 43; y++) for (int32_t x = wx + 8; x <= wx + 335; x++) {
        uint32_t c = (x < wx + 112) ? (to_tab == 0 ? 0x0000AAFF : 0x00003399) : (x < wx + 226 ? (to_tab == 1 ? 0x00D97706 : 0x00003399) : (to_tab == 2 ? 0x0016A34A : 0x00003399));
        if (x >= 0 && y >= 0 && (uint32_t)x < mw && (uint32_t)y < mh) fb[y * st + x] = c;
    }
    font_draw_text(fb, st, mw, mh, wx + 18, wy + 29, "KJV BIBLE", 0x00FFFFFF);
    font_draw_text(fb, st, mw, mh, wx + 122, wy + 29, "GODSPEAK F7", 0x00FFFF55);
    font_draw_text(fb, st, mw, mh, wx + 242, wy + 29, "HOLYC (.HC)", 0x00FFFFFF);
    if (to_tab == 0) {
        font_draw_text(fb, st, mw, mh, wx + 14, wy + 54, BIBLE_TITLES[to_page], 0x00FFFF55);
        for (int i = 0; i < 4; i = i + 1) font_draw_text(fb, st, mw, mh, wx + 14, wy + 76 + i * 18, BIBLE_LINES[to_page][i], 0x00FFFFFF);
        for (int32_t y = wy + 165; y <= wy + 185; y++) for (int32_t x = wx + 14; x <= wx + 230; x++)
            if (x >= 0 && y >= 0 && (uint32_t)x < mw && (uint32_t)y < mh) fb[y * st + x] = (x < wx + 118) ? 0x002563EB : 0x0016A34A;
        font_draw_text(fb, st, mw, mh, wx + 28, wy + 171, "< PREV CH", 0x00FFFFFF);
        font_draw_text(fb, st, mw, mh, wx + 136, wy + 171, "NEXT CH >", 0x00FFFFFF);
    } else if (to_tab == 1) {
        font_draw_text(fb, st, mw, mh, wx + 14, wy + 56, "TEMPLEOS DIVINE ORACLE (RDTSC ENTROPY):", 0x00FFFF55);
        font_draw_text(fb, st, mw, mh, wx + 14, wy + 80, to_oracle_out, 0x004ADE80);
        font_draw_text(fb, st, mw, mh, wx + 14, wy + 108, BIBLE_TITLES[to_page], 0x0038BDF8);
        font_draw_text(fb, st, mw, mh, wx + 14, wy + 128, BIBLE_LINES[to_page][0], 0x00FFFFFF);
        font_draw_text(fb, st, mw, mh, wx + 14, wy + 168, "[Click anywhere or press any key for new Oracle]", 0x00FACC15);
    } else {
        font_draw_text(fb, st, mw, mh, wx + 14, wy + 54, "HOLYC JIT COMPILER & TEMPLEOS SHELL (.HC):", 0x00FFFF55);
        font_draw_text(fb, st, mw, mh, wx + 14, wy + 78, to_hc_src, 0x00FFFFFF);
        font_draw_text(fb, st, mw, mh, wx + 14, wy + 112, to_hc_out, 0x004ADE80);
        for (int32_t y = wy + 165; y <= wy + 185; y++) for (int32_t x = wx + 14; x <= wx + 160; x++)
            if (x >= 0 && y >= 0 && (uint32_t)x < mw && (uint32_t)y < mh) fb[y * st + x] = 0x0016A34A;
        font_draw_text(fb, st, mw, mh, wx + 26, wy + 171, "RUN HOLYC [ENTER]", 0x00FFFFFF);
    }
}
