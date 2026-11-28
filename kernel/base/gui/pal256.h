#ifndef PAL256_H
#define PAL256_H
#include <stdint.h>
extern int widget_get_pal_scheme(void);
extern int widget_get_brightness(void);
static inline uint32_t pal256_snap(uint32_t rgb, int scheme) {
    uint32_t r = (rgb >> 16) & 0xFF, g = (rgb >> 8) & 0xFF, b = rgb & 0xFF;
    if (scheme == 1) { uint32_t t = r; r = b; b = t; }
    else if (scheme == 2) { r >>= 1; g >>= 1; }
    else if (scheme == 3) { r >>= 2; b >>= 2; }
    int br = widget_get_brightness();
    if (br < 25) br = 25; if (br > 100) br = 100;
    r = (r * (uint32_t)br) / 100U; g = (g * (uint32_t)br) / 100U; b = (b * (uint32_t)br) / 100U;
    return ((uint32_t)(((r * 5 + 127) / 255) * 51) << 16) | ((uint32_t)(((g * 5 + 127) / 255) * 51) << 8) | (uint32_t)(((b * 5 + 127) / 255) * 51);
}
#endif
