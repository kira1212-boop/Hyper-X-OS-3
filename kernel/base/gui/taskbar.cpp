#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern uint32_t style_color256(uint8_t idx);
extern const char* user_get_name(int32_t);
extern int hx1_0d_tb_count(void);
extern const char* hx1_0d_tb_title(int slot, bool* is_focused);
extern void hx1_0d_tb_activate(int slot);

static int32_t tb_pos=0, tb_thick=32, start_open=0, pwr_open=0, sm_cat=0, sm_style=0, dock_show=1, dnd_mode=0;
static uint8_t tb_grad=146, sm_grad=146;

int32_t taskbar_get_pos(void){return tb_pos;}
int32_t taskbar_get_thick(void){return tb_thick;}
void taskbar_set_pos(int32_t p){if(p>=0&&p<=3)tb_pos=p;}
void taskbar_set_thick(int32_t t){if(t>=24&&t<=64)tb_thick=t;}
void taskbar_next_pos(void){tb_pos=(tb_pos+1)&3;}
void taskbar_next_size(void){tb_thick=(tb_thick==26)?32:(tb_thick==32?40:26);}
void taskbar_set_grad(uint8_t g){tb_grad=g;}
uint8_t taskbar_get_grad(void){return tb_grad;}
void taskbar_next_grad(void){tb_grad=(uint8_t)((tb_grad+17)&255);}
void startmenu_set_grad(uint8_t g){sm_grad=g;}
void startmenu_next_grad(void){sm_grad=(uint8_t)((sm_grad+17)&255);}
void startmenu_toggle_style(void){sm_style=!sm_style;}
void taskbar_close_start(void){start_open=0;pwr_open=0;}
void docky_toggle(void){dock_show=!dock_show;}
int32_t docky_is_shown(void){return dock_show && !dnd_mode;}
int32_t taskbar_is_dnd(void){return dnd_mode;}

static const char* TABS[4] = {"GAMES", "DEV", "SYS", "APPS"};
static const char* ITEMS[4][6] = {
    {"ClassiCube (MC)", "HyperCraft Voxel", "Retro Arcade", "Doom 3D", "Flying Warfare", "Temple Oracle"},
    {"HyperC (.HC)", "HX-QEMU VM", "HyperIDE", "HyperCC C/C++", "HyperBrowse", "Terminal"},
    {"System Settings", "Display Manager", "Control Panel", "Task Manager", "System Info", "User Accounts"},
    {"File Manager", "Notepad", "Paint Studio", "Sound Maker", "Clock & Calendar", "Network Mgr"}
};
static const int32_t IDS[4][6] = {
    {42, 40, 41, 34, 35, 43},
    {44, 45, 30, 38, 33, 19},
    {31, 6, 17, 16, 12, 15},
    {1, 2, 21, 20, 29, 18}
};
static const char* DOCK_LBL[8] = {"MC", "HC", "QM", "TM", "VX", "RC", "ID", "ST"};
static const int32_t DOCK_IDS[8] = {42, 44, 45, 43, 40, 41, 30, 31};
static const uint32_t DOCK_COL[8] = {0x0016A34A, 0x000D9488, 0x002563EB, 0x00D97706, 0x000284C7, 0x00EA580C, 0x007C3AED, 0x00475569};

static void rbox(uint32_t* f,uint32_t s,uint32_t w,uint32_t h,int32_t x0,int32_t y0,int32_t x1,int32_t y1,uint32_t c){
    for(int32_t y=y0;y<=y1;y++)for(int32_t x=x0;x<=x1;x++)if(x>=0&&y>=0&&(uint32_t)x<w&&(uint32_t)y<h)f[y*s+x]=c;
}
static void bevel_box(uint32_t* f,uint32_t s,uint32_t w,uint32_t h,int32_t x0,int32_t y0,int32_t x1,int32_t y1,uint32_t bg,bool pressed){
    rbox(f,s,w,h,x0,y0,x1,y1,bg);
    uint32_t hi=pressed?0x00090D16:0x00FFFFFF, lo=pressed?0x00FFFFFF:0x00090D16;
    rbox(f,s,w,h,x0,y0,x1,y0,hi); rbox(f,s,w,h,x0,y0,x0,y1,hi);
    rbox(f,s,w,h,x0,y1,x1,y1,lo); rbox(f,s,w,h,x1,y0,x1,y1,lo);
}

