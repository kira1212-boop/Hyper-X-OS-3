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
void taskbar_next_size(void){tb_thick=(tb_thick==26)?32:(tb_thick==32?40:(tb_thick==40?48:26));}
void taskbar_set_grad(uint8_t g){tb_grad=g;}
uint8_t taskbar_get_grad(void){return tb_grad;}
void taskbar_next_grad(void){tb_grad=(uint8_t)((tb_grad+29)&255);}
void startmenu_set_grad(uint8_t g){sm_grad=g;}
void startmenu_next_grad(void){sm_grad=(uint8_t)((sm_grad+29)&255);}
void startmenu_toggle_style(void){sm_style=!sm_style;}
void taskbar_close_start(void){start_open=0;pwr_open=0;}
int taskbar_is_dnd(void){return dnd_mode;}

static const char* TABS[4] = {"GAMES", "DEV", "SYS", "APPS"};
static const char* ITEMS[4][6] = {
    {"ClassiCube (MC)", "HyperCraft Voxel", "Retro Arcade", "Doom 3D", "Flying Warfare", "Temple Oracle"},
    {"HyperC (.HC)", "HX-QEMU VM", "HyperIDE", "HyperCC C/C++", "NetSurf Web", "Terminal"},
    {"System Settings", "Display Manager", "Control Panel", "Task Manager", "System Info", "User Accounts"},
    {"File Manager", "Notepad", "Paint Studio", "Sound Maker", "Clock & Calendar", "Network Mgr"}
};
static const int32_t IDS[4][6] = {{42,40,41,34,35,43},{44,45,30,38,33,19},{31,6,17,16,12,15},{1,2,21,20,29,18}};
static const char* DOCK_LBL[8] = {"MC","HC","QM","TM","VX","RC","ID","ST"};
static const int32_t DOCK_IDS[8] = {42,44,45,43,40,41,30,31};
static const uint32_t DOCK_COL[8] = {0x0016A34A,0x000D9488,0x002563EB,0x00D97706,0x000284C7,0x00EA580C,0x007C3AED,0x00475569};

static void rbox(uint32_t* f,uint32_t s,uint32_t w,uint32_t h,int32_t x0,int32_t y0,int32_t x1,int32_t y1,uint32_t c){
    for(int32_t y=y0;y<=y1;y++)for(int32_t x=x0;x<=x1;x++)if(x>=0&&y>=0&&(uint32_t)x<w&&(uint32_t)y<h)f[y*s+x]=c;
}
static void bvl(uint32_t* f,uint32_t s,uint32_t w,uint32_t h,int32_t x0,int32_t y0,int32_t x1,int32_t y1,uint32_t bg,bool p){
    rbox(f,s,w,h,x0,y0,x1,y1,bg);
    uint32_t hi=p?0x00090D16:0x00FFFFFF, lo=p?0x00FFFFFF:0x00090D16;
    rbox(f,s,w,h,x0,y0,x1,y0,hi); rbox(f,s,w,h,x0,y0,x0,y1,hi);
    rbox(f,s,w,h,x0,y1,x1,y1,lo); rbox(f,s,w,h,x1,y0,x1,y1,lo);
}

