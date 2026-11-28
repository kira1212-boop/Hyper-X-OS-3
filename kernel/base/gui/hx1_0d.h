#pragma once
#include <stdint.h>

struct HX1Window {
    bool active, minimized, maximized;
    int32_t app_id, x, y, w, h, ox, oy, ow, oh;
};

void hx1_0d_init(void);
void hx1_0d_open(int32_t app_id, uint32_t scr_w, uint32_t scr_h);
void hx1_0d_close_all(void);
int32_t hx1_0d_focused_app(void);
int hx1_0d_cursor_mode(int32_t cx, int32_t cy);
bool hx1_0d_handle_mouse(int32_t cx, int32_t cy, bool down, bool prev_down, uint32_t scr_w, uint32_t scr_h, int32_t tb_pos, int32_t tb_thick);
void hx1_0d_render_all(uint32_t* d, uint32_t st, uint32_t gw, uint32_t gh, int visual_mode, int alpha_pct, uint8_t win_grad, uint8_t max_grad, uint8_t cls_grad);
