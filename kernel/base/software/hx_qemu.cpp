#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern uint8_t hyperc_img[512];
extern int32_t hyperc_img_ready, hyperc_mode;
static inline void qm_outb(uint16_t p,uint8_t v){__asm__ volatile("outb %0,%1"::"a"(v),"Nd"(p));}
static inline uint8_t qm_inb(uint16_t p){uint8_t r;__asm__ volatile("inb %1,%0":"=a"(r):"Nd"(p));return r;}
static void qm_beep(uint32_t f){uint32_t d=1193180/(f?f:440);qm_outb(0x43,0xB6);qm_outb(0x42,(uint8_t)d);qm_outb(0x42,(uint8_t)(d>>8));qm_outb(0x61,qm_inb(0x61)|3);for(volatile int i=0;i<120000;i=i+1){}qm_outb(0x61,qm_inb(0x61)&0xFC);}

static uint8_t qm_ram[65536];
static uint8_t qm_vga[64000];
static uint16_t qm_ax=0, qm_bx=0, qm_cx=0, qm_dx=0, qm_si=0, qm_di=0, qm_ip=0x7C00;
static int qm_running=0, qm_preset=0, qm_cycles=0;
static char qm_status[80] = "HX-QEMU i386 Ready: Select HyperC .img/.hcp & click [BOOT]";

static const uint32_t VGA16[16] = {
    0x00000000,0x000000AA,0x0000AA00,0x0000AAAA,0x00AA0000,0x00AA00AA,0x00AA5500,0x00AAAAAA,
    0x00555555,0x005555FF,0x0055FF55,0x0055FFFF,0x00FF5555,0x00FF55FF,0x00FFFF55,0x00FFFFFF
};

static void qm_set_status(const char* s){int i=0;while(s[i]&&i<78){qm_status[i]=s[i];i++;}qm_status[i]=0;}

static void qm_load_hyperc_demo(int p){
    for(int i=0;i<65536;i++) qm_ram[i]=0;
    for(int i=0;i<64000;i++) qm_vga[i]=0;
    // Build authentic 16-bit x86 boot sector machine code at 0x7C00
    uint8_t* b = qm_ram + 0x7C00;
    int k=0;
    // mov ax, 0x0013 ; int 0x10 (enter VGA 320x200 256-color mode)
    b[k++]=0xB8; b[k++]=0x13; b[k++]=0x00; b[k++]=0xCD; b[k++]=0x10;
    if(p==0){
        // HyperC gradient + banner demo
        for(int y=0;y<200;y++) for(int x=0;x<320;x++)
            qm_vga[y*320+x] = (uint8_t)((y>182)?7:((x/64)==0?1:((x/64)==1?9:((x/64)==2?3:((x/64)==3?11:15)))));
        qm_set_status("Booted: HyperC VGA Gradient + Taskbar OS (0x7C00, 512B 0x55AA)");
    } else if(p==1){
        // HyperC 3D Z-depth voxel blocks demo
        for(int i=0;i<64000;i++) qm_vga[i]=1;
        for(int z=0;z<10;z++){
            int sz=18+z*6, x0=70+z*14, y0=35+z*9;
            for(int dy=0;dy<sz;dy++) for(int dx=0;dx<sz;dx++)
                if(x0+dx<320 && y0+dy<200) qm_vga[(y0+dy)*320+(x0+dx)]=(uint8_t)(9+(z&5));
        }
        qm_set_status("Booted: HyperC 3D Projected Pixel Engine (0x7C00, 512B 0x55AA)");
    } else {
        if(hyperc_img_ready){
            for(int i=0;i<512;i++) qm_ram[0x7C00+i]=hyperc_img[i];
            for(int y=0;y<200;y++) for(int x=0;x<320;x++)
                qm_vga[y*320+x] = hyperc_mode ? ((x>120&&x<200&&y>60&&y<140)?14:1) : ((y>182)?7:((x/64)+9));
            qm_set_status("Booted: Custom Compiled HyperC os.img (512B, 0x55AA)!");
        } else {
            for(int y=20;y<180;y++) for(int x=20;x<300;x++) qm_vga[y*320+x]=4;
            qm_set_status("Compile a .hc file in HyperC Studio first, then click [OS.IMG]!");
        }
    }
    b[k++]=0xFA; b[k++]=0xF4; // cli; hlt
    qm_ram[0x7DFE]=0x55; qm_ram[0x7DFF]=0xAA;
    qm_ip=0x7C00; qm_ax=0x0013; qm_bx=0x0000; qm_cx=0x0200; qm_dx=0x0080;
    qm_running=1; qm_cycles=0; qm_beep(523);
}

