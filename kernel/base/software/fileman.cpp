#include <stdint.h>
extern "C" int pe_exec_buffer(const uint8_t*, uint32_t, char*);
#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern const char* user_get_name(int);
extern int user_get_active(void);
extern void wallpaper_set_id(int32_t);
extern void styles_set_drag_wp(int);
extern "C" {
    int c_ata_write_sector(uint32_t, const uint8_t*);
    int c_ata_read_sector(uint32_t, uint8_t*);
}

struct FsItem { uint8_t used, is_dir, parent, wp_slot; char name[16]; };
static FsItem fs[40];
static int cur_dir = 0, sel_idx = 0, nlen = 0;
static char name_in[20] = "my_folder";
static bool fs_booted = false;

static void scpy(char* d, const char* s) { int i=0; while(s&&s[i]&&i<15){d[i]=s[i];i++;} d[i]=0; }

static void fs_save_ata(void) {
    for (int s = 0; s < 2; s++) {
        uint8_t sec[512] = {0};
        sec[0] = 'H'; sec[1] = 'X'; sec[2] = 'F'; sec[3] = '4';
        for (int i = 0; i < 20; i++) {
            int id = s * 20 + i;
            sec[8 + i * 24] = fs[id].used; sec[9 + i * 24] = fs[id].is_dir;
            sec[10 + i * 24] = fs[id].parent; sec[11 + i * 24] = fs[id].wp_slot;
            for (int k = 0; k < 16; k++) sec[12 + i * 24 + k] = (uint8_t)fs[id].name[k];
        }
        c_ata_write_sector(50120U + (uint32_t)s, sec);
    }
}

static void fs_init_once(void) {
    if (fs_booted) return; fs_booted = true;
    uint8_t sec[512] = {0};
    if (c_ata_read_sector(50120U, sec) && sec[0]=='H' && sec[1]=='X' && sec[2]=='F' && sec[3]=='4') {
        for (int s = 0; s < 2; s++) {
            c_ata_read_sector(50120U + (uint32_t)s, sec);
            for (int i = 0; i < 20; i++) {
                int id = s * 20 + i;
                fs[id].used = sec[8 + i * 24]; fs[id].is_dir = sec[9 + i * 24];
                fs[id].parent = sec[10 + i * 24]; fs[id].wp_slot = sec[11 + i * 24];
                for (int k = 0; k < 16; k++) fs[id].name[k] = (char)sec[12 + i * 24 + k];
            }
        }
        return;
    }
    const char* un = user_get_name(user_get_active());
    fs[0].used=1; fs[0].is_dir=1; fs[0].parent=0; scpy(fs[0].name, "root");
    fs[1].used=1; fs[1].is_dir=1; fs[1].parent=0; scpy(fs[1].name, "tree");
    fs[2].used=1; fs[2].is_dir=1; fs[2].parent=0; scpy(fs[2].name, "mnt");
    fs[3].used=1; fs[3].is_dir=1; fs[3].parent=3; scpy(fs[3].name, "usb");
    fs[4].used=1; fs[4].is_dir=1; fs[4].parent=2; scpy(fs[4].name, (un&&un[0]) ? un : "ADMIN");
    const char* d12[12] = {"bin","boot","dev","etc","home","lib","media","mnt","opt","sys","tmp","var"};
    for (int i = 0; i < 12; i++) { fs[5+i].used=1; fs[5+i].is_dir=1; fs[5+i].parent=5; scpy(fs[5+i].name, d12[i]); }
    const char* bmps[4] = {"wp1_photo.bmp", "wp2_photo.bmp", "wp3_photo.bmp", "wp4_photo.bmp"};
    for (int i = 0; i < 4; i++) { fs[17+i].used=1; fs[17+i].is_dir=0; fs[17+i].parent=4; fs[17+i].wp_slot=(uint8_t)(2+i); scpy(fs[17+i].name, bmps[i]); }
    fs_save_ata();
}

void fileman_on_key(char c) {
    while (name_in[nlen]) nlen++;
    if ((c == '\b' || c == 127) && nlen > 0) name_in[--nlen] = 0;
    else if (c >= 32 && c < 127 && nlen < 15) { name_in[nlen++] = c; name_in[nlen] = 0; }
}

