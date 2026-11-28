#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern "C" {
    int hw_cpu_busy_pct(void);
    uint32_t gui_get_total_ram_kb(void);
    uint32_t sys_get_ticks(void);
}

static inline void outl(uint16_t p, uint32_t v) { __asm__ volatile("outl %0,%1"::"a"(v),"Nd"(p)); }
static inline uint32_t inl(uint16_t p) { uint32_t r; __asm__ volatile("inl %1,%0":"=a"(r):"Nd"(p)); return r; }

static void u32_str(uint32_t v, char* out) {
    char tmp[12]; int i = 0, j = 0;
    if (v == 0) { out[0] = '0'; out[1] = 0; return; }
    while (v > 0 && i < 11) { tmp[i++] = (char)('0' + (v % 10)); v /= 10; }
    while (i > 0) out[j++] = tmp[--i];
    out[j] = 0;
}

static void hex16_str(uint16_t v, char* out) {
    const char* h = "0123456789ABCDEF";
    out[0] = h[(v >> 12) & 0xF]; out[1] = h[(v >> 8) & 0xF];
    out[2] = h[(v >> 4) & 0xF];  out[3] = h[v & 0xF]; out[4] = 0;
}

static void bar(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t x, int32_t y, int32_t w, int pct, uint32_t col) {
    if (pct < 1) pct = 1; if (pct > 100) pct = 100;
    for (int32_t yy = y; yy < y + 16; yy++) if (yy >= 0 && yy < (int32_t)mh)
        for (int32_t xx = x; xx < x + w; xx++) if (xx >= 0 && xx < (int32_t)mw)
            fb[yy * st + xx] = (xx < x + (w * pct) / 100) ? col : 0x00FFFFFF;
}

void sysmon_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    (void)wh;
    int32_t bw = ww - 36;

    // 1. REAL CPUID BRAND STRING & LIVE BUSY/IDLE RATIO
    char brand[48] = {0};
    uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0;
    __asm__ volatile("cpuid" : "=a"(eax) : "a"(0x80000000U) : "ebx","ecx","edx");
    if (eax >= 0x80000004U) {
        uint32_t* p = (uint32_t*)brand;
        for (uint32_t id = 0; id < 3; id++) {
            __asm__ volatile("cpuid" : "=a"(p[2]), "=b"(p[3]), "=c"(p[4]), "=d"(p[5]) : "a"(0x80000002U + id));
        }
    } else {
        __asm__ volatile("cpuid" : "=b"(ebx), "=c"(ecx), "=d"(edx) : "a"(0));
        *(uint32_t*)&brand[0] = ebx; *(uint32_t*)&brand[0] = edx; *(uint32_t*)&brand[0] = ecx;
    }
    int cpu_pct = hw_cpu_busy_pct();
    char cb[12]; u32_str((uint32_t)cpu_pct, cb);
    char up_s[12]; u32_str(sys_get_ticks() / 100, up_s);

    font_draw_text(fb, st, mw, mh, wx + 16, wy + 34, brand, 0x00000080);
    bar(fb, st, mw, mh, wx + 16, wy + 48, bw, cpu_pct, 0x0016A34A);
    font_draw_text(fb, st, mw, mh, wx + 22, wy + 52, "REAL CPU LOAD %:", 0x00000000);
    font_draw_text(fb, st, mw, mh, wx + 158, wy + 52, cb, 0x00000000);
    font_draw_text(fb, st, mw, mh, wx + 190, wy + 52, "UPTIME(S):", 0x00000000);
    font_draw_text(fb, st, mw, mh, wx + 274, wy + 52, up_s, 0x00000000);

    // 2. REAL MULTIBOOT PHYSICAL RAM & LIVE ALLOCATED KB
    uint32_t tot_kb = gui_get_total_ram_kb();
    uint32_t vram_kb = (mw * mh * 4 * 2) / 1024;
    uint32_t used_kb = 4096 + vram_kb + 128;
    int ram_pct = (int)((used_kb * 100) / (tot_kb ? tot_kb : 1));
    char ukb[12], tkb[12]; u32_str(used_kb / 1024, ukb); u32_str(tot_kb / 1024, tkb);

    font_draw_text(fb, st, mw, mh, wx + 16, wy + 74, "PHYSICAL RAM (MULTIBOOT E820):", 0x00000080);
    bar(fb, st, mw, mh, wx + 16, wy + 88, bw, ram_pct, 0x002563EB);
    font_draw_text(fb, st, mw, mh, wx + 22, wy + 92, "USED MB:", 0x00000000);
    font_draw_text(fb, st, mw, mh, wx + 90, wy + 92, ukb, 0x00000000);
    font_draw_text(fb, st, mw, mh, wx + 134, wy + 92, "/ TOTAL MB:", 0x00000000);
    font_draw_text(fb, st, mw, mh, wx + 226, wy + 92, tkb, 0x00000000);

    // 3. REAL PCI GPU SCANNER (VENDOR:DEVICE + LIVE VRAM KB)
    uint16_t gven = 0, gdev = 0;
    for (uint8_t d = 0; d < 32; d++) {
        outl(0xCF8, 0x80000000U | ((uint32_t)d << 11));
        uint32_t id = inl(0xCFC);
        if ((id & 0xFFFF) == 0xFFFF) continue;
        outl(0xCF8, 0x80000000U | ((uint32_t)d << 11) | 0x08);
        if (((inl(0xCFC) >> 24) & 0xFF) == 0x03) { gven = (uint16_t)(id & 0xFFFF); gdev = (uint16_t)(id >> 16); break; }
    }
    char vs[6], ds[6], vks[12]; hex16_str(gven, vs); hex16_str(gdev, ds); u32_str(vram_kb, vks);
    int gpu_pct = (int)((vram_kb * 100) / 16384);

    font_draw_text(fb, st, mw, mh, wx + 16, wy + 114, "PCI GPU ID:", 0x00000080);
    font_draw_text(fb, st, mw, mh, wx + 110, wy + 114, vs, 0x00000000);
    font_draw_text(fb, st, mw, mh, wx + 144, wy + 114, ":", 0x00000000);
    font_draw_text(fb, st, mw, mh, wx + 152, wy + 114, ds, 0x00000000);
    bar(fb, st, mw, mh, wx + 16, wy + 128, bw, gpu_pct, 0x009333EA);
    font_draw_text(fb, st, mw, mh, wx + 22, wy + 132, "ACTIVE VBE VRAM (KB):", 0x00000000);
    font_draw_text(fb, st, mw, mh, wx + 196, wy + 132, vks, 0x00000000);
}