static uint32_t theme_accent(void){
    uint32_t c = style_color256(tb_grad);
    uint32_t r = (c >> 16) & 255, g = (c >> 8) & 255, b = c & 255;
    if(g > r + 25 && g > b + 25) return 0x0016A34A; // MTX Matrix Green
    if(r > g + 35 && r > b + 35) return 0x00D97706; // AMB Amber
    if(b > r + 35 && b > g + 25) return 0x002563EB; // COB Cobalt
    return 0x000284C7;
}

void taskbar_draw(uint32_t* f,uint32_t s,uint32_t w,uint32_t h){
    int32_t ty=(tb_pos==1)?0:(int32_t)(h-tb_thick), by=ty+4, bh=tb_thick-8;
    uint32_t tcol=style_color256(tb_grad), acc=theme_accent();
    rbox(f,s,w,h,0,ty,(int32_t)w-1,ty+tb_thick-1,tcol);
    rbox(f,s,w,h,0,ty,(int32_t)w-1,ty,acc);

    bevel_box(f,s,w,h,4,by,78,by+bh-1,acc,start_open!=0);
    font_draw_text(f,s,w,h,20,by+(bh-8)/2,"start",0x00FFFFFF);

    bevel_box(f,s,w,h,82,by,126,by+bh-1,pwr_open?0x00B91C1C:0x00EA580C,pwr_open!=0);
    font_draw_text(f,s,w,h,92,by+(bh-8)/2,"PWR",0x00FFFFFF);

    int32_t dnd_x0 = (int32_t)w - 426, dnd_x1 = (int32_t)w - 372;
    bevel_box(f,s,w,h,dnd_x0,by,dnd_x1,by+bh-1,dnd_mode?0x00DC2626:0x00334155,dnd_mode!=0);
    font_draw_text(f,s,w,h,dnd_x0+6,by+(bh-8)/2,dnd_mode?"DND:ON":"DND:OF",0x00FFFFFF);
    int32_t dk_x0 = (int32_t)w - 368, dk_x1 = (int32_t)w - 318;
    bevel_box(f,s,w,h,dk_x0,by,dk_x1,by+bh-1,dock_show?acc:0x00334155,dock_show!=0);
    font_draw_text(f,s,w,h,dk_x0+8,by+(bh-8)/2,"DOCK",0x00FFFFFF);

    int cnt = hx1_0d_tb_count();
    for(int i=0;i<cnt && i<6;i++){
        bool foc = false;
        const char* ttl = hx1_0d_tb_title(i, &foc);
        int32_t wx0 = 132 + i * 94, wx1 = wx0 + 90;
        if(wx1 > (int32_t)w - 432) break;
        bevel_box(f,s,w,h,wx0,by,wx1,by+bh-1,foc?acc:0x001E293B,foc);
        char short_t[10] = {0};
        for(int k=0;k<9 && ttl && ttl[k];k++) short_t[k]=ttl[k];
        font_draw_text(f,s,w,h,wx0+8,by+(bh-8)/2,short_t,0x00FFFFFF);
    }

    if(dock_show && !dnd_mode){
        int32_t dw=348, dh=44, dx=((int32_t)w-dw)/2, dy=(tb_pos==1)?(tb_thick+6):(ty-dh-6);
        bevel_box(f,s,w,h,dx,dy,dx+dw,dy+dh,tcol,false);
        rbox(f,s,w,h,dx+1,dy+1,dx+dw-1,dy+2,acc);
        for(int i=0;i<8;i++){
            int32_t ix=dx+8+i*42, iy=dy+5;
            uint32_t ic = (acc == 0x0016A34A) ? 0x0015803D : DOCK_COL[i];
            bevel_box(f,s,w,h,ix,iy,ix+34,iy+34,ic,false);
            font_draw_text(f,s,w,h,ix+9,iy+13,DOCK_LBL[i],0x00FFFFFF);
        }
    }

    if(pwr_open){
        int32_t px=82, py=(tb_pos==1)?(tb_thick+2):(ty-64), pw=120, ph=62;
        bevel_box(f,s,w,h,px,py,px+pw,py+ph,tcol,false);
        bevel_box(f,s,w,h,px+6,py+6,px+pw-6,py+28,0x00DC2626,false);
        font_draw_text(f,s,w,h,px+18,py+13,"Shutdown",0x00FFFFFF);
        bevel_box(f,s,w,h,px+6,py+34,px+pw-6,py+56,0x00D97706,false);
        font_draw_text(f,s,w,h,px+24,py+41,"Reboot",0x00FFFFFF);
    }

    if(!start_open) return;
    int32_t mx=4, my=(tb_pos==1)?(tb_thick+2):(ty-232), mw=224, mh=230;
    uint32_t scol=style_color256(sm_grad);
    bevel_box(f,s,w,h,mx,my,mx+mw,my+mh,scol,false);
    rbox(f,s,w,h,mx+2,my+2,mx+mw-2,my+25,acc);
    rbox(f,s,w,h,mx+8,my+6,mx+24,my+21,0x00FFFFFF);
    font_draw_text(f,s,w,h,mx+32,my+10,user_get_name(0),0x00FFFFFF);

    for(int t=0;t<4;t++){
        int32_t tx0=mx+6+t*54, tx1=tx0+50;
        bevel_box(f,s,w,h,tx0,my+28,tx1,my+46,sm_cat==t?acc:0x001E293B,sm_cat==t);
        font_draw_text(f,s,w,h,tx0+6,my+33,TABS[t],0x00FFFFFF);
    }
    for(int i=0;i<6;i++){
        int32_t iy=my+52+i*24;
        bevel_box(f,s,w,h,mx+6,iy,mx+mw-6,iy+20,0x000F172A,false);
        font_draw_text(f,s,w,h,mx+14,iy+6,ITEMS[sm_cat][i],0x00F8FAFC);
    }
    bevel_box(f,s,w,h,mx+6,my+200,mx+mw-6,my+222,0x00991B1B,false);
    font_draw_text(f,s,w,h,mx+14,my+207,"Shutdown System",0x00FFFFFF);
}