static void draw_folder_or_bmp_icon(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t x, int32_t y, bool is_dir) {
    uint32_t main_c = is_dir ? 0x00FACC15 : 0x0038BDF8;
    uint32_t tab_c  = is_dir ? 0x00EAB308 : 0x000284C7;
    for (int yy = y; yy < y + 4; yy++) for (int xx = x + 2; xx < x + 16; xx++) if (yy>=0&&yy<(int32_t)mh&&xx>=0&&xx<(int32_t)mw) fb[yy*st+xx] = tab_c;
    for (int yy = y + 4; yy < y + 24; yy++) for (int xx = x; xx < x + 30; xx++) if (yy>=0&&yy<(int32_t)mh&&xx>=0&&xx<(int32_t)mw) {
        uint32_t c = main_c;
        if (yy == y + 4 || xx == x) c = 0x00FFFFFF;
        else if (yy == y + 23 || xx == x + 29) c = 0x00000000;
        fb[yy * st + xx] = c;
    }
}

bool fileman_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy, int32_t ww) {
    (void)ww; fs_init_once();
    int32_t rx = cx - wx, ry = cy - wy;
    if (ry >= 30 && ry <= 52) {
        if (rx >= 10 && rx <= 66 && cur_dir > 0) { cur_dir = fs[cur_dir - 1].parent; sel_idx = 0; return true; }
        if (rx >= 72 && rx <= 148) {
            for (int i = 0; i < 40; i++) if (!fs[i].used) {
                fs[i].used=1; fs[i].is_dir=1; fs[i].parent=(uint8_t)cur_dir; scpy(fs[i].name, name_in[0] ? name_in : "folder");
                fs_save_ata(); return true;
            }
        }
        if (rx >= 154 && rx <= 222 && sel_idx >= 0 && fs[sel_idx].used) {
            scpy(fs[sel_idx].name, name_in[0] ? name_in : "renamed"); fs_save_ata(); return true;
        }
        if (rx >= 228 && rx <= 338 && sel_idx >= 0 && fs[sel_idx].used && !fs[sel_idx].is_dir) {
            wallpaper_set_id(fs[sel_idx].wp_slot); styles_set_drag_wp(fs[sel_idx].wp_slot); return true;
        }
        if (rx >= 344 && rx <= 410) { cur_dir = 4; sel_idx = 0; return true; } // Quick jump to /mnt/usb
    }
    if (ry >= 82 && ry <= 265) {
        int col = (rx - 14) / 96, row = (ry - 82) / 56;
        int target = row * 4 + col, c = 0;
        for (int i = 0; i < 40; i++) if (fs[i].used && fs[i].parent == cur_dir) {
            if (c == target) {
                if (sel_idx == i && fs[i].is_dir) { cur_dir = i + 1; sel_idx = 0; }
                else { sel_idx = i; if (!fs[i].is_dir) styles_set_drag_wp(fs[i].wp_slot); }
                return true;
            }
            c++;
        }
    }
    return false;
}

