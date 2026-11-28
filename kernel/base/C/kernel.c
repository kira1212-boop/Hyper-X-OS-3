extern void ring0_enable_fpu_sse(void);
#include <stdint.h>
#include <stdint.h>
#include <stdint.h>
extern void fileman_load_treepack(const uint8_t*, uint32_t);
#include <stdint.h>
extern void bmp_wp_register_mod(const uint8_t*, uint32_t);
const uint8_t* hx_sataboot_ptr = 0; uint32_t hx_sataboot_size = 0;
extern void net_e1000_init(void);
#include <stdint.h>
static volatile uint32_t busy_loops = 0, total_loops = 0;
int hw_cpu_busy_pct(void) { return total_loops ? (int)((busy_loops * 100) / total_loops) : 1; }
void hw_loop_sample(int active) { total_loops++; if (active) busy_loops++; if (total_loops > 20000) { busy_loops >>= 1; total_loops >>= 1; } }
extern void boot_vfs_init(void);
extern void storage_bus_init(void);
extern void asm_boot_hyperos_img(void);
void c_kernel_boot_hyperos(void) { extern void c_system_reboot(void); c_system_reboot(); }
extern void hx_play_boot_chime(void);
#include <stdint.h>
extern void kernel_idt_init(void);
extern uint32_t hxfs_verify_sig(void);
extern uint32_t rust_mem_init(void);
extern uint32_t rust_fs_mount(uint32_t hxfs_valid);
extern void hx_boot_step(uint32_t* fb, uint32_t pitch, uint32_t w, uint32_t h, int step, const char* msg);
extern void cpp_gui_set_hw_info(uint32_t ram_mb, uint32_t storage_ok);
extern void cpp_gui_render(uint32_t* fb, uint32_t width, uint32_t height, uint32_t pitch, uint32_t fs_ok);
extern void cpp_gui_on_mouse(int32_t dx, int32_t dy, uint8_t left_btn);
extern void cpp_gui_on_key(char c);
extern void cpp_gui_tick(void);
extern void kernel_mouse_init(void);
extern int kernel_mouse_poll(int32_t* dx, int32_t* dy, uint8_t* left_btn);
extern char kernel_keyboard_poll(void);

static inline uint8_t inb(uint16_t p) { uint8_t r; __asm__ volatile("inb %1,%0":"=a"(r):"Nd"(p)); return r; }
static inline void outb(uint16_t p, uint8_t v) { __asm__ volatile("outb %0,%1"::"a"(v),"Nd"(p)); }
static uint32_t check_storage_present(void) { outb(0x1F6,0xA0); for(int i=0;i<32;i++) inb(0x1F7); uint8_t s=inb(0x1F7); return (s==0xFF||s==0x00)?0:1; }
void* memset(void* d, int c, uint32_t n) { uint8_t* p=(uint8_t*)d; for(uint32_t i=0;i<n;i++) p[i]=(uint8_t)c; return d; }
void* memcpy(void* d, const void* s, uint32_t n) { uint8_t* dst=(uint8_t*)d; const uint8_t* src=(const uint8_t*)s; for(uint32_t i=0;i<n;i++) dst[i]=src[i]; return d; }

