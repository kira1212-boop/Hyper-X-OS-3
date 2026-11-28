#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
static uint8_t vx[12][12];
static int vx_init=0, px=6*256, pz=8*256, ang=0, blk=1; // ang: 0..255 (0=North,-Z)
static const int16_t SIN256[64]={0,25,50,74,98,120,142,162,180,197,212,225,236,244,250,254,256,254,250,244,236,225,212,197,180,162,142,120,98,74,50,25,0,-25,-50,-74,-98,-120,-142,-162,-180,-197,-212,-225,-236,-244,-250,-254,-256,-254,-250,-244,-236,-225,-212,-197,-180,-162,-142,-120,-98,-74,-50,-25};
static int32_t fsin(int a){return SIN256[(a>>2)&63];}
static int32_t fcos(int a){return SIN256[((a>>2)+16)&63];}

static void vx_setup(void){
    for(int z=0;z<12;z++)for(int x=0;x<12;x++) vx[z][x]=(z==0||z==11||x==0||x==11)?2:0;
    vx[4][4]=1; vx[4][5]=1; vx[4][7]=3; vx[4][8]=3; vx[3][6]=4; vx[6][3]=1; vx[7][8]=3;
    px=6*256+128; pz=8*256+128; ang=0; vx_init=1;
}

void voxel_on_key(char c){
    if(!vx_init) vx_setup();
    int32_t dx=(fsin(ang)*64)>>8, dz=-(fcos(ang)*64)>>8;
    if(c=='w'||c=='W'){int nx=px+dx,nz=pz+dz; if(!vx[nz>>8][nx>>8]){px=nx;pz=nz;}}
    if(c=='s'||c=='S'){int nx=px-dx,nz=pz-dz; if(!vx[nz>>8][nx>>8]){px=nx;pz=nz;}}
    if(c=='a'||c=='A'||c=='q'||c=='Q') ang=(ang-10)&255;
    if(c=='d'||c=='D'||c=='e'||c=='E') ang=(ang+10)&255;
    if(c>='1'&&c<='4') blk=c-'0';
    int tx=(px+(fsin(ang)*280>>8))>>8, tz=(pz-(fcos(ang)*280>>8))>>8;
    if(tx>0&&tx<11&&tz>0&&tz<11){
        if(c=='x'||c=='X') vx[tz][tx]=0;
        if((c=='f'||c=='F') && !vx[tz][tx]) vx[tz][tx]=(uint8_t)blk;
    }
}

void voxel_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy){
    if(!vx_init) vx_setup();
    int32_t ry=cy-wy, rx=cx-wx;
    if(ry>220){
        if(rx<110) voxel_on_key('x');
        else if(rx<220) voxel_on_key('f');
        else blk=(blk%4)+1;
    } else voxel_on_key('x');
}

void voxel_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh){
    if(!vx_init) vx_setup();
    int32_t vx0=wx+4, vy0=wy+24, vw=ww-8, vh=wh-54;
    if(vw<60||vh<60) return;
    int32_t mid=vy0+vh/2;
    for(int32_t y=vy0;y<vy0+vh;y++) for(int32_t x=vx0;x<vx0+vw;x++)
        if(x>=0&&y>=0&&(uint32_t)x<mw&&(uint32_t)y<mh) fb[y*st+x]=(y<mid)?0x0038BDF8:0x00166534;

    static const uint32_t BCOL[5]={0,0x0022C55E,0x0094A3B8,0x00B45309,0x0006B6D4};
    int cols=vw/4; if(cols>240) cols=240;
    for(int c=0;c<cols;c++){
        int ra=(ang - 32 + (c*64)/cols)&255;
        int32_t rdx=fsin(ra), rdz=-fcos(ra);
        int32_t rx=px, rz=pz; uint8_t hit=0; int dist=1;
        for(int s=1;s<96;s++){
            rx+=(rdx*24)>>8; rz+=(rdz*24)>>8;
            int gx=rx>>8, gz=rz>>8;
            if(gx<0||gx>=12||gz<0||gz>=12) break;
            if(vx[gz][gx]){hit=vx[gz][gx]; dist=s; break;}
        }
        if(hit){
            int32_t bh=(vh*14)/(dist+4); if(bh>vh) bh=vh;
            int32_t y1=mid-bh/2, y2=mid+bh/2;
            uint32_t col=BCOL[hit];
            if(dist>28) col=(col>>1)&0x007F7F7F;
            int32_t sx0=vx0+(c*vw)/cols, sx1=vx0+((c+1)*vw)/cols;
            for(int32_t y=y1;y<y2;y++) for(int32_t x=sx0;x<sx1;x++)
                if(x>=vx0&&x<vx0+vw&&y>=vy0&&y<vy0+vh&&x>=0&&y>=0&&(uint32_t)x<mw&&(uint32_t)y<mh) fb[y*st+x]=col;
        }
    }
    // Crosshair + Bottom Hotbar
    int32_t cx=vx0+vw/2, cy=mid;
    for(int i=-6;i<=6;i++){
        if(cx+i>=0&&(uint32_t)(cx+i)<mw&&cy>=0&&(uint32_t)cy<mh) fb[cy*st+cx+i]=0x00FFFFFF;
        if(cx>=0&&(uint32_t)cx<mw&&cy+i>=0&&(uint32_t)(cy+i)<mh) fb[(cy+i)*st+cx]=0x00FFFFFF;
    }
    int32_t by=wy+wh-26;
    for(int32_t y=by;y<by+20;y++) for(int32_t x=wx+8;x<wx+330;x++)
        if(x>=0&&y>=0&&(uint32_t)x<mw&&(uint32_t)y<mh) fb[y*st+x]=(x<wx+112)?0x00DC2626:(x<wx+222?0x0016A34A:0x007C3AED);
    font_draw_text(fb,st,mw,mh,wx+16,by+6,"BREAK [X/CLK]",0x00FFFFFF);
    font_draw_text(fb,st,mw,mh,wx+126,by+6,"PLACE [F]",0x00FFFFFF);
    const char* bn[5]={"","1:GRASS","2:STONE","3:WOOD","4:DIAMOND"};
    font_draw_text(fb,st,mw,mh,wx+232,by+6,bn[blk],0x00FFFFFF);
    font_draw_text(fb,st,mw,mh,wx+10,wy+28,"W/S:WALK  A/D:TURN  CLICK/X:BREAK  F:PLACE  1-4:BLOCK",0x000F172A);
}
