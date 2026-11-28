#include <stdint.h>
extern "C" {
    int hxfs_add_entry(const char* name, const char* content, bool is_dir);
    int asm_decode_ziponsys_hdr(const uint8_t* pkg, uint32_t len, uint32_t* out_fields);
    uint32_t asm_decode_rle_bits(const uint8_t* src, uint32_t src_len, uint8_t* dst, uint32_t max_dst);
}
static uint8_t dec_buf[16384];
extern "C" int ziponsys_install_buffer(const uint8_t* pkg, uint32_t pkg_len) {
    uint32_t hdr[3] = {0, 0, 0};
    if (!asm_decode_ziponsys_hdr(pkg, pkg_len, hdr)) return -1;
    uint32_t ring0 = hdr[1], count = hdr[2];
    if (!(ring0 & 1U)) return -2; // Requires Ring-0 privilege bit
    uint32_t pos = 16, installed = 0;
    for (uint32_t i = 0; i < count && pos + 40 <= pkg_len; i++) {
        const char* fpath = (const char*)(pkg + pos);
        uint32_t off = *(const uint32_t*)(pkg + pos + 32);
        uint32_t sz  = *(const uint32_t*)(pkg + pos + 36);
        if (off + sz <= pkg_len) {
            uint32_t out_n = asm_decode_rle_bits(pkg + off, sz, dec_buf, 16383);
            dec_buf[out_n] = 0;
            hxfs_add_entry(fpath, (const char*)dec_buf, false);
            installed++;
        }
        pos += 40;
    }
    return (int)installed;
}
