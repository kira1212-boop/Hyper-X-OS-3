#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern bool hxpa_load_bytes(const uint8_t*, uint32_t);
extern void hx1_0d_open(int32_t, uint32_t, uint32_t);
static inline void outb(uint16_t p, uint8_t v){__asm__ volatile("outb %0,%1"::"a"(v),"Nd"(p));}
static inline uint8_t inb(uint16_t p){uint8_t r;__asm__ volatile("inb %1,%0":"=a"(r):"Nd"(p));return r;}
static inline uint16_t inw(uint16_t p){uint16_t r;__asm__ volatile("inw %1,%0":"=a"(r):"Nd"(p));return r;}
static uint8_t u_sec[512], u_buf[4096]; static uint32_t u_len = 0; static int u_ok = 0;
static bool rd_usb(uint32_t lba, uint8_t* d) {
    outb(0x176, 0xF0); outb(0x172, 1); outb(0x173, lba); outb(0x174, lba>>8); outb(0x175, lba>>16); outb(0x177, 0x20);
    for (int t=0; t<150000; t++) { uint8_t s=inb(0x177); if (s&1) return false; if (!(s&0x80)&&(s&8)) { for(int i=0;i<256;i++){uint16_t w=inw(0x170);d[i*2]=w;d[i*2+1]=w>>8;} return true; } }
    return false;
}
void usbmnt_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    int32_t rx=cx-wx, ry=cy-wy;
    if (ry>=26 && ry<=46 && rx>=10 && rx<=135) {
        u_ok = 0; u_len = 0;
        if (rd_usb(0, u_sec) && u_sec[0]=='H' && u_sec[1]=='X' && u_sec[2]=='U') {
            u_ok = 1; u_len = *(uint32_t*)(u_sec+8); if (u_len>4000) u_len=4000;
            for (int i=0; i<500; i++) u_buf[i] = u_sec[12+i];
            for (uint32_t s=1; s<=(u_len+12)/512; s++) { rd_usb(s, u_sec); for(int i=0;i<512&&s*512-12+i<u_len;i++) u_buf[s*512-12+i]=u_sec[i]; }
        }
    } else if (ry>=26 && ry<=46 && rx>=145 && rx<=295 && u_len>=48) {
        hxpa_load_bytes(u_buf, u_len); hx1_0d_open(37, 1024, 768);
    }
}
void usbmnt_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    for (int32_t y=wy+20; y<wy+wh-2; y++) for (int32_t x=wx+2; x<wx+ww-2; x++) if(x>=0&&y>=0&&(uint32_t)x<mw&&(uint32_t)y<mh) fb[y*st+x]=0x000F172A;
    for (int32_t y=wy+26; y<=wy+45; y++) for (int32_t x=wx+10; x<=wx+295; x++) if(x>=0&&y>=0&&(uint32_t)x<mw&&(uint32_t)y<mh) fb[y*st+x]=(x<wx+138)?0x002563EB:(u_len>=48?0x0016A34A:0x00475569);
    font_draw_text(fb,st,mw,mh,wx+18,wy+31,"MOUNT USB IMG",0x00FFFFFF);
    font_draw_text(fb,st,mw,mh,wx+154,wy+31,"RUN .HXPA FILE",0x00FFFFFF);
    font_draw_text(fb,st,mw,mh,wx+14,wy+62,u_ok?"USB MOUNTED: demo.hxpa READY":"CLICK MOUNT USB IMG (0x170)",0x004ADE80);
}
