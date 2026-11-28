#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern "C" { void rust_beep(uint32_t, uint32_t); int c_ata_write_sector(uint32_t, const uint8_t*); int c_ata_read_sector(uint32_t, uint8_t*); }

static bool boot_snd_on = false;
static int boot_preset = 0;
static uint16_t custom_notes[8] = {523, 659, 784, 1046, 0, 0, 0, 0};

void boot_set_custom_bset(const uint16_t* n8) {
    for (int i = 0; i < 8; i++) custom_notes[i] = n8[i];
    boot_preset = 3; boot_snd_on = false;
    uint8_t sec[512] = {'B','S','E','T',3, 1,0,0};
    for (int i = 0; i < 8; i++) { sec[8 + i*2] = (uint8_t)(n8[i] & 0xFF); sec[9 + i*2] = (uint8_t)(n8[i] >> 8); }
    c_ata_write_sector(50050, sec);
}

void boot_play_jingle(void) {
    if (!boot_snd_on) return;
    if (boot_preset == 0) { rust_beep(523, 35); rust_beep(659, 35); rust_beep(784, 45); }
    else if (boot_preset == 1) { rust_beep(440, 30); rust_beep(554, 30); rust_beep(659, 30); rust_beep(880, 50); }
    else if (boot_preset == 2) { rust_beep(980, 35); }
    else { for (int i = 0; i < 8; i++) if (custom_notes[i] > 40) rust_beep(custom_notes[i], 35); }
}

void bootset_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    int32_t rx = cx - wx, ry = cy - wy;
    if (ry >= 58 && ry <= 82) {
        if (rx >= 14 && rx <= 154) boot_snd_on = !boot_snd_on;
        else if (rx >= 164 && rx <= 290) { boot_snd_on = false; boot_play_jingle(); }
    }
    if (ry >= 104 && ry <= 128) {
        int p = (rx - 14) / 96;
        if (p >= 0 && p <= 3) boot_preset = p;
    }
}

void bootset_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    (void)ww; (void)wh;
    font_draw_text(fb, st, mw, mh, wx + 14, wy + 38, "BOOTSET - STARTUP SOUND & .BSET ENCODER:", 0x00000080);
    for (int y = wy + 58; y < wy + 82; y++) for (int x = wx + 14; x < wx + 154; x++) fb[y * st + x] = boot_snd_on ? 0x0016A34A : 0x00B91C1C;
    font_draw_text(fb, st, mw, mh, wx + 22, wy + 66, boot_snd_on ? "BOOT SOUND: ON" : "BOOT SOUND: OFF", 0x00FFFFFF);
    for (int y = wy + 58; y < wy + 82; y++) for (int x = wx + 164; x < wx + 290; x++) fb[y * st + x] = 0x00000080;
    font_draw_text(fb, st, mw, mh, wx + 178, wy + 66, "TEST .BSET", 0x00FFFFFF);

    const char* prs[4] = {"CHIME 95", "HYPERNT", "BEEP 1X", "BOOT.BSET"};
    for (int i = 0; i < 4; i++) {
        uint32_t bg = (boot_preset == i) ? 0x00000080 : 0x0064748B;
        for (int y = wy + 104; y < wy + 128; y++) for (int x = wx + 14 + i * 96; x < wx + 102 + i * 96; x++) fb[y * st + x] = bg;
        font_draw_text(fb, st, mw, mh, wx + 20 + i * 96, wy + 112, prs[i], 0x00FFFFFF);
    }
    font_draw_text(fb, st, mw, mh, wx + 14, wy + 148, "TIP: CLICK [SAVE .BSET] IN SOUND MAKER!", 0x00065F46);
}