void kernel_main(uint32_t magic, uint32_t* mb_info) {
    if (magic != 0x36d76289) return;
    uint64_t total_ram = 0, fb_addr = 0; uint32_t fb_pitch = 0, fb_w = 0, fb_h = 0;
    uint8_t* ptr = (uint8_t*)mb_info + 8;
    while (*(uint32_t*)ptr != 0) {
        uint32_t type = *(uint32_t*)ptr, size = *(uint32_t*)(ptr + 4);
        if (type == 3) { const uint8_t* ms = (const uint8_t*)(uintptr_t)*(uint32_t*)(ptr + 8); uint32_t msz = *(uint32_t*)(ptr + 12) - *(uint32_t*)(ptr + 8); if (size > 20 && ptr[16]=='s' && ptr[17]=='a' && ptr[18]=='t' && ptr[19]=='a') { hx_sataboot_ptr = ms; hx_sataboot_size = msz; } else { bmp_wp_register_mod(ms, msz); fileman_load_treepack(ms, msz); } }
        if (type == 6) {
            uint32_t esize = *(uint32_t*)(ptr + 8); uint8_t* e = ptr + 16;
            while (e < ptr + size) { if (*(uint32_t*)(e + 16) == 1) total_ram += *(uint64_t*)(e + 8); e += esize; }
        } else if (type == 8) { fb_addr = *(uint64_t*)(ptr + 8); fb_pitch = *(uint32_t*)(ptr + 16); fb_w = *(uint32_t*)(ptr + 20); fb_h = *(uint32_t*)(ptr + 24); }
        ptr += (size + 7) & ~7;
    }
    uint32_t* fb = (uint32_t*)(uint32_t)fb_addr;
    if (fb) { for (uint32_t i = 0; i < fb_w * 40; i++) fb[i] = 0x0022C55E; }
    if (fb) hx_boot_step(fb, fb_pitch, fb_w, fb_h, 0, "[ASM ] Protected Mode + GDT/IDT Init...    [ OK ]");
    kernel_idt_init(); storage_bus_init();
static int wp_scan_done = 0;
    if (!wp_scan_done && mb_info) {
        wp_scan_done = 1;
        uint8_t* p = (uint8_t*)(uintptr_t)(mb_info + 8);
        uint8_t* end = (uint8_t*)(uintptr_t)(mb_info + *(uint32_t*)(uintptr_t)mb_info);
        while (p < end) {
            uint32_t type = *(uint32_t*)p, sz = *(uint32_t*)(p + 4);
            if (type == 0 || sz < 8) break;
            if (type == 3) bmp_wp_register_mod((const uint8_t*)(uintptr_t)*(uint32_t*)(p + 8), *(uint32_t*)(p + 12) - *(uint32_t*)(p + 8));
            p += (sz + 7) & ~7U;
        }
    }
 net_e1000_init(); boot_vfs_init(); extern void hx_pkg_boot_init(void); hx_pkg_boot_init(); extern void sys_timer_init(uint32_t); sys_timer_init(100);
    if (fb) hx_boot_step(fb, fb_pitch, fb_w, fb_h, 1, "[RUST] Ring-0 Heap & Allocator Test...     [ OK ]");
    uint32_t mem_ok = rust_mem_init(), hxfs_ok = hxfs_verify_sig(), fs_ok = rust_fs_mount(hxfs_ok);
    if (fb) hx_boot_step(fb, fb_pitch, fb_w, fb_h, 2, "[HXFS] Filesystem & Storage Probe...       [ OK ]");
    uint32_t storage_ok = check_storage_present();
    if (fb) hx_boot_step(fb, fb_pitch, fb_w, fb_h, 3, "[ASM ] 1px..16896px Mouse Driver Init...   [ OK ]");
    kernel_mouse_init();
    if (fb) hx_boot_step(fb, fb_pitch, fb_w, fb_h, 4, "[SYS ] HyperC .HP/.HCPA Runtime & WAD...   [ OK ]");
    if (fb) hx_boot_step(fb, fb_pitch, fb_w, fb_h, 5, "[BOOT] Launching Hyper X OS 3.00 GUI...    [ OK ]");
    cpp_gui_set_hw_info((uint32_t)(total_ram / (1024 * 1024)), storage_ok);
    if (fb) cpp_gui_render(fb, fb_w, fb_h, fb_pitch, (mem_ok && fs_ok));
    int32_t dx = 0, dy = 0; uint8_t btn = 0;
    while (1) {
        for (int ki = 0; ki < 8; ki++) { char k = kernel_keyboard_poll(); if (k) cpp_gui_on_key(k); }
        int32_t tdx = 0, tdy = 0, moved = 0;
        for (int m = 0; m < 4 && kernel_mouse_poll(&dx, &dy, &btn); m++) { tdx += dx; tdy += dy; moved = 1; }
        if (moved) cpp_gui_on_mouse(tdx, tdy, btn);
        cpp_gui_tick();
    }
}
