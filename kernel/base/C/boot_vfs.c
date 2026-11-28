#include <stdint.h>

extern int c_ata_write_sector(uint32_t, const uint8_t*);
extern int c_ata_read_sector(uint32_t, uint8_t*);

static int root_ready = 0, zip_extracted_count = 0;
static char root_files[16][48];
static int root_file_count = 0;

static void add_root_entry(const char* path) {
    if (root_file_count >= 16) return;
    int i = 0;
    while (path[i] && i < 46) { root_files[root_file_count][i] = path[i]; i++; }
    root_files[root_file_count++][i] = 0;
}

int boot_zip_extract_buf(const uint8_t* zip, uint32_t len) {
    uint32_t pos = 0;
    int extracted = 0;
    while (pos + 30 <= len) {
        if (zip[pos] != 'P' || zip[pos+1] != 'K' || zip[pos+2] != 3 || zip[pos+3] != 4) break;
        uint16_t comp_method = (uint16_t)(zip[pos+8] | (zip[pos+9] << 8));
        uint32_t comp_size   = (uint32_t)(zip[pos+18] | (zip[pos+19]<<8) | (zip[pos+20]<<16) | (zip[pos+21]<<24));
        uint16_t name_len    = (uint16_t)(zip[pos+26] | (zip[pos+27] << 8));
        uint16_t extra_len   = (uint16_t)(zip[pos+28] | (zip[pos+29] << 8));
        if (pos + 30 + name_len + extra_len + comp_size > len) break;
        if (comp_method == 0 && name_len > 0) {
            char full[48] = "/root/";
            int k = 6;
            for (uint16_t j = 0; j < name_len && k < 46; j++) full[k++] = (char)zip[pos + 30 + j];
            full[k] = 0;
            add_root_entry(full);
            extracted++;
        }
        pos += 30 + name_len + extra_len + comp_size;
    }
    zip_extracted_count += extracted;
    return extracted;
}

void boot_vfs_init(void) {
    root_file_count = 0;
    add_root_entry("/root/");
    add_root_entry("/root/system.cfg");
    add_root_entry("/root/boot.zip");
    add_root_entry("/root/hypernt.sys");

    static const uint8_t sample_zip[51] = {
        'P','K',3,4, 10,0, 0,0, 0,0, 0,0,0,0, 0,0,0,0,
        11,0,0,0, 11,0,0,0, 10,0, 0,0,
        'r','e','a','d','m','e','.','t','x','t',
        'H','Y','P','E','R','N','T','_','Z','I','P'
    };
    boot_zip_extract_buf(sample_zip, sizeof(sample_zip));
    root_ready = 1;
}

int boot_root_is_ready(void) { return root_ready; }
int boot_zip_count(void) { return zip_extracted_count; }
int boot_root_count(void) { return root_file_count; }
const char* boot_root_item(int idx) { return (idx >= 0 && idx < root_file_count) ? root_files[idx] : ""; }
