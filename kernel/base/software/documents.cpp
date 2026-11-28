#include <stdint.h>
#include <stddef.h>

extern "C" void* rust_kmalloc(size_t size);
extern void font_draw_text(uint32_t* fb, uint32_t stride, uint32_t max_w, uint32_t max_h,
                           int32_t x, int32_t y, const char* str, uint32_t color);
extern "C" int hxfs_add_entry(const char* name, const char* content, bool is_dir);

static char* doc_buf = nullptr;
static int doc_len = 0;
static int doc_num = 1;

static void ensure_doc_buf() {
    if (!doc_buf) {
        doc_buf = (char*)rust_kmalloc(256);
        const char* init = "MY DOCUMENT";
        int i = 0;
        for (; *(init + i) != '\0'; i++) *(doc_buf + i) = *(init + i);
        *(doc_buf + i) = '\0';
        doc_len = i;
    }
}

static void box(uint32_t* fb, uint32_t stride, int32_t sx, int32_t sy, int32_t w, int32_t h, uint32_t col) {
    for (int32_t y = sy; y < sy + h; y++) {
        for (int32_t x = sx; x < sx + w; x++) {
            *(fb + y * stride + x) = col;
        }
    }
}

extern "C" int documents_save_text(const char* text) {
    char* fname = (char*)rust_kmalloc(16);
    *(fname + 0) = 'D'; *(fname + 1) = 'O'; *(fname + 2) = 'C';
    *(fname + 3) = (char)('0' + (doc_num % 10));
    *(fname + 4) = '.'; *(fname + 5) = 'D'; *(fname + 6) = 'O'; *(fname + 7) = 'C';
    *(fname + 8) = '\0';
    doc_num++;
    return hxfs_add_entry(fname, text, false);
}

extern "C" int documents_make_new(void) {
    ensure_doc_buf();
    return documents_save_text(doc_buf);
}

void documents_on_key(char c) {
    ensure_doc_buf();
    if (c == '\b') {
        if (doc_len > 0) *(doc_buf + (--doc_len)) = '\0';
    } else if (c >= 32 && c <= 126 && doc_len < 140) {
        *(doc_buf + (doc_len++)) = c;
        *(doc_buf + doc_len) = '\0';
    }
}

void documents_draw(uint32_t* fb, uint32_t stride, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    ensure_doc_buf();
    box(fb, stride, wx + 12, wy + 40, 100, 24, 0x00D97706);
    font_draw_text(fb, stride, mw, mh, wx + 20, wy + 48, "SAVE DOC", 0x00FFFFFF);

    box(fb, stride, wx + 12, wy + 72, ww - 24, wh - 84, 0x00FFFFFF);
    font_draw_text(fb, stride, mw, mh, wx + 20, wy + 84, doc_buf, 0x00111827);
}

bool documents_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    if (cx >= wx + 12 && cx <= wx + 112 && cy >= wy + 40 && cy <= wy + 64) {
        documents_make_new();
        return true;
    }
    return false;
}