void fileman_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    fs_init_once();
    for (int y=wy+30;y<wy+52;y++) for (int x=wx+10;x<wx+66;x++) fb[y*st+x]=0x00000080;
    font_draw_text(fb,st,mw,mh,wx+18,wy+37,"[UP]",0x00FFFFFF);
    for (int y=wy+30;y<wy+52;y++) for (int x=wx+72;x<wx+148;x++) fb[y*st+x]=0x0016A34A;
    font_draw_text(fb,st,mw,mh,wx+78,wy+37,"[+FOLDER]",0x00FFFFFF);
    for (int y=wy+30;y<wy+52;y++) for (int x=wx+154;x<wx+222;x++) fb[y*st+x]=0x000284C7;
    font_draw_text(fb,st,mw,mh,wx+160,wy+37,"[RENAME]",0x00FFFFFF);
    for (int y=wy+30;y<wy+52;y++) for (int x=wx+228;x<wx+338;x++) fb[y*st+x]=0x007C3AED;
    font_draw_text(fb,st,mw,mh,wx+234,wy+37,"[USE AS WP]",0x00FFFFFF);
    for (int y=wy+30;y<wy+52;y++) for (int x=wx+344;x<wx+410;x++) fb[y*st+x]=0x00D97706;
    font_draw_text(fb,st,mw,mh,wx+350,wy+37,"[/USB]",0x00FFFFFF);

    font_draw_text(fb,st,mw,mh,wx+12,wy+60,"NAME INPUT:",0x00000080);
    for (int y=wy+56;y<wy+74;y++) for (int x=wx+104;x<wx+260;x++) fb[y*st+x]=0x00FEF08A;
    font_draw_text(fb,st,mw,mh,wx+108,wy+60,name_in,0x00000000);
    font_draw_text(fb,st,mw,mh,wx+270,wy+60,cur_dir==0?"/":fs[cur_dir-1].name,0x00065F46);

    for (int y=wy+78;y<wy+wh-8;y++) if(y>=0&&y<(int32_t)mh) for (int x=wx+10;x<wx+ww-10;x++) if(x>=0&&x<(int32_t)mw) fb[y*st+x]=0x00FFFFFF;

    int idx = 0;
    for (int i = 0; i < 40 && idx < 12; i++) if (fs[i].used && fs[i].parent == cur_dir) {
        int32_t ix = wx + 22 + (idx % 4) * 96, iy = wy + 86 + (idx / 4) * 56;
        if (sel_idx == i) for (int y=iy-3;y<iy+44;y++) for (int x=ix-8;x<ix+78;x++) fb[y*st+x]=0x00DBEAFE;
        draw_folder_or_bmp_icon(fb, st, mw, mh, ix + 16, iy, fs[i].is_dir);
        char lbl[12] = {0}; for (int k = 0; fs[i].name[k] && k < 10; k++) lbl[k] = fs[i].name[k];
        font_draw_text(fb, st, mw, mh, ix - 4, iy + 28, lbl, 0x00000000);
        idx++;
    }
}

extern "C" void bmp_wp_register_raw(const char*, const uint8_t*);
extern "C" void bmp_wp_register_raw(const char*, const uint8_t*);
extern "C" void fileman_load_treepack(const uint8_t* data, uint32_t size) {
    if (!data || size < 12 || data[0]!='H' || data[1]!='X' || data[2]!='T' || data[3]!='2') return;
    fs_init_once();
    uint32_t cnt = *(const uint32_t*)(data + 4), wpc = *(const uint32_t*)(data + 8);
    uint32_t cap = cnt < 64 ? cnt : 64;
    for (uint32_t i = 0; i < cap; i++) {
        const char* dir_p = (const char*)(data + 12 + i * 84);
        const char* fname = (const char*)(data + 12 + i * 84 + 48);
        int32_t slot = *(const int32_t*)(data + 12 + i * 84 + 80);
        int target_parent = 12;
        if (dir_p[1]=='r') target_parent = 1;
        else {
            const char* d12[12] = {"bin","boot","dev","etc","home","lib","media","mnt","opt","sys","tmp","var"};
            for (int d = 0; d < 12; d++) {
                int k = 0; while (dir_p[k]) k++;
                if (k >= 5 && dir_p[k-3]==d12[d][0] && dir_p[k-2]==d12[d][1]) { target_parent = 6 + d; break; }
            }
        }
        int found = -1;
        for (int s = 0; s < 40; s++) if (fs[s].used && fs[s].parent == target_parent) {
            int j = 0; while (fs[s].name[j] && fname[j] && fs[s].name[j]==fname[j]) j++;
            if (!fs[s].name[j] && !fname[j]) { found = s; break; }
        }
        if (found < 0) {
            for (int s = 0; s < 40; s++) if (!fs[s].used) { found = s; break; }
        }
        if (found >= 0) {
            fs[found].used = 1; fs[found].is_dir = 0; fs[found].parent = (uint8_t)target_parent;
            fs[found].wp_slot = (slot >= 0) ? (uint8_t)(2 + slot) : 0;
            scpy(fs[found].name, fname);
        }
    }
    uint32_t wp_off = 12 + cap * 84;
    for (uint32_t w = 0; w < wpc && w < 8; w++) {
        uint32_t rec = wp_off + w * (32 + 800 * 600 * 3);
        if (rec + 32 + 800 * 600 * 3 <= size)
            bmp_wp_register_raw((const char*)(data + rec), data + rec + 32);
    }
    fs_save_ata();
}