int taskbar_hit_test(int32_t cx,int32_t cy,uint32_t w,uint32_t h){
    int32_t ty=(tb_pos==1)?0:(int32_t)(h-tb_thick);
    int32_t dnd_x0 = (int32_t)w - 426, dnd_x1 = (int32_t)w - 372;
    int32_t dk_x0 = (int32_t)w - 368, dk_x1 = (int32_t)w - 318;
    if(cy>=ty && cy<ty+tb_thick){
        if(cx>=4 && cx<=78){start_open=!start_open;pwr_open=0;return -1;}
        if(cx>=82 && cx<=126){pwr_open=!pwr_open;start_open=0;return -1;}
        if(cx>=(int32_t)w-426 && cx<=(int32_t)w-372){dnd_mode=!dnd_mode;return -1;}
        if(cx>=dk_x0 && cx<=dk_x1){dock_show=!dock_show;return -1;}
        int cnt = hx1_0d_tb_count();
        for(int i=0;i<cnt && i<6;i++){
            int32_t wx0 = 132 + i * 94, wx1 = wx0 + 90;
            if(cx>=wx0 && cx<=wx1){hx1_0d_tb_activate(i);return -1;}
        }
    }
    if(pwr_open){
        int32_t px=82, py=(tb_pos==1)?(tb_thick+2):(ty-64), pw=120, ph=62;
        if(cx>=px && cx<=px+pw && cy>=py && cy<=py+ph){
            if(cy<=py+30){__asm__ volatile("cli; hlt");}
            else {__asm__ volatile("movb $0xFE, %al; outb %al, $0x64");}
            return -1;
        }
        pwr_open=0;
    }
    if(dock_show && !dnd_mode){
        int32_t dw=348, dh=44, dx=((int32_t)w-dw)/2, dy=(tb_pos==1)?(tb_thick+6):(ty-dh-6);
        if(cx>=dx && cx<=dx+dw && cy>=dy && cy<=dy+dh){
            int i=(cx-(dx+8))/42;
            if(i>=0 && i<8) return DOCK_IDS[i];
        }
    }
    if(!start_open) return 0;
    int32_t mx=4, my=(tb_pos==1)?(tb_thick+2):(ty-232), mw=224, mh=230;
    if(cx>=mx && cx<=mx+mw && cy>=my && cy<=my+mh){
        if(cy>=my+28 && cy<=my+46){
            int t=(cx-(mx+6))/54;
            if(t>=0 && t<4) sm_cat=t;
            return -1;
        }
        if(cy>=my+52 && cy<my+196){
            int i=(cy-(my+52))/24;
            if(i>=0 && i<6){start_open=0;return IDS[sm_cat][i];}
        }
        if(cy>=my+200 && cy<=my+222){__asm__ volatile("cli; hlt");return -1;}
        return -1;
    }
    start_open=0; return 0;
}
