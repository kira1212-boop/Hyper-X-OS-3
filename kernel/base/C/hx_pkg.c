#include <stdint.h>

extern int c_ata_write_sector(uint32_t, const uint8_t*);
extern int c_ata_read_sector(uint32_t, uint8_t*);

static char pkg_log[128] = "HXB / HPX / HPX.VX ENGINE READY";
static int hpx_mounted = 0, hxb_runs = 0;

int hx_vx_compress(const uint8_t* src, uint32_t len, uint8_t* dst, uint32_t max_out) {
    uint32_t i = 0, o = 8;
    if (max_out < 12) return 0;
    dst[0]='H'; dst[1]='P'; dst[2]='X'; dst[3]='V'; dst[4]='X'; dst[5]=3;
    dst[6]=(uint8_t)(len & 0xFF); dst[7]=(uint8_t)((len >> 8) & 0xFF);
    while (i < len && o + 2 <= max_out) {
        uint8_t run = 1;
        while (i + run < len && run < 250 && src[i + run] == src[i]) run++;
        dst[o++] = run; dst[o++] = src[i];
        i += run;
    }
    return (int)o;
}

int hx_vx_decompress(const uint8_t* src, uint32_t len, uint8_t* dst, uint32_t max_out) {
    if (len < 8 || src[0]!='H' || src[1]!='P' || src[2]!='X' || src[3]!='V' || src[4]!='X') return 0;
    uint32_t i = 8, o = 0;
    while (i + 1 < len && o < max_out) {
        uint8_t run = src[i++], val = src[i++];
        while (run-- && o < max_out) dst[o++] = val;
    }
    hpx_mounted++;
    return (int)o;
}

int hx_exec_hxb(const uint8_t* bin, uint32_t len) {
    if (len < 16 || bin[0]!='H' || bin[1]!='X' || bin[2]!='B' || bin[3]!='I' || bin[4]!='N') return -1;
    uint32_t code_sz = (uint32_t)(bin[8] | (bin[9] << 8));
    if (16 + code_sz > len || code_sz > 4096) return -2;
    static uint8_t exec_buf[4096] __attribute__((aligned(16)));
    for (uint32_t i = 0; i < code_sz; i++) exec_buf[i] = bin[16 + i];
    typedef int (*hxb_fn_t)(void);
    int res = ((hxb_fn_t)exec_buf)();
    hxb_runs++;
    return res;
}

void hx_pkg_boot_init(void) {
    static const uint8_t sample_hpx[] = {'H','P','X','0','3',1, 1,0, 'i','n','i','t','.','h','x','b'};
    static uint8_t vx_buf[64], raw_buf[64];
    int vlen = hx_vx_compress(sample_hpx, sizeof(sample_hpx), vx_buf, sizeof(vx_buf));
    hx_vx_decompress(vx_buf, (uint32_t)vlen, raw_buf, sizeof(raw_buf));
}

const char* hx_pkg_status(void) { return pkg_log; }
int hx_pkg_get_mounted(void) { return hpx_mounted; }
int hx_pkg_get_runs(void) { return hxb_runs; }
