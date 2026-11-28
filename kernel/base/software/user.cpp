#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern "C" {
    int c_ata_write_sector(uint32_t lba, const uint8_t* buf);
    int c_ata_read_sector(uint32_t lba, uint8_t* buf);
    void gui_mark_installed_boot(void);
}

static char u_names[4][16];
static char u_passes[4][16];
static int u_count = 1, u_active = 0;

static void scpy(char* d, const char* s) { int i=0; while(s&&s[i]&&i<15){d[i]=s[i];i++;} d[i]=0; }

void user_save_disk(void) {
    uint8_t sec[512] = {0};
    const char* hdr = "{\"hx_users_json\":1,\"name\":\"";
    int p = 0; while (hdr[p]) { sec[p] = (uint8_t)hdr[p]; p++; }
    for (int i = 0; u_names[0][i]; i++) sec[p++] = (uint8_t)u_names[0][i];
    const char* mid = "\",\"pass\":\"";
    int m = 0; while (mid[m]) sec[p++] = (uint8_t)mid[m++];
    for (int i = 0; u_passes[0][i]; i++) sec[p++] = (uint8_t)u_passes[0][i];
    const char* end = "\",\"installed\":1}";
    int e = 0; while (end[e]) sec[p++] = (uint8_t)end[e++];
    c_ata_write_sector(50200U, sec);
}

void user_load_disk(void) {
    scpy(u_names[0], "ADMIN"); u_passes[0][0] = 0;
    uint8_t sec[512] = {0};
    if (!c_ata_read_sector(50200U, sec)) return;
    const char* s = (const char*)sec;
    if (s[0] != '{' || s[1] != '"') return;
    for (int i = 0; i < 460; i++) {
        if (s[i]=='"' && s[i+1]=='n' && s[i+2]=='a' && s[i+3]=='m' && s[i+4]=='e' && s[i+5]=='"') {
            int k = i + 8, j = 0;
            while (s[k] && s[k] != '"' && j < 15) u_names[0][j++] = s[k++];
            u_names[0][j] = 0;
        }
        if (s[i]=='"' && s[i+1]=='p' && s[i+2]=='a' && s[i+3]=='s' && s[i+4]=='s' && s[i+5]=='"') {
            int k = i + 8, j = 0;
            while (s[k] && s[k] != '"' && j < 15) u_passes[0][j++] = s[k++];
            u_passes[0][j] = 0;
        }
        if (s[i]=='i' && s[i+1]=='n' && s[i+2]=='s' && s[i+3]=='t') gui_mark_installed_boot();
    }
}

extern "C" void user_sync_primary(const char* name, const char* pass) {
    if (name && name[0]) scpy(u_names[0], name);
    if (pass) scpy(u_passes[0], pass);
    user_save_disk();
}

int user_get_count(void) { return u_count; }
int user_get_active(void) { return u_active; }
void user_select_idx(int idx) { if (idx >= 0 && idx < u_count) u_active = idx; }
const char* user_get_name(int idx) { return (idx >= 0 && idx < u_count) ? u_names[idx] : "ADMIN"; }
const char* user_get_pass(int idx) { return (idx >= 0 && idx < u_count) ? u_passes[idx] : ""; }

void user_on_key(char c) {
    int l = 0; while (u_names[0][l]) l++;
    if ((c == '\b' || c == 127) && l > 0) { u_names[0][l - 1] = 0; user_save_disk(); }
    else if (c >= 32 && c < 127 && l < 14) { u_names[0][l] = c; u_names[0][l + 1] = 0; user_save_disk(); }
}
bool user_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) { (void)cx;(void)cy;(void)wx;(void)wy; user_save_disk(); return true; }
void user_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    (void)ww;(void)wh;
    font_draw_text(fb, st, mw, mh, wx + 16, wy + 40, "PERSISTENT USERS.JSON (LBA 50200):", 0x00000080);
    font_draw_text(fb, st, mw, mh, wx + 16, wy + 64, u_names[0], 0x0016A34A);
    font_draw_text(fb, st, mw, mh, wx + 16, wy + 88, "TYPE TO RENAME USER & AUTO-SAVE JSON", 0x00000000);
}
