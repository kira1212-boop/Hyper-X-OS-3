#include <stdint.h>
extern void boot_set_custom_bset(const uint16_t*);
#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern "C" void rust_beep(uint32_t, uint32_t);
extern "C" int c_ata_write_sector(uint32_t, const uint8_t*);
extern "C" int c_ata_read_sector(uint32_t, uint8_t*);

static uint16_t song_notes[12] = {262, 330, 392, 494, 587, 0, 0, 0, 0, 0, 0, 0};
static uint16_t song_ms[12]    = {150, 150, 180, 200, 300, 150, 150, 150, 150, 150, 150, 150};
static char song_name[24] = "CALM CHIME";
static int name_len = 10, cur_step = 0, play_step = 0, sm_tick = 0;
static bool sm_loop = false, sm_playing = false, boot_loaded = false, name_edit = false;

static const uint16_t P_FREQ[10] = {262, 294, 330, 349, 392, 440, 494, 523, 587, 659};
static const char* P_NAME[10] = {"C4", "D4", "E4", "F4", "G4", "A4", "B4", "C5", "D5", "E5"};

static const char* note_label(uint16_t f) {
    if (f == 0) return "--";
    for (int i = 0; i < 10; i++) if (P_FREQ[i] == f) return P_NAME[i];
    return "NT";
}

extern "C" void hx_play_boot_chime(void) {
    if (!boot_loaded) {
        boot_loaded = true;
        uint8_t sec[512];
        if (c_ata_read_sector(135, sec) && sec[0]=='H' && sec[1]=='X' && sec[2]=='S' && sec[3]=='2') {
            for (int i = 0; i < 12; i++) {
                song_notes[i] = (uint16_t)(sec[8 + i*2] | (sec[9 + i*2] << 8));
                song_ms[i]    = (uint16_t)(sec[32 + i*2] | (sec[33 + i*2] << 8));
            }
            for (int i = 0; i < 18; i++) song_name[i] = (char)sec[64 + i];
            song_name[20] = 0; name_len = 0; while (song_name[name_len]) name_len++;
        }
    }
    for (int i = 0; i < 12; i++) if (song_notes[i] > 0) rust_beep(song_notes[i], song_ms[i]);
}

static void sm_save_disk(void) {
    uint8_t sec[512] = {'H','X','S','2'};
    for (int i = 0; i < 12; i++) {
        sec[8 + i*2]  = song_notes[i] & 0xFF; sec[9 + i*2]  = (song_notes[i] >> 8) & 0xFF;
        sec[32 + i*2] = song_ms[i] & 0xFF;    sec[33 + i*2] = (song_ms[i] >> 8) & 0xFF;
    }
    for (int i = 0; i < 18; i++) sec[64 + i] = (uint8_t)song_name[i];
    c_ata_write_sector(135, sec);
}

void soundmaker_on_key(char c) {
    if (!name_edit) return;
    if (c == '\n' || c == '\r') { name_edit = false; sm_save_disk(); return; }
    if ((c == '\b' || c == 127) && name_len > 0) song_name[--name_len] = 0;
    else if (c >= 32 && c < 127 && name_len < 16) { song_name[name_len++] = c; song_name[name_len] = 0; }
}

void soundmaker_tick(void) {
    if (!sm_playing) return;
    if (++sm_tick < 12) return;
    sm_tick = 0;
    if (play_step >= 12) {
        if (sm_loop) play_step = 0; else { sm_playing = false; return; }
    }
    if (song_notes[play_step] > 0) rust_beep(song_notes[play_step], song_ms[play_step]);
    play_step++;
}

