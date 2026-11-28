#include <stdint.h>
extern "C" int c_ata_read_sector(uint32_t, uint8_t*);
extern "C" { extern const uint8_t* hx_sataboot_ptr; extern uint32_t hx_sataboot_size; }
extern "C" { extern const uint8_t* hx_sataboot_ptr; extern uint32_t hx_sataboot_size; }
extern "C" void c_system_reboot(void);
#include <stdint.h>
#include "../gui/pal256.h"
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern void user_load_disk(void); extern void user_save_disk(void); extern void user_save_disk(void);
extern "C" {
    void user_sync_primary(const char*,const char*);
    bool gui_is_installed(void); void gui_set_installed(void); void gui_sync_login_user(const char*); void gui_liveboot_enter(void);
    int c_ata_write_sector(uint32_t,const uint8_t*); void rust_format_hxfs_superblock(uint8_t*);
    int net_e1000_init(void); uint32_t asm_pci_find_nic(void); int net_real_ping_gw(void); int net_real_arp_scan(uint8_t*,uint8_t*,int);
    extern const uint8_t grub_disk_data[]; extern const uint8_t grub_disk_end[];
}
static int setup_active = -1, step = 0, part_mode = 0, net_mode = 0, field = 0, show_pw = 1, ul = 5, pl = 0, sl = 11, wl = 0, sel_net = 0;
static char u_buf[16] = "ADMIN", p_buf[16] = "", ssid_buf[20] = "HyperNet-5G", wpass_buf[20] = "", net_st[32] = "READY TO CONNECT";
static char net_list[3][28] = {"[CLICK SCAN FOR REAL NIC]", "[NO 802.11 WIFI DRIVER]", "[WIRED ETHERNET ONLY]"};
static uint32_t inst_cur = 0, inst_tot = 0;
extern "C" void boot_setup_reopen(void) { setup_active = 1; step = 0; }
bool boot_setup_is_active(void) { if (setup_active == -1) setup_active = gui_is_installed() ? 0 : 1; return setup_active == 1; }
static void box(uint32_t* f,uint32_t st,uint32_t mw,uint32_t mh,int32_t x,int32_t y,int32_t w,int32_t h,uint32_t c){uint32_t q=pal256_snap(c,widget_get_pal_scheme());for(int32_t yy=y;yy<y+h;yy++)if(yy>=0&&yy<(int32_t)mh)for(int32_t xx=x;xx<x+w;xx++)if(xx>=0&&xx<(int32_t)mw)*(f+yy*st+xx)=q;}
static void gloss(uint32_t* f,uint32_t st,uint32_t mw,uint32_t mh,int32_t x,int32_t y,int32_t w,int32_t h,uint32_t hi,uint32_t lo){box(f,st,mw,mh,x,y,w,h,0x000F172A);box(f,st,mw,mh,x,y,w-1,h-1,0x00FFFFFF);if(w>2&&h>2){int32_t hh=(h-2)/2;box(f,st,mw,mh,x+1,y+1,w-2,hh,hi);box(f,st,mw,mh,x+1,y+1+hh,w-2,h-2-hh,lo);}}
static void scpy(char* d, const char* s, int mx){int i=0;while(s[i]&&i<mx-1){d[i]=s[i];i++;}d[i]=0;}
static int p1_mb = 32, p2_mb = 256, p3_mb = 512, del_ok = 0, inst_done = 0;
static void delete_installed_parts(void) {
    uint8_t z[512] = {0};
    c_ata_write_sector(0, z); c_ata_write_sector(1, z); c_ata_write_sector(2048U, z); c_ata_write_sector(50200U, z);
    del_ok = 1;
}
static void stamp_all_partition_sigs(void){
    uint32_t lbas[3] = {1U, (uint32_t)(1 + p1_mb*2048), (uint32_t)(1 + (p1_mb+p2_mb)*2048)};
    uint32_t szs[3]  = {(uint32_t)(p1_mb*2048), (uint32_t)(p2_mb*2048), (uint32_t)(p3_mb*2048)};
    for(int p=0; p<3; p++){
        uint8_t sg[512] = {0};
        const char* m = "HXFS3_PART_SIG";
        for(int i=0; m[i]; i++) sg[i] = (uint8_t)m[i];
        sg[15] = (uint8_t)p;
        *(uint32_t*)(sg+16) = 0x48584653U; // "HXFS"
        *(uint32_t*)(sg+20) = lbas[p];
        *(uint32_t*)(sg+24) = szs[p];
        *(uint32_t*)(sg+28) = (p < 2) ? lbas[p+1] : 0U; // Next partition LBA pointer
        c_ata_write_sector(lbas[p] == 1U ? 2047U : lbas[p], sg);
    }
}
static void write_mbr_and_user(void){
    uint8_t s[512]={0}; c_ata_read_sector(0, s); for(int i=446;i<510;i++)s[i]=0;
    s[446]=0x80; s[450]=0x83; s[454]=1; *(uint32_t*)(s+458)=(uint32_t)(p1_mb*2048);
    s[466]=0x00; s[470]=0x82; *(uint32_t*)(s+474)=(uint32_t)(1+p1_mb*2048); *(uint32_t*)(s+478)=(uint32_t)(p2_mb*2048);
    s[482]=0x00; s[486]=0x7F; *(uint32_t*)(s+490)=(uint32_t)(1+(p1_mb+p2_mb)*2048); *(uint32_t*)(s+494)=(uint32_t)(p3_mb*2048);
    s[510]=0x55; s[511]=0xAA; c_ata_write_sector(0, s);
    for(int i=0;i<512;i++)s[i]=0;
    /* Keep HXFS3 superblock at sector 2048! */
    stamp_all_partition_sigs();
    user_sync_primary(u_buf,p_buf); user_save_disk(); user_load_disk(); gui_sync_login_user(u_buf);
}
bool boot_setup_tick(void){if(setup_active!=1||step!=3)return false;const uint8_t* src=hx_sataboot_ptr?hx_sataboot_ptr:grub_disk_data;uint32_t tb=hx_sataboot_ptr?hx_sataboot_size:(uint32_t)((uintptr_t)grub_disk_end-(uintptr_t)grub_disk_data);if(inst_tot==0){inst_tot=(tb+511U)/512U;if(inst_tot<64U)inst_tot=64U;inst_cur=0;}uint8_t sb[512];for(int k=0;k<256&&inst_cur<inst_tot;k++,inst_cur++){uint32_t off=inst_cur*512U;for(uint32_t i=0;i<512U;i++)sb[i]=(off+i<tb)?src[off+i]:0;c_ata_write_sector(inst_cur,sb);}if(inst_cur>=inst_tot && !inst_done){write_mbr_and_user();gui_set_installed();inst_done=1;}return !inst_done;}
void boot_setup_on_key(char c){if(step==1){char* b=field?wpass_buf:ssid_buf;int* l=field?&wl:&sl;if(c==9)field=!field;else if((c==8||c==127)&&*l>0)b[--(*l)]=0;else if(c>=32&&c<127&&*l<18){b[(*l)++]=c;b[*l]=0;}}else if(step==2){char* b=field?p_buf:u_buf;int* l=field?&pl:&ul;if(c==9)field=!field;else if((c==8||c==127)&&*l>0)b[--(*l)]=0;else if(c>=32&&c<127&&*l<14){b[(*l)++]=c;b[*l]=0;}}}
bool boot_setup_on_click(int32_t cx,int32_t cy,uint32_t mw,uint32_t mh){int32_t bx=(int32_t)mw/2-240,by=(int32_t)mh/2-165;if(step==0){if(cy>=by+64&&cy<=by+92){part_mode=0;p1_mb=32;p2_mb=256;p3_mb=512;}if(cy>=by+96&&cy<=by+124)part_mode=1;if(part_mode==1&&cy>=by+128&&cy<=by+150){if(cx<bx+160)p1_mb=(p1_mb>=128)?16:p1_mb+16;else if(cx<bx+310)p2_mb=(p2_mb>=1024)?64:p2_mb+64;else p3_mb=(p3_mb>=4096)?256:p3_mb+256;}if(cy>=by+156&&cy<=by+184)delete_installed_parts();if(cy>=by+190&&cy<=by+220){setup_active=0;gui_liveboot_enter();return true;}if(cy>=by+265&&cy<=by+300&&cx>=bx+310){step=1;field=1;}}else if(step==1){if(cy>=by+60&&cy<=by+84&&cx<=bx+160){uint32_t nic=asm_pci_find_nic();uint8_t ip[32],mc[48];int cnt=nic?net_real_arp_scan(ip,mc,4):0;if(!nic){scpy(net_list[0],"PCI SCAN: NO NIC FOUND",28);scpy(net_st,"NO HARDWARE NIC",32);}else{scpy(net_list[0],(nic&0xFFFF)==0x8086?"PCI: INTEL E1000 ETH":"PCI: REALTEK/OTHER NIC",28);scpy(net_st,cnt?"ARP LINK UP (ONLINE)":"NIC FOUND - CABLE UNPLUGGED",32);}}if(cy>=by+60&&cy<=by+84&&cx>bx+170){net_mode=(cx<bx+310)?0:1;field=1;}for(int r=0;r<3;r++){int32_t ry=by+90+r*20;if(cy>=ry&&cy<=ry+19){sel_net=r;scpy(ssid_buf,net_list[r],19);sl=0;while(ssid_buf[sl])sl++;field=1;}}if(cy>=by+156&&cy<=by+180)field=0;if(cy>=by+186&&cy<=by+212){if(cx>=bx+395)show_pw=!show_pw;else field=1;}if(cy>=by+222&&cy<=by+248&&cx<=bx+200){scpy(net_st,(net_e1000_init()&&net_real_ping_gw())?"CONNECTED (PING OK)":"NO LINK / UNSUPPORTED NIC",32);}if(cy>=by+265&&cy<=by+300&&cx>=bx+310){step=2;field=0;}}else if(step==2){if(cy>=by+76&&cy<=by+106)field=0;if(cy>=by+132&&cy<=by+162){if(cx>=bx+395)show_pw=!show_pw;else field=1;}if(cy>=by+260&&cy<=by+305&&cx>=bx+250){step=3;inst_cur=0;inst_tot=0;inst_done=0;}}else if(step==3 && inst_done){if(cx>=bx+140&&cx<=bx+340&&cy>=by+180&&cy<=by+216)c_system_reboot();if(cx>=bx+140&&cx<=bx+340&&cy>=by+224&&cy<=by+256)setup_active=0;}return true;}
void boot_setup_draw(uint32_t* fb,uint32_t st,uint32_t mw,uint32_t mh){gloss(fb,st,mw,mh,0,0,(int32_t)mw,(int32_t)mh,0x001E3A8A,0x000F172A);int32_t bx=(int32_t)mw/2-240,by=(int32_t)mh/2-165;gloss(fb,st,mw,mh,bx,by,480,320,0x00F8FAFC,0x00CBD5E1);gloss(fb,st,mw,mh,bx+3,by+3,474,28,0x0060A5FA,0x001D4ED8);font_draw_text(fb,st,mw,mh,bx+14,by+12,"HYPER X OS 3.00 - SYSTEM INSTALL & LIVE BOOT",0x00FFFFFF);if(step==0){font_draw_text(fb,st,mw,mh,bx+20,by+42,"STEP 1/4: PARTITION LAYOUT (P1:GRUB P2:SWAP P3:SYS)",0x000F172A);gloss(fb,st,mw,mh,bx+20,by+64,440,28,part_mode==0?0x0086EFAC:0x00E2E8F0,part_mode==0?0x0016A34A:0x00CBD5E1);font_draw_text(fb,st,mw,mh,bx+28,by+74,"1. AUTO: P1=GRUB(32M) P2=RAMSWAP(256M) P3=SYS(512M)",0x000F172A);gloss(fb,st,mw,mh,bx+20,by+96,440,28,part_mode==1?0x0086EFAC:0x00E2E8F0,part_mode==1?0x0016A34A:0x00CBD5E1);font_draw_text(fb,st,mw,mh,bx+28,by+106,"4. MANUAL PARTITION SET (CLICK P1/P2/P3 BELOW +)",0x000F172A);if(part_mode==1){char pb[64]="P1:GRUB+  |  P2:SWAP+  |  P3:SYS+ (MODIFIED)";gloss(fb,st,mw,mh,bx+20,by+128,440,22,0x00FEF08A,0x00FDE047);font_draw_text(fb,st,mw,mh,bx+28,by+135,pb,0x000F172A);}gloss(fb,st,mw,mh,bx+20,by+156,440,28,0x00FCA5A5,0x00DC2626);font_draw_text(fb,st,mw,mh,bx+28,by+166,del_ok?"[OK] INSTALLED PARTITIONS DELETED & WIPED!":"[DELETE PARTITION] WIPE INSTALLED OS & RESET MBR",0x00FFFFFF);gloss(fb,st,mw,mh,bx+20,by+190,440,30,0x0093C5FD,0x002563EB);font_draw_text(fb,st,mw,mh,bx+28,by+201,"[LIVEBOOT] TRY HYPER X OS LIVE (NO DISK WRITE)",0x00FFFFFF);gloss(fb,st,mw,mh,bx+310,by+265,150,32,0x004ADE80,0x0015803D);font_draw_text(fb,st,mw,mh,bx+355,by+277,"NEXT >",0x00FFFFFF);}else if(step==1){font_draw_text(fb,st,mw,mh,bx+20,by+40,"STEP 2/4: SCAN NETWORKS & WI-FI PASSWORD",0x000F172A);gloss(fb,st,mw,mh,bx+20,by+60,140,24,0x0038BDF8,0x000284C7);font_draw_text(fb,st,mw,mh,bx+34,by+68,"SCAN NETWORKS",0x00FFFFFF);gloss(fb,st,mw,mh,bx+170,by+60,135,24,net_mode==0?0x0060A5FA:0x00E2E8F0,net_mode==0?0x001D4ED8:0x00CBD5E1);font_draw_text(fb,st,mw,mh,bx+195,by+68,"AUTO DHCP",net_mode==0?0x00FFFFFF:0x000F172A);gloss(fb,st,mw,mh,bx+315,by+60,145,24,net_mode==1?0x0060A5FA:0x00E2E8F0,net_mode==1?0x001D4ED8:0x00CBD5E1);font_draw_text(fb,st,mw,mh,bx+332,by+68,"MANUAL/PASS",net_mode==1?0x00FFFFFF:0x000F172A);for(int r=0;r<3;r++){int32_t ry=by+90+r*20;box(fb,st,mw,mh,bx+20,ry,440,19,sel_net==r?0x00DBEAFE:0x00FFFFFF);font_draw_text(fb,st,mw,mh,bx+28,ry+5,net_list[r],0x000F172A);}box(fb,st,mw,mh,bx+20,by+156,440,24,field==0?0x00FEF08A:0x00FFFFFF);font_draw_text(fb,st,mw,mh,bx+28,by+164,ssid_buf,0x000F172A);box(fb,st,mw,mh,bx+20,by+186,370,25,field==1?0x00FEF08A:0x00FFFFFF);char m[20]={0};for(int i=0;i<wl&&i<18;i++)m[i]=42;font_draw_text(fb,st,mw,mh,bx+28,by+194,wl?(show_pw?wpass_buf:m):"TYPE WI-FI PASSWORD...",0x000F172A);gloss(fb,st,mw,mh,bx+395,by+186,65,25,0x0094A3B8,0x00475569);font_draw_text(fb,st,mw,mh,bx+410,by+194,show_pw?"HIDE":"SHOW",0x00FFFFFF);gloss(fb,st,mw,mh,bx+20,by+222,175,26,0x0038BDF8,0x000284C7);font_draw_text(fb,st,mw,mh,bx+48,by+231,"CONNECT / TEST",0x00FFFFFF);font_draw_text(fb,st,mw,mh,bx+205,by+231,net_st,0x0015803D);gloss(fb,st,mw,mh,bx+310,by+265,150,32,0x004ADE80,0x0015803D);font_draw_text(fb,st,mw,mh,bx+355,by+277,"NEXT >",0x00FFFFFF);}else if(step==2){font_draw_text(fb,st,mw,mh,bx+20,by+42,"STEP 3/4: CREATE ADMIN USER (INSTANT TYPING)",0x000F172A);font_draw_text(fb,st,mw,mh,bx+20,by+62,"USERNAME:",0x000F172A);box(fb,st,mw,mh,bx+20,by+76,440,30,field==0?0x00FEF08A:0x00FFFFFF);font_draw_text(fb,st,mw,mh,bx+28,by+87,u_buf,0x000F172A);font_draw_text(fb,st,mw,mh,bx+20,by+118,"PASSWORD:",0x000F172A);box(fb,st,mw,mh,bx+20,by+132,370,30,field==1?0x00FEF08A:0x00FFFFFF);char m[16]={0};for(int i=0;i<pl&&i<15;i++)m[i]=42;font_draw_text(fb,st,mw,mh,bx+28,by+143,pl?(show_pw?p_buf:m):"TYPE PASSWORD...",0x000F172A);gloss(fb,st,mw,mh,bx+395,by+132,65,30,0x0094A3B8,0x00475569);font_draw_text(fb,st,mw,mh,bx+410,by+143,show_pw?"HIDE":"SHOW",0x00FFFFFF);gloss(fb,st,mw,mh,bx+260,by+265,200,32,0x004ADE80,0x0015803D);font_draw_text(fb,st,mw,mh,bx+292,by+277,"INSTALL TO DISK",0x00FFFFFF);}else{font_draw_text(fb,st,mw,mh,bx+20,by+60,inst_done?"STEP 4/4: INSTALL COMPLETE! REMOVE USB & REBOOT":"STEP 4/4: INSTALLING TO INTERNAL DISK...",0x000F172A);box(fb,st,mw,mh,bx+20,by+110,440,28,0x000F172A);int32_t pw=inst_done?436:((inst_tot>0)?(int32_t)((inst_cur*436U)/inst_tot):20);if(pw>436)pw=436;gloss(fb,st,mw,mh,bx+22,by+112,pw,24,0x004ADE80,0x0016A34A);if(inst_done){gloss(fb,st,mw,mh,bx+140,by+180,200,36,0x004ADE80,0x0015803D);font_draw_text(fb,st,mw,mh,bx+196,by+194,"REBOOT NOW",0x00FFFFFF);gloss(fb,st,mw,mh,bx+140,by+224,200,32,0x0093C5FD,0x002563EB);font_draw_text(fb,st,mw,mh,bx+176,by+236,"GO TO LOGIN >",0x00FFFFFF);}}}