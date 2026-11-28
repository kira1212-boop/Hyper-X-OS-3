#include <stdint.h>
static inline void outb(uint16_t p, uint8_t v) { __asm__ volatile("outb %0,%1"::"a"(v),"Nd"(p)); }
static inline uint8_t inb(uint16_t p) { uint8_t r; __asm__ volatile("inb %1,%0":"=a"(r):"Nd"(p)); return r; }
static void m_wait(int w) { for (volatile int i = 0; i < 200000; i++) if (w ? !(inb(0x64) & 2) : (inb(0x64) & 1)) return; }
static void m_cmd(uint8_t c) { m_wait(1); outb(0x64, 0xD4); m_wait(1); outb(0x60, c); m_wait(0); (void)inb(0x60); }

static uint8_t pkt[3], pidx = 0;
void kernel_mouse_init(void) {
    m_wait(1); outb(0x64, 0xA8);
    m_wait(1); outb(0x64, 0x20); m_wait(0); uint8_t cfg = (inb(0x60) | 2) & ~0x20;
    m_wait(1); outb(0x64, 0x60); m_wait(1); outb(0x60, cfg);
    m_cmd(0xF6); m_cmd(0xF3); m_cmd(200); m_cmd(0xE8); m_cmd(3); m_cmd(0xE7); m_cmd(0xF4);
}
int kernel_mouse_poll(int32_t* dx, int32_t* dy, uint8_t* btn) {
    int got = 0; *dx = 0; *dy = 0;
    while (inb(0x64) & 1) {
        uint8_t st = inb(0x64), b = inb(0x60);
        if (!(st & 0x20)) continue;
        if (pidx == 0 && !(b & 0x08)) continue;
        pkt[pidx++] = b;
        if (pidx == 3) {
            pidx = 0; *btn = pkt[0] & 7;
            int32_t rx = (int32_t)pkt[1] - ((pkt[0] & 0x10) ? 256 : 0);
            int32_t ry = (int32_t)pkt[2] - ((pkt[0] & 0x20) ? 256 : 0);
            int32_t ax = rx < 0 ? -rx : rx, ay = ry < 0 ? -ry : ry;
            int32_t mult = (ax + ay > 14) ? 5 : ((ax + ay > 5) ? 4 : 3);
            *dx += rx * mult; *dy -= ry * mult; got = 1;
        }
    }
    return got;
}
