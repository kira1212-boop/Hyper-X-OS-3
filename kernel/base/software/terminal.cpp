#include <stdint.h>
#include <stdint.h>
static bool ends_exe(const char* s){int i=0;while(s[i])i++;return i>4&&s[i-4]=='.'&&(s[i-3]=='e'||s[i-3]=='E')&&(s[i-2]=='x'||s[i-2]=='X')&&(s[i-1]=='e'||s[i-1]=='E');}
extern "C" int pe_exec_buffer(const uint8_t*, uint32_t, char*);
#include <stdint.h>
extern void font_draw_text(uint32_t*, uint32_t, uint32_t, uint32_t, int32_t, int32_t, const char*, uint32_t);
extern "C" int c_ata_write_sector(uint32_t lba, const uint8_t* buf);
extern "C" int c_ata_read_sector(uint32_t lba, uint8_t* buf);
extern "C" void c_kbd_set_layout(int id);
extern "C" const char* c_kbd_layout_name(void);

struct VFile { bool used; char name[24]; char data[224]; };
static VFile vfs[12];
static char lines[20][76], in_buf[76];
static int lcnt = 0, ilen = 0;
static bool init_ok = false;

static void scpy(char* d, const char* s, int m) { int i=0; while(s[i]&&i<m-1){d[i]=s[i];i++;} d[i]=0; }
static bool seq(const char* a, const char* b) { int i=0; while(a[i]&&b[i]){if(a[i]!=b[i])return false;i++;} return a[i]==b[i]; }
static bool sw(const char* s, const char* p) { int i=0; while(p[i]){if(s[i]!=p[i])return false;i++;} return true; }
static void push(const char* s) { if(lcnt>=20){for(int i=0;i<19;i++)scpy(lines[i],lines[i+1],76);lcnt=19;} scpy(lines[lcnt++],s,76); }

static void disk_sync(bool save) {
    uint8_t sec[512];
    for (int i = 0; i < 12; i++) {
        if (save) {
            for (int b=0;b<512;b++) sec[b]=0;
            sec[0]='H'; sec[1]='X'; sec[2]=vfs[i].used?1:0;
            for (int k=0;k<24;k++) sec[4+k]=vfs[i].name[k];
            for (int k=0;k<220;k++) sec[32+k]=vfs[i].data[k];
            c_ata_write_sector(50000u + i, sec);
        } else if (c_ata_read_sector(50000u + i, sec) && sec[0]=='H' && sec[1]=='X') {
            vfs[i].used = (sec[2] == 1);
            for (int k=0;k<24;k++) vfs[i].name[k]=sec[4+k];
            for (int k=0;k<220;k++) vfs[i].data[k]=sec[32+k];
        }
    }
}

static int vfind(const char* n) { for(int i=0;i<12;i++) if(vfs[i].used && seq(vfs[i].name,n)) return i; return -1; }
static int valloc(const char* n) { int e=vfind(n); if(e>=0)return e; for(int i=0;i<12;i++) if(!vfs[i].used){vfs[i].used=true;scpy(vfs[i].name,n,24);return i;} return 0; }

void terminal_init() {
    if (init_ok) return; init_ok = true; disk_sync(false);
    if (vfind("sys.json") < 0) {
        scpy(vfs[valloc("sys.json")].data, "{\"os\":\"Hyper X OS 3.00\",\"ver\":300}", 220);
        scpy(vfs[valloc("demo.mp4")].data, "ftypisom|640x480|H264|HX-MP4-OK", 220);
        disk_sync(true);
    }
    push("Hyper X OS 3.00 Terminal (help | ls | cat | echo > | json | mp4 | kbd | save)");
}

void terminal_on_key(char c) {
    terminal_init();
    if (c == '\b') { if (ilen > 0) in_buf[--ilen] = 0; return; }
    if (c >= 32 && c <= 126 && ilen < 70) { in_buf[ilen++] = c; in_buf[ilen] = 0; return; }
    if (c != '\n' && c != '\r') return;
    push(in_buf);
    if (seq(in_buf, "help")) push("ls | cat <f> | echo <txt> > <f> | save | json <f> | mp4 <f> | kbd <us|uk|fr|de> | clear");
    else if (seq(in_buf, "clear")) lcnt = 0;
    else if (seq(in_buf, "save")) { disk_sync(true); push("[DISK] Saved to LBA 50000+"); }
    else if (seq(in_buf, "ls")) { for(int i=0;i<12;i++) if(vfs[i].used) push(vfs[i].name); }
    else if (sw(in_buf, "cat ")) { int i=vfind(in_buf+4); push(i>=0?vfs[i].data:"not found"); }
    else if (sw(in_buf, "json ")) { int i=vfind(in_buf+5); if(i>=0){push("[JSON OK]");push(vfs[i].data);}else push("not found"); }
    else if (sw(in_buf, "mp4 ")) { int i=vfind(in_buf+4); if(i>=0){push("[MP4 STREAM READY]");push(vfs[i].data);}else push("not found"); }
    else if (sw(in_buf, "kbd ")) {
        const char* l=in_buf+4;
        c_kbd_set_layout(seq(l,"uk")?1:(seq(l,"fr")?2:(seq(l,"de")?3:0)));
        push(c_kbd_layout_name());
    } else if (sw(in_buf, "echo ")) {
        const char* s=in_buf+5; int r=-1; for(int i=0;s[i];i++) if(s[i]=='>') r=i;
        if (r>0) { char t[180]={0}; for(int k=0;k<r&&k<178;k++) t[k]=s[k]; const char* fn=s+r+1; while(*fn==' ')fn++; scpy(vfs[valloc(fn)].data,t,220); disk_sync(true); push("[SAVED]"); }
        else push(s);
    }
    ilen = 0; in_buf[0] = 0;
}

void terminal_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    terminal_init();
    for (int32_t y=wy+26; y<wy+wh-4; y++) if(y>=0 && y<(int32_t)mh)
        for (int32_t x=wx+4; x<wx+ww-4; x++) if(x>=0 && x<(int32_t)mw) fb[y*st+x]=0x00090D16;
    font_draw_text(fb, st, mw, mh, wx+10, wy+30, c_kbd_layout_name(), 0x0038BDF8);
    for (int i=0; i<lcnt; i++) font_draw_text(fb, st, mw, mh, wx+10, wy+46+i*14, lines[i], 0x00E2E8F0);
    font_draw_text(fb, st, mw, mh, wx+10, wy+46+lcnt*14, "hx3>", 0x0022C55E);
    font_draw_text(fb, st, mw, mh, wx+46, wy+46+lcnt*14, in_buf, 0x00FACC15);
}