void taskbar_draw(uint32_t* f,uint32_t s,uint32_t w,uint32_t h){
    uint32_t tc=style_color256(tb_grad);
    int32_t sw=tb_thick+24; bool vert=(tb_pos==2||tb_pos==3);
    if(!vert){
        int32_t ty=(tb_pos==1)?0:(int32_t)(h-tb_thick), by=ty+4, bh=tb_thick-8;
        rbox(f,s,w,h,0,ty,(int32_t)w-1,ty+tb_thick-1,tc);
        bvl(f,s,w,h,4,by,76,by+bh-1,0x0014B8A6,start_open!=0); font_draw_text(f,s,w,h,18,by+(bh-8)/2,"start",0x00FFFFFF);
        bvl(f,s,w,h,80,by,122,by+bh-1,0x00EA580C,pwr_open!=0); font_draw_text(f,s,w,h,89,by+(bh-8)/2,"PWR",0x00FFFFFF);
        bvl(f,s,w,h,(int32_t)w-426,by,(int32_t)w-372,by+bh-1,dnd_mode?0x00DC2626:0x00334155,dnd_mode!=0);
        font_draw_text(f,s,w,h,(int32_t)w-420,by+(bh-8)/2,dnd_mode?"DND:ON":"DND:OF",0x00FFFFFF);
        bvl(f,s,w,h,(int32_t)w-368,by,(int32_t)w-318,by+bh-1,dock_show?0x000284C7:0x00475569,dock_show!=0);
        font_draw_text(f,s,w,h,(int32_t)w-360,by+(bh-8)/2,"DOCK",0x00FFFFFF);
        int cnt=hx1_0d_tb_count();
        for(int i=0;i<cnt&&i<5;i++){
            bool foc=false; const char* ttl=hx1_0d_tb_title(i,&foc);
            int32_t wx0=128+i*92, wx1=wx0+88; if(wx1>(int32_t)w-432) break;
            bvl(f,s,w,h,wx0,by,wx1,by+bh-1,foc?0x002563EB:0x001E293B,foc);
            char st[9]={0}; for(int k=0;k<8&&ttl&&ttl[k];k++) st[k]=ttl[k];
            font_draw_text(f,s,w,h,wx0+8,by+(bh-8)/2,st,0x00FFFFFF);
        }
    } else {
        int32_t tx=(tb_pos==2)?0:(int32_t)(w-sw);
        rbox(f,s,w,h,tx,0,tx+sw-1,(int32_t)h-1,tc);
        bvl(f,s,w,h,tx+4,6,tx+sw-5,30,0x0014B8A6,start_open!=0); font_draw_text(f,s,w,h,tx+10,14,"start",0x00FFFFFF);
        bvl(f,s,w,h,tx+4,34,tx+sw-5,58,0x00EA580C,pwr_open!=0); font_draw_text(f,s,w,h,tx+16,42,"PWR",0x00FFFFFF);
        bvl(f,s,w,h,tx+4,62,tx+sw-5,86,dock_show?0x000284C7:0x00475569,dock_show!=0); font_draw_text(f,s,w,h,tx+12,70,"DOCK",0x00FFFFFF);
        bvl(f,s,w,h,tx+4,90,tx+sw-5,114,dnd_mode?0x00DC2626:0x00334155,dnd_mode!=0); font_draw_text(f,s,w,h,tx+16,98,"DND",0x00FFFFFF);
    }
    if(dock_show && !dnd_mode){
        int32_t dw=348, dh=44, dx=((int32_t)w-dw)/2;
        int32_t dy=(tb_pos==1)?(tb_thick+6):((tb_pos==0)?((int32_t)h-tb_thick-dh-6):((int32_t)h-dh-10));
        bvl(f,s,w,h,dx,dy,dx+dw,dy+dh,tc,false);
        for(int i=0;i<8;i++){int32_t ix=dx+8+i*42,iy=dy+5;bvl(f,s,w,h,ix,iy,ix+34,iy+34,DOCK_COL[i],false);font_draw_text(f,s,w,h,ix+9,iy+13,DOCK_LBL[i],0x00FFFFFF);}
    }
    if(!start_open) return;
    int32_t mw=224, mh=230, mx=(tb_pos==2)?(sw+4):((tb_pos==3)?((int32_t)w-sw-mw-4):4), my=(tb_pos==1)?(tb_thick+2):((tb_pos==0)?((int32_t)h-tb_thick-mh-2):6);
    bvl(f,s,w,h,mx,my,mx+mw,my+mh,style_color256(sm_grad),false);
    font_draw_text(f,s,w,h,mx+12,my+10,user_get_name(0),0x00FFFFFF);
    for(int t=0;t<4;t++){int32_t tx0=mx+6+t*54;bvl(f,s,w,h,tx0,my+28,tx0+50,my+46,sm_cat==t?0x002563EB:0x001E293B,sm_cat==t);font_draw_text(f,s,w,h,tx0+6,my+33,TABS[t],0x00FFFFFF);}
    for(int i=0;i<6;i++){int32_t iy=my+52+i*24;bvl(f,s,w,h,mx+6,iy,mx+mw-6,iy+20,0x000F172A,false);font_draw_text(f,s,w,h,mx+14,iy+6,ITEMS[sm_cat][i],0x00F8FAFC);}
    bvl(f,s,w,h,mx+6,my+200,mx+mw-6,my+222,0x00991B1B,false); font_draw_text(f,s,w,h,mx+14,my+207,"Shutdown System",0x00FFFFFF);
}

