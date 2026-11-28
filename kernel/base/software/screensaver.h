#pragma once
#include <stdint.h>

void ss_reset_idle(void);
void ss_tick(void);
bool ss_is_active(void);
void ss_render_fullscreen(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh);
void ss_draw_settings(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh);
void ss_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy);