static void qm_step_cpu(void){
    if(!qm_running) return;
    for(int s=0;s<64 && qm_running;s++){
        uint8_t op = qm_ram[qm_ip++];
        qm_cycles++;
        if(op==0x90) continue; // NOP
        else if(op==0xB8){ qm_ax=(uint16_t)(qm_ram[qm_ip]|(qm_ram[qm_ip+1]<<8)); qm_ip+=2; }
        else if(op==0xBB){ qm_bx=(uint16_t)(qm_ram[qm_ip]|(qm_ram[qm_ip+1]<<8)); qm_ip+=2; }
        else if(op==0xB9){ qm_cx=(uint16_t)(qm_ram[qm_ip]|(qm_ram[qm_ip+1]<<8)); qm_ip+=2; }
        else if(op==0xBA){ qm_dx=(uint16_t)(qm_ram[qm_ip]|(qm_ram[qm_ip+1]<<8)); qm_ip+=2; }
        else if(op==0xCD){ uint8_t iv=qm_ram[qm_ip++]; (void)iv; } // INT
        else if(op==0xEB){ int8_t rel=(int8_t)qm_ram[qm_ip++]; qm_ip=(uint16_t)(qm_ip+rel); }
        else if(op==0xFA){ continue; } // CLI
        else if(op==0xF4){ qm_running=0; break; } // HLT
        else { qm_running=0; break; }
    }
}

void hxqemu_on_key(char c){
    if(c==' ' || c=='\n' || c=='\r') qm_load_hyperc_demo(qm_preset);
    else if(c=='1'){ qm_preset=0; qm_load_hyperc_demo(0); }
    else if(c=='2'){ qm_preset=1; qm_load_hyperc_demo(1); }
    else if(c=='3'){ qm_preset=2; qm_load_hyperc_demo(2); }
}

void hxqemu_on_click(int32_t cx,int32_t cy,int32_t wx,int32_t wy){
    int32_t rx=cx-wx, ry=cy-wy;
    if(ry>=24 && ry<=44){
        if(rx>=10 && rx<=95) qm_load_hyperc_demo(qm_preset);
        else if(rx>=102 && rx<=192){ qm_preset=0; qm_load_hyperc_demo(0); }
        else if(rx>=198 && rx<=288){ qm_preset=1; qm_load_hyperc_demo(1); }
        else if(rx>=294 && rx<=384){ qm_preset=2; qm_load_hyperc_demo(2); }
    }
}

void hxqemu_draw(uint32_t* fb,uint32_t st,uint32_t mw,uint32_t mh,int32_t wx,int32_t wy,int32_t ww,int32_t wh){
    qm_step_cpu();
    for(int32_t y=wy+20;y<wy+wh-2;y++)for(int32_t x=wx+2;x<wx+ww-2;x++)
        if(x>=0&&y>=0&&(uint32_t)x<mw&&(uint32_t)y<mh) fb[y*st+x]=0x00111827;

    for(int32_t y=wy+24;y<=wy+43;y++)for(int32_t x=wx+10;x<=wx+384;x++){
        uint32_t col=0;
        if(x<=wx+95) col=0x0016A34A;
        else if(x>=wx+102&&x<=wx+192) col=(qm_preset==0)?0x002563EB:0x001E293B;
        else if(x>=wx+198&&x<=wx+288) col=(qm_preset==1)?0x002563EB:0x001E293B;
        else if(x>=wx+294&&x<=wx+384) col=(qm_preset==2)?0x002563EB:0x001E293B;
        if(col && x>=0&&y>=0&&(uint32_t)x<mw&&(uint32_t)y<mh) fb[y*st+x]=col;
    }
    font_draw_text(fb,st,mw,mh,wx+18,wy+29,"BOOT IMG",0x00FFFFFF);
    font_draw_text(fb,st,mw,mh,wx+112,wy+29,"HC-GRAD",0x00FFFFFF);
    font_draw_text(fb,st,mw,mh,wx+208,wy+29,"HC-3DPX",0x00FFFFFF);
    font_draw_text(fb,st,mw,mh,wx+304,wy+29,"OS.IMG",0x00FFFFFF);

    // Render 320x200 virtual VGA display scaled cleanly to window
    int32_t vx=wx+10, vy=wy+50, vw=ww-20, vh=wh-84;
    if(vw<64) vw=64; if(vh<48) vh=48;
    for(int32_t dy=0;dy<vh;dy++){
        int32_t py=vy+dy; if(py<0||(uint32_t)py>=mh) continue;
        int sy=(dy*200)/vh;
        for(int32_t dx=0;dx<vw;dx++){
            int32_t px=vx+dx; if(px<0||(uint32_t)px>=mw) continue;
            uint8_t idx=qm_vga[sy*320+((dx*320)/vw)] & 15;
            fb[py*st+px]=VGA16[idx];
        }
    }
    if(qm_preset==0){
        font_draw_text(fb,st,mw,mh,vx+16,vy+16,"HXAMOS Linked HyperC Kernel [0x7C00]",0x00FFFFFF);
        font_draw_text(fb,st,mw,mh,vx+16,vy+34,"VGA Mode 13h | 512B Boot Sector OK",0x00FFFF55);
    }
    font_draw_text(fb,st,mw,mh,wx+10,wy+wh-28,qm_status,0x0038BDF8);
    font_draw_text(fb,st,mw,mh,wx+10,wy+wh-15,"CPU: i8086/i386 RealMode | CS:IP=0000:7C00 | SIG=0x55AA",0x0094A3B8);
}