void soundmaker_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    if (cy >= wy + 34 && cy <= wy + 52) { name_edit = !name_edit; return; }
    if (cy >= wy + 58 && cy <= wy + 96) {
        int k = (cx - (wx + 12)) / 38;
        if (k >= 0 && k < 10) {
            song_notes[cur_step] = P_FREQ[k];
            rust_beep(P_FREQ[k], song_ms[cur_step]);
            cur_step = (cur_step + 1) % 12;
        }
        return;
    }
    if (cy >= wy + 104 && cy <= wy + 128) {
        int s = (cx - (wx + 12)) / 32;
        if (s >= 0 && s < 12) cur_step = s;
        return;
    }
    if (cy >= wy + 136 && cy <= wy + 158) {
        if (cx >= wx + 12 && cx <= wx + 76)  { sm_playing = true; play_step = 1; sm_tick = 0; if (song_notes[0] > 0) rust_beep(song_notes[0], song_ms[0]); }
        if (cx >= wx + 82 && cx <= wx + 146) { sm_playing = false; }
        if (cx >= wx + 152 && cx <= wx + 228){ sm_loop = !sm_loop; }
        if (cx >= wx + 234 && cx <= wx + 314){ song_ms[cur_step] = (song_ms[cur_step] >= 450) ? 100 : (uint16_t)(song_ms[cur_step] + 100); }
        if (cx >= wx + 320 && cx <= wx + 388){ song_notes[cur_step] = 0; cur_step = (cur_step + 1) % 12; }
        return;
    }
    if (cy >= wy + 166 && cy <= wy + 188) {
        if (cx >= wx + 12 && cx <= wx + 190) { sm_save_disk(); rust_beep(587, 140); }
        if (cx >= wx + 200 && cx <= wx + 300){ for (int i=0;i<12;i++) song_notes[i]=0; cur_step=0; }
    }
}

void soundmaker_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    (void)ww; (void)wh;
    font_draw_text(fb, st, mw, mh, wx + 12, wy + 38, "SONG NAME:", 0x0038BDF8);
    font_draw_text(fb, st, mw, mh, wx + 100, wy + 38, song_name, name_edit ? 0x00FACC15 : 0x0022C55E);
    font_draw_text(fb, st, mw, mh, wx + 250, wy + 38, name_edit ? "[ENTER=OK]" : "[CLICK=RENAME]", 0x0094A3B8);
    for (int i = 0; i < 10; i++) {
        for (int32_t y = wy + 58; y < wy + 96; y++)
            for (int32_t x = wx + 12 + i * 38; x < wx + 46 + i * 38; x++)
                fb[y * st + x] = (i % 2 == 0) ? 0x00F8FAFC : 0x00CBD5E1;
        font_draw_text(fb, st, mw, mh, wx + 18 + i * 38, wy + 74, P_NAME[i], 0x000F172A);
    }
    for (int i = 0; i < 12; i++) {
        uint32_t bg = (sm_playing && play_step == i) ? 0x0022C55E : ((cur_step == i) ? 0x002563EB : 0x001E293B);
        for (int32_t y = wy + 104; y < wy + 128; y++)
            for (int32_t x = wx + 12 + i * 32; x < wx + 41 + i * 32; x++) fb[y * st + x] = bg;
        font_draw_text(fb, st, mw, mh, wx + 16 + i * 32, wy + 112, note_label(song_notes[i]), 0x00FFFFFF);
    }
    char tbuf[8] = {'T',':', (char)('0'+(song_ms[cur_step]/100)), '0','0','m','s', 0};
    font_draw_text(fb, st, mw, mh, wx + 16,  wy + 142, "[PLAY]", 0x0022C55E);
    font_draw_text(fb, st, mw, mh, wx + 86,  wy + 142, "[STOP]", 0x00EF4444);
    font_draw_text(fb, st, mw, mh, wx + 154, wy + 142, sm_loop ? "LOOP:ON" : "LOOP:OFF", 0x00FACC15);
    font_draw_text(fb, st, mw, mh, wx + 236, wy + 142, tbuf, 0x0038BDF8);
    font_draw_text(fb, st, mw, mh, wx + 324, wy + 142, "[REST]", 0x00CBD5E1);
    font_draw_text(fb, st, mw, mh, wx + 16,  wy + 172, "[SAVE AS BOOT SONG]", 0x00A855F7);
    font_draw_text(fb, st, mw, mh, wx + 204, wy + 172, "[CLEAR SONG]", 0x00F43F5E);
}
