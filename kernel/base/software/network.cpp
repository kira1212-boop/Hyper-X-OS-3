#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern "C" {
    int net_e1000_init(void); int net_dhcp_discover(void); int net_real_ping_gw(void);
    int net_ping_host(const char*, uint8_t*);
    void net_set_ipv4(uint8_t,uint8_t,uint8_t,uint8_t,uint8_t,uint8_t,uint8_t,uint8_t);
    int net_real_arp_scan(uint8_t* found_ips, uint8_t* found_macs, int max_hosts);
    uint16_t net_real_port_scan(const uint8_t* dst_ip);
    int net_dns_resolve(const char* host, uint8_t* out_ip);
}

static int sel = 3, fld = 0, nl = 11, scan_cnt = 0;
static char target_host[32] = "example.com";
static char st_msg[56] = "REAL E1000 NIC READY - CLICK SCAN LAN OR PORT SCAN";
static uint8_t s_ips[32];
static uint8_t s_macs[48];
static char port_res[56] = "PORTS: NOT SCANNED YET";

static void box(uint32_t* f,uint32_t s,int32_t x,int32_t y,int32_t w,int32_t h,uint32_t c){for(int32_t yy=y;yy<y+h;yy++)for(int32_t xx=x;xx<x+w;xx++)*(f+yy*s+xx)=c;}
static void u8s(char* o,int* p,uint8_t v){if(v>=100)*(o+(*p)++)='0'+v/100;if(v>=10)*(o+(*p)++)='0'+(v/10)%10;*(o+(*p)++)='0'+v%10;}
static void hex2(char* o,int* p,uint8_t v){const char* h="0123456789ABCDEF";*(o+(*p)++)=*(h+(v>>4));*(o+(*p)++)=*(h+(v&15));}
static void set_st(const char* m){int i=0;while(*(m+i)&&i<54){*(st_msg+i)=*(m+i);i++;}*(st_msg+i)=0;}

void netmgr_on_key(char c) {
    if ((c=='\b'||c==127)&&nl>0) *(target_host+--nl)=0;
    else if (c>=32&&c<127&&nl<30) { *(target_host+nl++)=c; *(target_host+nl)=0; }
}

void netmgr_draw(uint32_t* fb,uint32_t st,uint32_t mw,uint32_t mh,int32_t wx,int32_t wy,int32_t ww,int32_t wh){
    int up=net_e1000_init();
    font_draw_text(fb,st,mw,mh,wx+12,wy+34,up?"INTEL 82540EM E1000 NIC: LINK UP (10.0.2.15)":"NIC NOT FOUND",up?0x00059669:0x00DC2626);

    box(fb,st,wx+10,wy+52,190,20,0x00FFFFFF);
    font_draw_text(fb,st,mw,mh,wx+14,wy+58,nl?target_host:"HOST / IP...",0x000F172A);
    box(fb,st,wx+206,wy+52,88,20,0x00059669); font_draw_text(fb,st,mw,mh,wx+214,wy+58,"ARP SCAN",0x00FFFFFF);
    box(fb,st,wx+300,wy+52,92,20,0x002563EB); font_draw_text(fb,st,mw,mh,wx+308,wy+58,"PORT SCAN",0x00FFFFFF);

    box(fb,st,wx+10,wy+78,ww-20,96,0x000F172A);
    font_draw_text(fb,st,mw,mh,wx+16,wy+84,"LIVE ARP NEIGHBORS (REAL ETHERNET REPLIES):",0x0094A3B8);
    if (scan_cnt == 0) {
        font_draw_text(fb,st,mw,mh,wx+16,wy+102,"Click ARP SCAN to probe 10.0.2.1 - 10.0.2.16",0x00CBD5E1);
    } else {
        for (int i=0; i<scan_cnt && i<4; i++) {
            char ln[48]; int p=0;
            for (int k=0;k<4;k++){u8s(ln,&p,*(s_ips+i*4+k));if(k<3)*(ln+p++)='.';}
            *(ln+p++)=' '; *(ln+p++)='M'; *(ln+p++)='A'; *(ln+p++)='C'; *(ln+p++)=' ';
            for (int k=0;k<6;k++){hex2(ln,&p,*(s_macs+i*6+k));if(k<5)*(ln+p++)=':';}
            *(ln+p)=0;
            font_draw_text(fb,st,mw,mh,wx+16,wy+102+i*16,ln,0x0022C55E);
        }
    }
    box(fb,st,wx+10,wy+180,ww-20,22,0x00E2E8F0);
    font_draw_text(fb,st,mw,mh,wx+16,wy+187,port_res,0x000F172A);

    box(fb,st,wx+10,wy+wh-24,ww-20,18,0x001E293B);
    font_draw_text(fb,st,mw,mh,wx+16,wy+wh-19,st_msg,0x0038BDF8);
}

void netmgr_on_click(int32_t cx,int32_t cy,int32_t wx,int32_t wy){
    (void)sel; (void)fld;
    if (cy>=wy+52 && cy<=wy+72) {
        if (cx>=wx+206 && cx<=wx+294) {
            set_st("PROBING SUBNET VIA REAL ARP...");
            scan_cnt = net_real_arp_scan(s_ips, s_macs, 8);
            set_st(scan_cnt > 0 ? "ARP SCAN COMPLETE: LIVE HOSTS FOUND" : "ARP SCAN COMPLETE: 0 REPLIES");
        } else if (cx>=wx+300 && cx<=wx+392) {
            uint8_t dip[4];
            if (!net_dns_resolve(target_host, dip)) { set_st("DNS RESOLVE FAILED FOR TARGET"); return; }
            set_st("SENDING REAL TCP SYN PROBES...");
            uint16_t mask = net_real_port_scan(dip);
            const char* pnames[6] = {"21 ", "22 ", "53 ", "80 ", "443 ", "8080 "};
            int p = 0; const char* hd = "OPEN TCP PORTS: ";
            while (*hd) *(port_res+p++) = *hd++;
            int any = 0;
            for (int i=0;i<6;i++) if (mask & (1U<<i)) { any=1; const char* s=*(pnames+i); while(*s)*(port_res+p++)=*s++; }
            if (!any) { const char* no = "NONE (FILTERED/CLOSED)"; while(*no)*(port_res+p++)=*no++; }
            *(port_res+p) = 0;
            set_st("TCP SYN PORT SCAN COMPLETE");
        }
    }
}
