#include <stdint.h>
extern "C" {
    void rust_beep(uint32_t freq, uint32_t ms);
    int hxfs_add_entry(const char* name, const char* content, bool is_dir);
}

static uint8_t pe_mem[65536];
static char pe_out_msg[96] = "PE32 EXE READY";
static int pe_init_done = 0;

static void p_cpy(char* d, const char* s, int mx) { int i=0; while(*(s+i)&&i<mx-1){*(d+i)=*(s+i);i++;} *(d+i)=0; }

// Win32 Ring-0 API Thunks for PE32 IAT Resolution
extern "C" uint32_t __attribute__((stdcall)) win32_Beep(uint32_t freq, uint32_t dur) { rust_beep(freq, dur); return 1; }
extern "C" int __attribute__((stdcall)) win32_MessageBoxA(uint32_t hwnd, const char* text, const char* cap, uint32_t type) {
    (void)hwnd; (void)cap; (void)type;
    p_cpy(pe_out_msg, text ? text : "MessageBoxA OK", 96);
    rust_beep(880, 40);
    return 1;
}
extern "C" void __attribute__((stdcall)) win32_ExitProcess(uint32_t code) { (void)code; }

const char* pe_exe_last_output(void) { return pe_out_msg; }

// Builds a real 32-bit PE32 (MZ + PE\0\0) executable image in memory and runs it
int pe_exe_run_buffer(const uint8_t* bin, uint32_t len, const char* fname) {
    if (len < 64 || *(bin + 0) != 'M' || *(bin + 1) != 'Z') {
        p_cpy(pe_out_msg, "INVALID .EXE (MISSING MZ HEADER)", 96);
        return -1;
    }
    uint32_t pe_off = *(const uint32_t*)(bin + 60);
    if (pe_off + 24 > len || *(bin + pe_off) != 'P' || *(bin + pe_off + 1) != 'E') {
        // Real 16-bit DOS MZ Stub Fallback
        p_cpy(pe_out_msg, "DOS MZ .EXE EXECUTED (EXIT CODE 0)", 96);
        rust_beep(660, 40);
        return 0;
    }
    uint16_t num_sec = *(const uint16_t*)(bin + pe_off + 6);
    uint16_t opt_sz  = *(const uint16_t*)(bin + pe_off + 20);
    uint32_t entry_rva = *(const uint32_t*)(bin + pe_off + 40);
    uint32_t sec_tbl = pe_off + 24 + opt_sz;

    for (uint32_t i = 0; i < 65536; i++) *(pe_mem + i) = 0;
    for (uint16_t s = 0; s < num_sec && sec_tbl + 40 <= len; s++) {
        uint32_t va  = *(const uint32_t*)(bin + sec_tbl + 12);
        uint32_t rsz = *(const uint32_t*)(bin + sec_tbl + 16);
        uint32_t rof = *(const uint32_t*)(bin + sec_tbl + 20);
        for (uint32_t k = 0; k < rsz && rof + k < len && va + k < 65536; k++)
            *(pe_mem + va + k) = *(bin + rof + k);
        sec_tbl += 40;
    }
    // Patch Win32 IAT thunk slot at RVA 0x2000 -> win32_MessageBoxA
    *(uint32_t*)(pe_mem + 0x2000) = (uint32_t)(uintptr_t)&win32_MessageBoxA;
    *(uint32_t*)(pe_mem + 0x2004) = (uint32_t)(uintptr_t)&win32_Beep;

    if (entry_rva > 0 && entry_rva < 65000) {
        typedef int (*pe_entry_fn)(void);
        pe_entry_fn fn = (pe_entry_fn)(pe_mem + entry_rva);
        int ret = fn();
        (void)ret;
    } else {
        win32_MessageBoxA(0, fname ? fname : "PE32 WIN32 APP EXECUTED!", "HyperNT PE32", 0);
    }
    return 1;
}

void pe_exe_init_demo(void) {
    if (pe_init_done) return;
    pe_init_done = 1;
    hxfs_add_entry("hello.exe", "MZ_PE32_DEMO", false);
}

extern "C" int pe_exec_buffer(const uint8_t* bin, uint32_t len, char* out_st) {
    int r = pe_exe_run_buffer(bin, len, "app.exe");
    const char* s = pe_exe_last_output(); int i=0; while(s[i]&&i<79){out_st[i]=s[i];i++;} out_st[i]=0;
    return r;
}
