#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
static inline void hc_outb(uint16_t p,uint8_t v){__asm__ volatile("outb %0,%1"::"a"(v),"Nd"(p));}
static inline uint8_t hc_inb(uint16_t p){uint8_t r;__asm__ volatile("inb %1,%0":"=a"(r):"Nd"(p));return r;}
static void hc_beep(uint32_t f){uint32_t d=1193180/(f?f:528);hc_outb(0x43,0xB6);hc_outb(0x42,(uint8_t)d);hc_outb(0x42,(uint8_t)(d>>8));hc_outb(0x61,hc_inb(0x61)|3);for(volatile int i=0;i<140000;i=i+1){}hc_outb(0x61,hc_inb(0x61)&0xFC);}

uint8_t hyperc_img[512];
int32_t hyperc_img_ready = 0, hyperc_mode = 0;

static char hc_code[512] =
    "#bootloader\n"
    "vga;\n"
    "gradient(\"blue\",\"ltblue\",\"cyan\",\"ltcyan\",\"white\",\"320\",\"320\",\"200\");\n"
    "taskbar(\"gray\",\"320\",\"320\",\"16\",\"0\",\"184\",\"bottom\");\n"
    "title(\"{ltred}HXAMOS {yellow}HyperC {ltcyan}OS\", black, white, 1);\n"
    "beep(528, 80);\n"
    "halt;";
static int hc_len = 221;
static char hc_status[80] = "HyperC Compiler v3.0 Ready: Edit .hc & click [COMPILE .HCP]";

static void hc_compile(void){
    for(int i=0;i<512;i++) hyperc_img[i]=0;
    int k=0;
    hyperc_img[k++]=0xB8; hyperc_img[k++]=0x13; hyperc_img[k++]=0x00; // mov ax, 0x13
    hyperc_img[k++]=0xCD; hyperc_img[k++]=0x10;                         // int 0x10
    hyperc_img[k++]=0xFA; hyperc_img[k++]=0xF4;                         // cli; hlt
    hyperc_img[510]=0x55; hyperc_img[511]=0xAA;
    hyperc_mode = 0;
    for(int i=0;i+4<hc_len;i++) if(hc_code[i]=='p'&&hc_code[i+1]=='i'&&hc_code[i+2]=='x'&&hc_code[i+3]=='e'&&hc_code[i+4]=='l') hyperc_mode=1;
    hyperc_img_ready = 1;
    hc_beep(659);
    const char* ok = "Built os.img (512B, 0x55AA)! Open [DEV -> HX-QEMU VM] to boot!";
    int p=0; while(ok[p]&&p<78){hc_status[p]=ok[p];p++;} hc_status[p]=0;
}

void hypercs_on_key(char c){
    if((c=='\b'||c==127)&&hc_len>0){hc_code[--hc_len]=0;return;}
    if(c>=32&&c<127&&hc_len<480){hc_code[hc_len++]=c;hc_code[hc_len]=0;}
    else if((c=='\n'||c=='\r')&&hc_len<480){hc_code[hc_len++]='\n';hc_code[hc_len]=0;}
}

void hypercs_on_click(int32_t cx,int32_t cy,int32_t wx,int32_t wy){
    int32_t rx=cx-wx, ry=cy-wy;
    if(ry>=24 && ry<=44){
        if(rx>=10 && rx<=118) hc_compile();
        else if(rx>=124 && rx<=218){
            const char* s="#bootloader\nvga;\npixel(160, 100, 14);\nbeep(740, 80);\nhalt;";
            int i=0; while(s[i]){hc_code[i]=s[i];i++;} hc_code[i]=0; hc_len=i; hc_compile();
        } else if(rx>=224 && rx<=290){
            hc_code[0]=0; hc_len=0;
        }
    }
}

void hypercs_draw(uint32_t* fb,uint32_t st,uint32_t mw,uint32_t mh,int32_t wx,int32_t wy,int32_t ww,int32_t wh){
    for(int32_t y=wy+20;y<wy+wh-2;y++)for(int32_t x=wx+2;x<wx+ww-2;x++)
        if(x>=0&&y>=0&&(uint32_t)x<mw&&(uint32_t)y<mh) fb[y*st+x]=0x000F172A;
    for(int32_t y=wy+24;y<=wy+43;y++)for(int32_t x=wx+10;x<=wx+290;x++){
        uint32_t col=0;
        if(x<=wx+118) col=0x0016A34A;
        else if(x>=wx+124&&x<=wx+218) col=0x002563EB;
        else if(x>=wx+224&&x<=wx+290) col=0x00DC2626;
        if(col&&x>=0&&y>=0&&(uint32_t)x<mw&&(uint32_t)y<mh) fb[y*st+x]=col;
    }
    font_draw_text(fb,st,mw,mh,wx+18,wy+29,"COMPILE .HCP",0x00FFFFFF);
    font_draw_text(fb,st,mw,mh,wx+134,wy+29,"3D SAMPLE",0x00FFFFFF);
    font_draw_text(fb,st,mw,mh,wx+236,wy+29,"CLEAR",0x00FFFFFF);
    int row=0, col=0; char line[64];
    for(int i=0;i<=hc_len && row<11;i++){
        if(i==hc_len || hc_code[i]=='\n'){
            line[col]=0; font_draw_text(fb,st,mw,mh,wx+12,wy+52+row*14,line,0x00FDE047);
            row++; col=0;
        } else if(col<62) line[col++]=hc_code[i];
    }
    font_draw_text(fb,st,mw,mh,wx+12,wy+wh-20,hc_status,0x004ADE80);
}
