#include <stdint.h>

static uint32_t wp_slots[8][800 * 600];
static char wp_names[8][32];
static int wp_loaded = 0, wp_active_slot = 0;

extern "C" void bmp_wp_register_raw(const char* name, const uint8_t* rgb800x600) {
    if (wp_loaded >= 8 || !rgb800x600) return;
    int i = 0; while (name && name[i] && i < 31) { wp_names[wp_loaded][i] = name[i]; i++; }
    wp_names[wp_loaded][i] = 0;
    for (int p = 0; p < 800 * 600; p++) {
        uint32_t r = rgb800x600[p * 3], g = rgb800x600[p * 3 + 1], b = rgb800x600[p * 3 + 2];
        wp_slots[wp_loaded][p] = (r << 16) | (g << 8) | b;
    }
    wp_loaded++;
}

extern "C" void bmp_wp_register_mod(const uint8_t* data, uint32_t size) { (void)data; (void)size; }
void bmp_wp_select_slot(int slot) { if (slot >= 0 && slot < wp_loaded) wp_active_slot = slot; }
int bmp_wp_count(void) { return wp_loaded; }
const char* bmp_wp_name(int slot) { return (slot >= 0 && slot < wp_loaded) ? wp_names[slot] : "NONE"; }
void bmp_wp_next_seed(void) { if (wp_loaded > 0) wp_active_slot = (wp_active_slot + 1) % wp_loaded; }

void bmp_wp_draw_extra(uint32_t* fb, uint32_t st, uint32_t w, uint32_t h, int32_t mode) {
    if (wp_loaded > 0) {
        int idx = (mode >= 2 && (mode - 2) < wp_loaded) ? (mode - 2) : (wp_active_slot % wp_loaded);
        for (uint32_t y = 0; y < h; y++)
            for (uint32_t x = 0; x < w; x++)
                fb[y * st + x] = wp_slots[idx][((y * 600) / h) * 800 + ((x * 800) / w)];
        return;
    }
    for (uint32_t y = 0; y < h; y++) for (uint32_t x = 0; x < w; x++) fb[y * st + x] = 0x001E3A8A;
}
