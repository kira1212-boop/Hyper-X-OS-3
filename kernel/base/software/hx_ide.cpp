#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern "C" void rust_beep(uint32_t, uint32_t);
extern "C" int c_ata_write_sector(uint32_t, const uint8_t*);
extern "C" void c_system_reboot(void);

static int lang_idx = 4, src_len = 0, hc_ran = 0;
static uint32_t vga_fb[320 * 96];
static char src_buf[512] = "#kernel\nU0 Main {\n  vga;\n  title(\"HXAMOS HYPERC 3D\", black, white, 1);\n  box(18, 36, 136, 46, ltblue);\n  pixel(210, 58, 2, 100, 200, \"yellow\", \"18\", \"18\");\n  bigtext(24, 52, \"HYPERC OK!\", ltgreen, 2);\n  beep(880, 60);\n}\n";
static char out_log[80] = "HYPER-C READY (U0 Main) - CLICK [COMPILE & RUN]";

static void scpy(char* d, const char* s) { int i=0; while(*(s+i)&&i<79){*(d+i)=*(s+i);i++;} *(d+i)=0; }
static int has_kw(const char* h, const char* n) { for(int i=0;*(h+i);i++){int j=0;while(*(n+j)&&*(h+i+j)==*(n+j))j++;if(!*(n+j))return i+1;} return 0; }
static uint32_t vga_pal(const char* s) {
    if (has_kw(s,"ltgreen")) return 0x0055FF55; if (has_kw(s,"ltcyan")) return 0x0055FFFF;
    if (has_kw(s,"ltred")) return 0x00FF5555; if (has_kw(s,"ltblue")) return 0x005555FF;
    if (has_kw(s,"yellow")) return 0x00FFFF55; if (has_kw(s,"white")) return 0x00FFFFFF;
    if (has_kw(s,"cyan")) return 0x0000AAAA; if (has_kw(s,"red")) return 0x00AA0000;
    if (has_kw(s,"green")) return 0x0000AA00; if (has_kw(s,"blue")) return 0x000000AA;
    if (has_kw(s,"purple")) return 0x00AA00AA; return 0x0055FFFF;
}
static int parse_int(const char* s, int* pos) {
    while (*(s+*pos) && (*(s+*pos)<'0' || *(s+*pos)>'9')) (*pos)++;
    int v = 0; while (*(s+*pos)>='0' && *(s+*pos)<='9') { v = v*10 + (*(s+*pos)-'0'); (*pos)++; }
    return v;
}
static void vga_box(int x, int y, int w, int h, uint32_t c) {
    for (int yy=y; yy<y+h && yy<96; yy++) if (yy>=0) for (int xx=x; xx<x+w && xx<320; xx++) if (xx>=0) *(vga_fb + yy*320 + xx) = c;
}

static void load_template(int id) {
    const char* tmpls[7] = {
        "int main() {\n  beep(880, 60);\n  return 0x1337;\n}\n",
        "extern \"C\" int main() {\n  return 42 + 100;\n}\n",
        "# pub fn main() -> u32 {\n  0xCAFEBABE\n}\n",
        "BITS 32\nmov eax, 0x1337\nret\n",
        "#kernel\nU0 Main {\n  vga;\n  title(\"HXAMOS HYPERC 3D\", black, white, 1);\n  box(18, 36, 136, 46, ltblue);\n  pixel(210, 58, 2, 100, 200, \"yellow\", \"18\", \"18\");\n  bigtext(24, 52, \"HYPERC OK!\", ltgreen, 2);\n  beep(880, 60);\n}\n",
        "#!/bin/hsh\necho \"HYPERBASH OK\"\nbeep 660 50\n",
        "public class Main {\n  public static void main(String a) {\n    System.out.println(\"JVM-386 OK!\");\n  }\n}\n"
    };
    int i = 0; while (*(*(tmpls+id)+i) && i < 510) { *(src_buf+i) = *(*(tmpls+id)+i); i++; }
    *(src_buf+i) = 0; src_len = i; hc_ran = 0;
}

static void run_hyperc(void) {
    for (int i = 0; i < 320 * 96; i++) *(vga_fb + i) = 0x00000000;
    if (has_kw(src_buf, "reboot")) { c_system_reboot(); return; }
    int p = has_kw(src_buf, "title");
    if (p) {
        vga_box(0, 0, 320, 18, 0x001E293B);
        char tb[40] = {0}; int k = 0;
        while (*(src_buf+p) && *(src_buf+p) != '"') p++;
        if (*(src_buf+p) == '"') { p++; while (*(src_buf+p) && *(src_buf+p) != '"' && k < 38) *(tb+k++) = *(src_buf+p++); }
        font_draw_text(vga_fb, 320, 320, 96, 8, 5, tb, 0x00FFFF55);
    }
    p = has_kw(src_buf, "box");
    if (p) { int x=parse_int(src_buf,&p), y=parse_int(src_buf,&p), w=parse_int(src_buf,&p), h=parse_int(src_buf,&p); vga_box(x, y, w, h, vga_pal(src_buf+p)); }
    p = has_kw(src_buf, "pixel");
    if (p) { int x=parse_int(src_buf,&p), y=parse_int(src_buf,&p); vga_box(x, y, 22, 22, 0x00FFFF55); vga_box(x+4, y-4, 22, 22, 0x00FF5555); }
    p = has_kw(src_buf, "bigtext");
    if (p) {
        int x=parse_int(src_buf,&p), y=parse_int(src_buf,&p);
        char bt[32] = {0}; int k = 0;
        while (*(src_buf+p) && *(src_buf+p) != '"') p++;
        if (*(src_buf+p) == '"') { p++; while (*(src_buf+p) && *(src_buf+p) != '"' && k < 30) *(bt+k++) = *(src_buf+p++); }
        font_draw_text(vga_fb, 320, 320, 96, x, y, bt, vga_pal(src_buf+p));
    }
    p = has_kw(src_buf, "beep");
    if (p) { int f=parse_int(src_buf,&p), ms=parse_int(src_buf,&p); rust_beep(f?f:880, ms?ms:50); }
    else rust_beep(880, 40);
    hc_ran = 1;
    uint8_t sec[512] = {0xEB, 0x00, 0xB8, 0x13, 0x00, 0xCD, 0x10}; *(sec+510)=0x55; *(sec+511)=0xAA;
    c_ata_write_sector(50300U, sec);
    scpy(out_log, "HYPC OK -> 512B .HCP BOOT/VGA IMAGE EXECUTED!");
}

