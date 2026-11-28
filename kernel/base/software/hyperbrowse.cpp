#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern "C" {
    int is_valid_protocol(const char* url);
    void hb_parse_url(const char* url, char* host, int hmax, char* path, int pmax);
    unsigned int hb_clean_query(const char* input, char* out, unsigned int max_len);
    int net_http_get_path(const char* host, const char* path, char* out_buf, int max_out);
    int net_pci_hw_scan(char* out_buf, int max_len);
}

static char hb_url_buf[128] = "google.com";
static char hb_raw_buf[8192];
static char hb_txt_buf[4096];
static char hb_stat_buf[64] = "HYPERBROWSE READY - GOOGLE / YOUTUBE / NET SCAN";
static int hb_ulen = 10, hb_init_done = 0, hb_scroll = 0;

static void hb_set(char* d, const char* s, int max) { int i = 0; while (*(s+i) && i+1 < max) { *(d+i) = *(s+i); i++; } *(d+i) = 0; }
static int hb_has(const char* h, const char* n) { for (int i=0; *(h+i); i++) { int j=0; while (*(n+j) && *(h+i+j)==*(n+j)) j++; if (!*(n+j)) return 1; } return 0; }
static void hb_box(uint32_t* f, uint32_t s, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t c) { for (int32_t yy=y; yy<y+h; yy++) for (int32_t xx=x; xx<x+w; xx++) *(f+yy*s+xx) = c; }

extern "C" const char* strip_html(const char* raw_html) {
    int w = 0, in_tag = 0, in_script = 0, body_start = 0;
    for (int i = 0; *(raw_html + i) && *(raw_html + i + 3); i++) {
        if (*(raw_html+i)=='<' && (*(raw_html+i+1)=='!' || *(raw_html+i+1)=='h' || *(raw_html+i+1)=='H' || *(raw_html+i+1)=='<')) { body_start = i; break; }
    }
    for (int i = body_start; *(raw_html + i) && w + 1 < 4096; i++) {
        if (hb_has(raw_html + i, "<script") || hb_has(raw_html + i, "<style")) in_script = 1;
        if (hb_has(raw_html + i, "</script>") || hb_has(raw_html + i, "</style>")) in_script = 0;
        char c = *(raw_html + i);
        if (c == '<') in_tag = 1;
        else if (c == '>') in_tag = 0;
        else if (!in_tag && !in_script) {
            if (c == ' ' && w > 0 && *(hb_txt_buf + w - 1) == ' ') continue;
            *(hb_txt_buf + w++) = (c >= 32 && c < 127) ? c : ' ';
        }
    }
    *(hb_txt_buf + w) = 0;
    return hb_txt_buf;
}

static void hb_navigate(void) {
    char clean[128]; char host[64]; char path[64];
    hb_clean_query(hb_url_buf, clean, 128);
    // Route Google / YouTube / plain search terms through live plain-HTTP web search & reader gateway
    if (hb_has(clean, "google") || hb_has(clean, "youtube") || !hb_has(clean, ".")) {
        hb_set(host, "frogfind.com", 64);
        const char* pre = "/?q="; int p = 0; while (*pre) *(path + p++) = *pre++;
        const char* q = hb_has(clean, "youtube") ? "youtube+videos" : (hb_has(clean, "google") ? "google+news" : clean);
        for (int i = 0; *(q + i) && p < 60; i++) *(path + p++) = (*(q + i) == ' ') ? '+' : *(q + i);
        *(path + p) = 0;
    } else {
        if (!is_valid_protocol(clean)) {
            char px[128] = "http://"; int p = 7; for (int i = 0; *(clean + i) && p < 126; i++) *(px + p++) = *(clean + i);
            *(px + p) = 0; hb_set(clean, px, 128);
        }
        hb_parse_url(clean, host, 64, path, 64);
    }
    hb_set(hb_stat_buf, "FETCHING LIVE WEB OVER REAL NIC...", 64);
    int r = net_http_get_path(host, path, hb_raw_buf, 8192);
    if (r > 0) {
        strip_html(hb_raw_buf); hb_scroll = 0;
        hb_set(hb_stat_buf, "HTTP 200 OK - LIVE INTERNET PAGE LOADED", 64);
    } else {
        hb_set(hb_stat_buf, (r == -1) ? "DNS LOOKUP FAILED (CHECK HOST NET)" : "TCP TIMEOUT - TRY FROG/EXAMPLE", 64);
    }
}

