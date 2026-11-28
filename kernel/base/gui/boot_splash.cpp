#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern "C" void hx_play_boot_chime(void);

extern "C" void hx_boot_step(uint32_t* fb, uint32_t pitch, uint32_t w, uint32_t h, int step, const char* msg) {
    uint32_t st = pitch / 4;
    if (!fb || w < 560 || h < 560) return;
    int32_t bx = (int32_t)(w - 560) / 2, by = (int32_t)(h - 560) / 2;
    if (step == 0) {
        hx_play_boot_chime();
        for (int32_t y = by; y < by + 560; y++)
            for (int32_t x = bx; x < bx + 560; x++) {
                uint32_t c = 0x00C0C0C0;
                if (y <= by + 1 || x <= bx + 1) c = 0x00FFFFFF;
                else if (y >= by + 558 || x >= bx + 558) c = 0x00404040;
                else if (y >= by + 32 && y < by + 506 && x >= bx + 12 && x < bx + 548) c = 0x00000080;
                fb[y * st + x] = c;
            }
        for (int32_t y = by + 3; y < by + 27; y++)
            for (int32_t x = bx + 3; x < bx + 557; x++) fb[y * st + x] = 0x00000080;
        font_draw_text(fb, st, w, h, bx + 12, by + 11, "HYPER X OS 3.00 [HyperNT] - KERNEL INIT", 0x00FFFFFF);
    }
    font_draw_text(fb, st, w, h, bx + 20, by + 46 + step * 20, msg, 0x00FFFFFF);
    int32_t pw = ((step + 1) * 532) / 6;
    for (int32_t y = by + 516; y < by + 544; y++)
        for (int32_t x = bx + 14; x < bx + 14 + pw; x++) {
            uint32_t r = ((x - bx) * 180) / 560, g = 80 + ((x - bx) * 140) / 560, b = 220;
            fb[y * st + x] = (r << 16) | (g << 8) | b;
        }
}