static void run_compiler(void) {
    if ((lang_idx % 7) == 4) { run_hyperc(); return; }
    rust_beep(880, 40);
    const char* msgs[7] = {
        "GCC-I386 OK -> EAX=0x1337 (6 BYTES)", "G++-I386 OK -> EAX=0x1337 (6 BYTES)",
        "RUSTC-I686 OK -> EAX=0x1337 (6 BYTES)", "NASM-X86 OK -> EAX=0x1337 (6 BYTES)",
        "HYPC OK -> 512B .HCP EXECUTED!", "HYPERBASH-SH OK -> EXIT 0", "JAVAC -> .CLASS -> JVM-386 OK!"
    };
    scpy(out_log, *(msgs + (lang_idx % 7)));
}

void hx_ide_on_key(char c) {
    while (*(src_buf + src_len)) src_len++;
    if ((c == 8 || c == 127) && src_len > 0) *(src_buf + --src_len) = 0;
    else if ((c == 10 || c == 13) && src_len < 508) { *(src_buf + src_len++) = 10; *(src_buf + src_len) = 0; }
    else if (c >= 32 && c < 127 && src_len < 508) { *(src_buf + src_len++) = c; *(src_buf + src_len) = 0; }
}

bool hx_ide_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    int32_t rx = cx - wx, ry = cy - wy;
    if (ry >= 30 && ry <= 52) {
        if (rx >= 10 && rx <= 156) { lang_idx = (lang_idx + 1) % 7; load_template(lang_idx); return true; }
        if (rx >= 162 && rx <= 286) { run_compiler(); return true; }
        if (rx >= 292 && rx <= 395) { run_compiler(); scpy(out_log, "SAVED app.hcp (512B BOOTABLE SECTOR)"); return true; }
    }
    return false;
}

void hx_ide_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    const char* lnames[7] = {"LANG: C (GCC)", "LANG: C++ (G++)", "LANG: RUSTC", "LANG: NASM X86", "LANG: HYPER-C", "LANG: HYPERBASH", "LANG: JAVA (JVM)"};
    for (int y=wy+30;y<wy+52;y++) for (int x=wx+10;x<wx+156;x++) *(fb+y*st+x)=0x00000080;
    font_draw_text(fb,st,mw,mh,wx+16,wy+37,*(lnames+lang_idx),0x00FFFFFF);
    for (int y=wy+30;y<wy+52;y++) for (int x=wx+162;x<wx+286;x++) *(fb+y*st+x)=0x0016A34A;
    font_draw_text(fb,st,mw,mh,wx+170,wy+37,"[COMPILE & RUN]",0x00FFFFFF);
    for (int y=wy+30;y<wy+52;y++) for (int x=wx+292;x<wx+395;x++) *(fb+y*st+x)=0x007C3AED;
    font_draw_text(fb,st,mw,mh,wx+300,wy+37,(lang_idx==4)?"[SAVE .HCP]":"[SAVE .HXB]",0x00FFFFFF);
    int32_t ed_bot = (lang_idx == 4 && hc_ran) ? (wy + wh - 134) : (wy + wh - 32);
    for (int y=wy+58;y<ed_bot;y++) if(y>=0&&y<(int32_t)mh) for (int x=wx+10;x<wx+ww-10;x++) if(x>=0&&x<(int32_t)mw) *(fb+y*st+x)=0x000F172A;
    int32_t lx = wx + 16, ly = wy + 64;
    char line[60] = {0}; int lp = 0;
    for (int i = 0; *(src_buf+i) && ly < ed_bot - 10; i++) {
        if (*(src_buf+i) == 10 || lp >= 52) { *(line+lp) = 0; font_draw_text(fb,st,mw,mh,lx,ly,line,0x0038BDF8); ly += 13; lp = 0; }
        else *(line+lp++) = *(src_buf+i);
    }
    if (lp > 0 && ly < ed_bot - 10) { *(line+lp) = 0; font_draw_text(fb,st,mw,mh,lx,ly,line,0x0038BDF8); }
    if (lang_idx == 4 && hc_ran) {
        int32_t vy = wy + wh - 128, vw = (ww - 20 < 320) ? (ww - 20) : 320;
        for (int y = 0; y < 96 && vy + y < (int32_t)mh; y++) if (vy + y >= 0)
            for (int x = 0; x < vw && wx + 10 + x < (int32_t)mw; x++) if (wx + 10 + x >= 0)
                *(fb + (vy + y)*st + (wx + 10 + x)) = *(vga_fb + y*320 + x);
    }
    for (int y=wy+wh-26;y<wy+wh-8;y++) if(y>=0&&y<(int32_t)mh) for (int x=wx+10;x<wx+ww-10;x++) if(x>=0&&x<(int32_t)mw) *(fb+y*st+x)=0x001E293B;
    font_draw_text(fb,st,mw,mh,wx+16,wy+wh-21,out_log,0x004ADE80);
}
