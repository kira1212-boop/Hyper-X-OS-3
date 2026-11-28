#include <stdint.h>
static inline void outb(uint16_t p, uint8_t v) { __asm__ volatile("outb %0,%1"::"a"(v),"Nd"(p)); }
static inline uint8_t inb(uint16_t p) { uint8_t v; __asm__ volatile("inb %1,%0":"=a"(v):"Nd"(p)); return v; }
static uint8_t cmos_rd(uint8_t r) { outb(0x70, r | 0x80); return inb(0x71); }
static uint8_t bcd(uint8_t b) { return ((b >> 4) * 10) + (b & 0x0F); }

void hw_cmos_read_datetime(uint8_t* hh, uint8_t* mm, uint8_t* ss, uint8_t* dd, uint8_t* mo, uint8_t* yy) {
    while (cmos_rd(0x0A) & 0x80);
    uint8_t s = cmos_rd(0x00), m = cmos_rd(0x02), h = cmos_rd(0x04);
    uint8_t d = cmos_rd(0x07), o = cmos_rd(0x08), y = cmos_rd(0x09), rb = cmos_rd(0x0B);
    if (!(rb & 0x04)) { s = bcd(s); m = bcd(m); h = bcd(h & 0x7F); d = bcd(d); o = bcd(o); y = bcd(y); }
    *hh = h % 24; *mm = m % 60; *ss = s % 60; *dd = d; *mo = o; *yy = y;
}

int hw_battery_read(uint8_t* out_pct, uint8_t* out_charging) {
    outb(0x66, 0x80);
    for (volatile int i = 0; i < 800; i++) if (!(inb(0x66) & 2)) break;
    outb(0x62, 0x10);
    for (volatile int i = 0; i < 800; i++) if (inb(0x66) & 1) break;
    uint8_t v = inb(0x62);
    if (v >= 1 && v <= 100) { *out_pct = v; *out_charging = (inb(0x66) & 8) ? 1 : 0; return 1; }
    *out_pct = 100; *out_charging = 1; return 0;
}