void hyperbrowse_on_key(char c) {
    if ((c == 8 || c == 127) && hb_ulen > 0) *(hb_url_buf + --hb_ulen) = 0;
    else if (c == 10 || c == 13) hb_navigate();
    else if (c >= 32 && c < 127 && hb_ulen < 120) { *(hb_url_buf + hb_ulen++) = c; *(hb_url_buf + hb_ulen) = 0; }
}

bool hyperbrowse_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    if (cy >= wy + 32 && cy <= wy + 52) {
        if (cx >= wx + 245 && cx <= wx + 295) { hb_navigate(); return true; }
        if (cx >= wx + 300) {
            char hw[48]; net_pci_hw_scan(hw, 48);
            hb_set(hb_stat_buf, hw, 64); return true;
        }
    }
    if (cy >= wy + 56 && cy <= wy + 74) {
        if (cx < wx + 115) { hb_set(hb_url_buf, "google.com", 128); hb_ulen = 10; }
        else if (cx < wx + 225) { hb_set(hb_url_buf, "youtube.com", 128); hb_ulen = 11; }
        else { hb_set(hb_url_buf, "http://example.com", 128); hb_ulen = 18; }
        hb_navigate(); return true;
    }
    if (cy >= wy + 78 && cy <= wy + 240) { hb_scroll = (hb_scroll + 180) % 1200; return true; }
    return true;
}

void hyperbrowse_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    if (!hb_init_done) { hb_init_done = 1; hb_set(hb_txt_buf, "HyperBrowse Ready! Click Google, YouTube, Example, or [SCAN] for PCI NIC hardware.", 4096); }
    hb_box(fb, st, wx + 8, wy + 32, 232, 20, 0x00FFFFFF);
    font_draw_text(fb, st, mw, mh, wx + 12, wy + 38, hb_url_buf, 0x000F172A);
    hb_box(fb, st, wx + 245, wy + 32, 50, 20, 0x0016A34A); font_draw_text(fb, st, mw, mh, wx + 260, wy + 38, "GO", 0x00FFFFFF);
    hb_box(fb, st, wx + 300, wy + 32, 68, 20, 0x002563EB); font_draw_text(fb, st, mw, mh, wx + 310, wy + 38, "SCAN", 0x00FFFFFF);
    hb_box(fb, st, wx + 8, wy + 56, 105, 18, 0x00E2E8F0); font_draw_text(fb, st, mw, mh, wx + 16, wy + 61, "Google.com", 0x001D4ED8);
    hb_box(fb, st, wx + 118, wy + 56, 105, 18, 0x00FEE2E2); font_draw_text(fb, st, mw, mh, wx + 126, wy + 61, "YouTube.com", 0x00DC2626);
    hb_box(fb, st, wx + 228, wy + 56, 140, 18, 0x00E0F2FE); font_draw_text(fb, st, mw, mh, wx + 236, wy + 61, "Example.com", 0x000369A1);
    hb_box(fb, st, wx + 8, wy + 78, ww - 16, wh - 106, 0x00FFFFFF);
    int cols = (ww - 28) / 8; if (cols < 20) cols = 20;
    int rows = (wh - 114) / 14; if (rows > 11) rows = 11;
    int idx = hb_scroll; while (idx > 0 && *(hb_txt_buf + idx)) idx--;
    idx = hb_scroll;
    for (int r = 0; r < rows && *(hb_txt_buf + idx); r++) {
        char line[96]; int k = 0;
        while (k < cols && *(hb_txt_buf + idx)) *(line + k++) = *(hb_txt_buf + idx++);
        *(line + k) = 0;
        font_draw_text(fb, st, mw, mh, wx + 14, wy + 84 + r * 14, line, 0x001E293B);
    }
    hb_box(fb, st, wx + 8, wy + wh - 24, ww - 16, 18, 0x000F172A);
    font_draw_text(fb, st, mw, mh, wx + 14, wy + wh - 19, hb_stat_buf, 0x0038BDF8);
}
bool freedoom_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) { return hyperbrowse_on_click(cx, cy, wx, wy); }
void freedoom_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) { hyperbrowse_draw(fb, st, mw, mh, wx, wy, ww, wh); }
