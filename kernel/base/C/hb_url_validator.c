#include <stdint.h>

static int hb_pre(const char* s, const char* p, int n) {
    for (int i = 0; i < n; i++) if (*(s + i) != *(p + i)) return 0;
    return 1;
}

int is_valid_protocol(const char* url) {
    if (!url) return 0;
    if (hb_pre(url, "http://", 7) || hb_pre(url, "https://", 8)) return 1;
    return 0;
}

void hb_parse_url(const char* url, char* host, int hmax, char* path, int pmax) {
    const char* p = url;
    if (hb_pre(p, "https://", 8)) p += 8;
    else if (hb_pre(p, "http://", 7)) p += 7;
    int hi = 0, pi = 0;
    while (*p && *p != '/' && hi + 1 < hmax) *(host + hi++) = *p++;
    *(host + hi) = 0;
    if (*p == '/') {
        while (*p && pi + 1 < pmax) *(path + pi++) = *p++;
    } else {
        *(path + pi++) = '/';
    }
    *(path + pi) = 0;
}