int taskbar_hit_test(int32_t cx,int32_t cy,uint32_t w,uint32_t h){
    int32_t sw=tb_thick+24; bool vert=(tb_pos==2||tb_pos==3);
    if(!vert){
        int32_t ty=(tb_pos==1)?0:(int32_t)(h-tb_thick);
        if(cy>=ty && cy<ty+tb_thick){
            if(cx>=4&&cx<=76){start_open=!start_open;return -1;}
            if(cx>=80&&cx<=122){__asm__ volatile("cli; hlt");return -1;}
            if(cx>=(int32_t)w-426&&cx<=(int32_t)w-372){dnd_mode=!dnd_mode;return -1;}
            if(cx>=(int32_t)w-368&&cx<=(int32_t)w-318){dock_show=!dock_show;return -1;}
            int cnt=hx1_0d_tb_count();
            for(int i=0;i<cnt&&i<5;i++){int32_t wx0=128+i*92;if(cx>=wx0&&cx<=wx0+88){hx1_0d_tb_activate(i);return -1;}}
        }
    } else {
        int32_t tx=(tb_pos==2)?0:(int32_t)(w-sw);
        if(cx>=tx && cx<tx+sw){
            if(cy>=6&&cy<=30){start_open=!start_open;return -1;}
            if(cy>=34&&cy<=58){__asm__ volatile("cli; hlt");return -1;}
            if(cy>=62&&cy<=86){dock_show=!dock_show;return -1;}
            if(cy>=90&&cy<=114){dnd_mode=!dnd_mode;return -1;}
        }
    }
    if(dock_show && !dnd_mode){
        int32_t dw=348, dh=44, dx=((int32_t)w-dw)/2, dy=(tb_pos==1)?(tb_thick+6):((tb_pos==0)?((int32_t)h-tb_thick-dh-6):((int32_t)h-dh-10));
        if(cx>=dx&&cx<=dx+dw&&cy>=dy&&cy<=dy+dh){int i=(cx-(dx+8))/42;if(i>=0&&i<8)return DOCK_IDS[i];}
    }
    if(!start_open) return 0;
    int32_t mw=224, mh=230, mx=(tb_pos==2)?(sw+4):((tb_pos==3)?((int32_t)w-sw-mw-4):4), my=(tb_pos==1)?(tb_thick+2):((tb_pos==0)?((int32_t)h-tb_thick-mh-2):6);
    if(cx>=mx&&cx<=mx+mw&&cy>=my&&cy<=my+mh){
        if(cy>=my+28&&cy<=my+46){int t=(cx-(mx+6))/54;if(t>=0&&t<4)sm_cat=t;return -1;}
        if(cy>=my+52&&cy<my+196){int i=(cy-(my+52))/24;if(i>=0&&i<6){start_open=0;return IDS[sm_cat][i];}}
        if(cy>=my+200&&cy<=my+222){__asm__ volatile("cli; hlt");return -1;}
        return -1;
    }
    start_open=0; return 0;
}
