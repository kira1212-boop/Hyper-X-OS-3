#include <stdint.h>

static volatile uint32_t sys_ticks = 0;

void sys_timer_init(uint32_t hz) {
    uint32_t div = 1193180 / (hz ? hz : 100);
    __asm__ volatile("outb %0, $0x43" :: "a"((uint8_t)0x36));
    __asm__ volatile("outb %0, $0x40" :: "a"((uint8_t)(div & 0xFF)));
    __asm__ volatile("outb %0, $0x40" :: "a"((uint8_t)(div >> 8)));
}

void sys_tick_inc(void) { sys_ticks++; }
uint32_t sys_get_ticks(void) { return sys_ticks; }
void sys_cpu_relax(void) { __asm__ volatile("pause"); }

void c_system_shutdown(void) {
    __asm__ volatile("cli");
    __asm__ volatile("outw %0, %1" : : "a"((uint16_t)0x2000), "Nd"((uint16_t)0x604));
    __asm__ volatile("outw %0, %1" : : "a"((uint16_t)0x2000), "Nd"((uint16_t)0xB004));
    __asm__ volatile("outw %0, %1" : : "a"((uint16_t)0x3400), "Nd"((uint16_t)0x4004));
    for (;;) __asm__ volatile("hlt");
}
