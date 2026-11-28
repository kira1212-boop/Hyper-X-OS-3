#include <stdint.h>

static inline void outl(uint16_t p, uint32_t v) { __asm__ volatile("outl %0,%1"::"a"(v),"Nd"(p)); }
static inline uint32_t inl(uint16_t p) { uint32_t v; __asm__ volatile("inl %1,%0":"=a"(v):"Nd"(p)); return v; }

static volatile uint32_t* mmio = 0;
static int nic_ready = 0;
static uint8_t mac_b[6] = {0x52, 0x54, 0x00, 0x12, 0x34, 0x56};
static uint8_t gw_mac[6] = {0x52, 0x55, 0x0a, 0x00, 0x02, 0x02};
static uint8_t my_ip[4] = {10, 0, 2, 15};
static uint8_t gw_ip[4] = {10, 0, 2, 2};
static uint8_t dns_ip[4] = {10, 0, 2, 3};
static int have_gw_mac = 0;

// 16-byte aligned RX/TX descriptor rings + packet buffers in low DMA RAM
static uint8_t rx_ring[128] __attribute__((aligned(16)));
static uint8_t tx_ring[128] __attribute__((aligned(16)));
static uint8_t rx_bufs[8 * 2048] __attribute__((aligned(16)));
static uint8_t tx_buf[2048]  __attribute__((aligned(16)));
static uint16_t rx_cur = 0, tx_cur = 0, ip_id_seq = 1;

static void mcpy(void* d, const void* s, uint32_t n) {
    uint8_t* a = (uint8_t*)d; const uint8_t* b = (const uint8_t*)s;
    for (uint32_t i = 0; i < n; i++) *(a + i) = *(b + i);
}
static void mset(void* d, uint8_t v, uint32_t n) {
    uint8_t* a = (uint8_t*)d;
    for (uint32_t i = 0; i < n; i++) *(a + i) = v;
}
static uint16_t csum16(const uint8_t* p, uint32_t len) {
    uint32_t sum = 0;
    for (uint32_t i = 0; i + 1 < len; i += 2) sum += ((uint32_t)(*(p + i)) << 8) | *(p + i + 1);
    if (len & 1) sum += (uint32_t)(*(p + len - 1)) << 8;
    while (sum >> 16) sum = (sum & 0xFFFFU) + (sum >> 16);
    return (uint16_t)(~sum);
}

static int nic_type = 0; // 1 = Intel e1000/I219, 2 = Realtek RTL8168/8111
static volatile uint8_t* rtl_mmio = 0;

static void e1000_tx(const uint8_t* pkt, uint16_t len) {
    if (!nic_ready || len > 1514) return;
    mcpy(tx_buf, pkt, len);
    if (nic_type == 1 && mmio) {
        uint32_t* d = (uint32_t*)(tx_ring + (uint32_t)tx_cur * 16U);
        *(d + 0) = (uint32_t)(uintptr_t)tx_buf; *(d + 1) = 0;
        *(d + 2) = (uint32_t)len | (1U << 24) | (1U << 25) | (1U << 27); *(d + 3) = 0;
        tx_cur = (tx_cur + 1) & 7;
        *(mmio + (0x3818 / 4)) = tx_cur;
        for (volatile int w = 0; w < 50000; w++) { if ((*(d + 3)) & 0xF) break; }
    } else if (nic_type == 2 && rtl_mmio) {
        uint32_t* d = (uint32_t*)tx_ring;
        *(d + 2) = (uint32_t)(uintptr_t)tx_buf; *(d + 3) = 0; *(d + 1) = 0;
        *(d + 0) = (uint32_t)len | 0xF0000000U; // OWN | EOR | FS | LS
        *(rtl_mmio + 0x38) = 0x40; // NPQ poll
        for (volatile int w = 0; w < 80000; w++) { if (!(*(d + 0) & 0x80000000U)) break; }
    }
}

static int e1000_rx_poll(uint8_t* out, uint16_t max_len) {
    if (!nic_ready) return 0;
    if (nic_type == 1 && mmio) {
        uint32_t* d = (uint32_t*)(rx_ring + (uint32_t)rx_cur * 16U);
        if (((*(d + 3)) & 1U) == 0) return 0;
        uint16_t len = (uint16_t)(*(d + 2) & 0xFFFFU);
        if (len > max_len) len = max_len;
        mcpy(out, rx_bufs + (uint32_t)rx_cur * 2048U, len);
        *(d + 3) = 0; uint16_t old = rx_cur; rx_cur = (rx_cur + 1) & 7;
        *(mmio + (0x2818 / 4)) = old;
        return (int)len;
    } else if (nic_type == 2 && rtl_mmio) {
        uint32_t* d = (uint32_t*)rx_ring;
        uint32_t fl = *(d + 0);
        if (fl & 0x80000000U) return 0;
        uint16_t len = (uint16_t)(fl & 0x3FFFU);
        if (len > 4) len -= 4;
        if (len > max_len) len = max_len;
        mcpy(out, rx_bufs, len);
        *(d + 2) = (uint32_t)(uintptr_t)rx_bufs; *(d + 3) = 0;
        *(d + 0) = 0xC0000000U | 2040U; // OWN | EOR
        return (int)len;
    }
    return 0;
}

int net_e1000_init(void) {
    if (nic_ready) return 1;
    for (uint32_t bus = 0; bus < 8 && !nic_ready; bus++) {
        for (uint32_t d = 0; d < 32 && !nic_ready; d++) {
            uint32_t base = 0x80000000U | (bus << 16) | (d << 11);
            outl(0xCF8, base); uint32_t id = inl(0xCFC);
            if (id == 0xFFFFFFFFU || id == 0) continue;
            uint16_t vid = (uint16_t)(id & 0xFFFFU), did = (uint16_t)(id >> 16);
            if (vid == 0x8086U && (did == 0x100EU || did == 0x100FU || did == 0x1570U || did == 0x156FU || did == 0x153AU || did == 0x15B7U || did == 0x15B8U)) {
                outl(0xCF8, base | 0x04); uint32_t cmd = inl(0xCFC);
                outl(0xCF8, base | 0x04); outl(0xCFC, cmd | 0x06);
                outl(0xCF8, base | 0x10);
                mmio = (volatile uint32_t*)(uintptr_t)(inl(0xCFC) & 0xFFFFFFF0U);
                uint32_t ral = *(mmio + (0x5400 / 4)), rah = *(mmio + (0x5404 / 4));
                if (ral != 0) {
                    *(mac_b + 0) = ral & 0xFF; *(mac_b + 1) = (ral >> 8) & 0xFF; *(mac_b + 2) = (ral >> 16) & 0xFF;
                    *(mac_b + 3) = (ral >> 24) & 0xFF; *(mac_b + 4) = rah & 0xFF; *(mac_b + 5) = (rah >> 8) & 0xFF;
                }
                mset(rx_ring, 0, 128); mset(tx_ring, 0, 128);
                for (int i = 0; i < 8; i++) {
                    uint32_t* rd = (uint32_t*)(rx_ring + i * 16);
                    *(rd + 0) = (uint32_t)(uintptr_t)(rx_bufs + i * 2048);
                }
                *(mmio + (0x2800 / 4)) = (uint32_t)(uintptr_t)rx_ring; *(mmio + (0x2804 / 4)) = 0;
                *(mmio + (0x2808 / 4)) = 128; *(mmio + (0x2810 / 4)) = 0; *(mmio + (0x2818 / 4)) = 7;
                *(mmio + (0x0100 / 4)) = (1U << 1) | (1U << 2) | (1U << 3) | (1U << 4) | (1U << 15) | (1U << 26);
                *(mmio + (0x3800 / 4)) = (uint32_t)(uintptr_t)tx_ring; *(mmio + (0x3804 / 4)) = 0;
                *(mmio + (0x3808 / 4)) = 128; *(mmio + (0x3810 / 4)) = 0; *(mmio + (0x3818 / 4)) = 0;
                *(mmio + (0x0400 / 4)) = (1U << 1) | (1U << 3) | (15U << 4) | (64U << 12);
                nic_type = 1; nic_ready = 1;
            } else if (vid == 0x10ECU && (did == 0x8168U || did == 0x8169U || did == 0x8136U)) {
                outl(0xCF8, base | 0x04); uint32_t cmd = inl(0xCFC);
                outl(0xCF8, base | 0x04); outl(0xCFC, cmd | 0x06);
                outl(0xCF8, base | 0x18); uint32_t bar = inl(0xCFC);
                if (bar & 1U) { outl(0xCF8, base | 0x10); bar = inl(0xCFC); }
                rtl_mmio = (volatile uint8_t*)(uintptr_t)(bar & 0xFFFFFFF0U);
                for (int i = 0; i < 6; i++) *(mac_b + i) = *(rtl_mmio + i);
                *(rtl_mmio + 0x37) = 0x10; // Reset
                for (volatile int w = 0; w < 50000; w++) { if (!(*(rtl_mmio + 0x37) & 0x10)) break; }
                *(rtl_mmio + 0x50) = 0xC0; // Unlock config
                mset(rx_ring, 0, 128); mset(tx_ring, 0, 128);
                uint32_t* rd = (uint32_t*)rx_ring;
                *(rd + 2) = (uint32_t)(uintptr_t)rx_bufs; *(rd + 0) = 0xC0000000U | 2040U;
                *(volatile uint32_t*)(rtl_mmio + 0xE4) = (uint32_t)(uintptr_t)rx_ring; *(volatile uint32_t*)(rtl_mmio + 0xE8) = 0;
                *(volatile uint32_t*)(rtl_mmio + 0x20) = (uint32_t)(uintptr_t)tx_ring; *(volatile uint32_t*)(rtl_mmio + 0x24) = 0;
                *(volatile uint32_t*)(rtl_mmio + 0x44) = 0x0000E70FU; // Accept broadcast/multicast/unicast
                *(volatile uint32_t*)(rtl_mmio + 0x40) = 0x03000700U;
                *(rtl_mmio + 0x37) = 0x0C; // Enable TX + RX
                *(rtl_mmio + 0x50) = 0x00; // Lock config
                nic_type = 2; nic_ready = 1;
            }
        }
    }
    return nic_ready;
}

static uint8_t pkt_tx_buf[1536];
static uint8_t pkt_rx_buf[1536];

static int resolve_gw_arp(void) {
    if (have_gw_mac) return 1;
    mset(pkt_tx_buf, 0, 60);
    for (int i = 0; i < 6; i++) *(pkt_tx_buf + i) = 0xFF;
    mcpy(pkt_tx_buf + 6, mac_b, 6);
    *(pkt_tx_buf + 12) = 0x08; *(pkt_tx_buf + 13) = 0x06;
    *(pkt_tx_buf + 15) = 1; *(pkt_tx_buf + 16) = 0x08;
    *(pkt_tx_buf + 18) = 6; *(pkt_tx_buf + 19) = 4; *(pkt_tx_buf + 21) = 1;
    mcpy(pkt_tx_buf + 22, mac_b, 6); mcpy(pkt_tx_buf + 28, my_ip, 4);
    mcpy(pkt_tx_buf + 38, gw_ip, 4);
    e1000_tx(pkt_tx_buf, 60);
    for (int t = 0; t < 200000; t++) {
        int n = e1000_rx_poll(pkt_rx_buf, 1514);
        if (n >= 42 && *(pkt_rx_buf + 12) == 0x08 && *(pkt_rx_buf + 13) == 0x06 && *(pkt_rx_buf + 21) == 2) {
            mcpy(gw_mac, pkt_rx_buf + 22, 6); have_gw_mac = 1; return 1;
        }
    }
    return 0;
}

static void build_ipv4(uint8_t* f, uint8_t proto, const uint8_t* dst_ip, uint16_t payload_len) {
    mcpy(f, gw_mac, 6); mcpy(f + 6, mac_b, 6);
    *(f + 12) = 0x08; *(f + 13) = 0x00;
    uint16_t tot = 20 + payload_len;
    *(f + 14) = 0x45; *(f + 15) = 0;
    *(f + 16) = (uint8_t)(tot >> 8); *(f + 17) = (uint8_t)tot;
    uint16_t id = ip_id_seq++;
    *(f + 18) = (uint8_t)(id >> 8); *(f + 19) = (uint8_t)id;
    *(f + 20) = 0x40; *(f + 21) = 0; *(f + 22) = 64; *(f + 23) = proto;
    *(f + 24) = 0; *(f + 25) = 0;
    mcpy(f + 26, my_ip, 4); mcpy(f + 30, dst_ip, 4);
    uint16_t cs = csum16(f + 14, 20);
    *(f + 24) = (uint8_t)(cs >> 8); *(f + 25) = (uint8_t)cs;
}

int net_real_ping_ip(const uint8_t* dst) {
    if (!net_e1000_init() || !resolve_gw_arp()) return 0;
    mset(pkt_tx_buf, 0, 74);
    *(pkt_tx_buf + 34) = 8; *(pkt_tx_buf + 38) = 0x12; *(pkt_tx_buf + 39) = 0x34; *(pkt_tx_buf + 41) = 1;
    uint16_t ic = csum16(pkt_tx_buf + 34, 40);
    *(pkt_tx_buf + 36) = (uint8_t)(ic >> 8); *(pkt_tx_buf + 37) = (uint8_t)ic;
    build_ipv4(pkt_tx_buf, 1, dst, 40);
    e1000_tx(pkt_tx_buf, 74);
    for (int t = 0; t < 400000; t++) {
        int n = e1000_rx_poll(pkt_rx_buf, 1514);
        if (n >= 42 && *(pkt_rx_buf + 12) == 0x08 && *(pkt_rx_buf + 13) == 0x00 && *(pkt_rx_buf + 23) == 1 && *(pkt_rx_buf + 34) == 0) return 1;
    }
    return 0;
}

int net_dns_resolve(const char* host, uint8_t* out_ip) {
    if (!net_e1000_init() || !resolve_gw_arp() || !host || !out_ip) return 0;
    mset(pkt_tx_buf, 0, 256);
    uint8_t* udp = pkt_tx_buf + 34;
    *(udp + 0) = 0xD4; *(udp + 1) = 0x31; *(udp + 2) = 0x00; *(udp + 3) = 53;
    uint8_t* dns = udp + 8;
    *(dns + 0) = 0xAB; *(dns + 1) = 0xCD; *(dns + 2) = 0x01; *(dns + 3) = 0x00; *(dns + 5) = 1;
    int p = 12, i = 0;
    while (*(host + i)) {
        int lpos = p++, cnt = 0;
        while (*(host + i) && *(host + i) != '.') { *(dns + p++) = (uint8_t)(*(host + i++)); cnt++; }
        *(dns + lpos) = (uint8_t)cnt;
        if (*(host + i) == '.') i++;
    }
    *(dns + p++) = 0; *(dns + p++) = 0; *(dns + p++) = 1; *(dns + p++) = 0; *(dns + p++) = 1;
    uint16_t ulen = (uint16_t)(8 + p);
    *(udp + 4) = (uint8_t)(ulen >> 8); *(udp + 5) = (uint8_t)ulen;
    build_ipv4(pkt_tx_buf, 17, dns_ip, ulen);
    e1000_tx(pkt_tx_buf, (uint16_t)(34 + ulen));
    for (int t = 0; t < 500000; t++) {
        int n = e1000_rx_poll(pkt_rx_buf, 1514);
        if (n >= 62 && *(pkt_rx_buf + 23) == 17 && *(pkt_rx_buf + 42) == 0xAB && *(pkt_rx_buf + 43) == 0xCD) {
            uint16_t an = ((uint16_t)(*(pkt_rx_buf + 48)) << 8) | *(pkt_rx_buf + 49);
            if (an >= 1 && n >= 16) { mcpy(out_ip, pkt_rx_buf + n - 4, 4); return 1; }
        }
    }
    return 0;
}

static void send_tcp_seg(const uint8_t* dst, uint16_t sp, uint16_t dp, uint32_t seq, uint32_t ack, uint8_t fl, const uint8_t* data, uint16_t dlen) {
    uint16_t tlen = (uint16_t)(20 + dlen);
    mset(pkt_tx_buf, 0, 34 + tlen);
    uint8_t* tc = pkt_tx_buf + 34;
    *(tc + 0) = (uint8_t)(sp >> 8); *(tc + 1) = (uint8_t)sp;
    *(tc + 2) = (uint8_t)(dp >> 8); *(tc + 3) = (uint8_t)dp;
    *(tc + 4) = (uint8_t)(seq >> 24); *(tc + 5) = (uint8_t)(seq >> 16); *(tc + 6) = (uint8_t)(seq >> 8); *(tc + 7) = (uint8_t)seq;
    *(tc + 8) = (uint8_t)(ack >> 24); *(tc + 9) = (uint8_t)(ack >> 16); *(tc + 10) = (uint8_t)(ack >> 8); *(tc + 11) = (uint8_t)ack;
    *(tc + 12) = 0x50; *(tc + 13) = fl; *(tc + 14) = 0x20; *(tc + 15) = 0x00;
    if (dlen > 0 && data) mcpy(tc + 20, data, dlen);
    // Pseudo-header checksum
    uint8_t ph[12];
    mcpy(ph, my_ip, 4); mcpy(ph + 4, dst, 4); *(ph + 8) = 0; *(ph + 9) = 6;
    *(ph + 10) = (uint8_t)(tlen >> 8); *(ph + 11) = (uint8_t)tlen;
    uint32_t s = 0;
    for (int i = 0; i < 12; i += 2) s += ((uint32_t)(*(ph + i)) << 8) | *(ph + i + 1);
    for (int i = 0; i + 1 < tlen; i += 2) s += ((uint32_t)(*(tc + i)) << 8) | *(tc + i + 1);
    if (tlen & 1) s += (uint32_t)(*(tc + tlen - 1)) << 8;
    while (s >> 16) s = (s & 0xFFFFU) + (s >> 16);
    uint16_t cs = (uint16_t)(~s);
    *(tc + 16) = (uint8_t)(cs >> 8); *(tc + 17) = (uint8_t)cs;
    build_ipv4(pkt_tx_buf, 6, dst, tlen);
    e1000_tx(pkt_tx_buf, (uint16_t)(34 + tlen));
}

int net_http_get(const char* host, char* out_buf, int max_out) {
    uint8_t ip[4];
    if (!net_dns_resolve(host, ip)) return -1;
    uint16_t sp = (uint16_t)(41000 + (ip_id_seq & 1023));
    uint32_t seq = 0x10002000U, srv_seq = 0;
    send_tcp_seg(ip, sp, 80, seq, 0, 0x02, 0, 0); // SYN
    int connected = 0;
    for (int t = 0; t < 500000; t++) {
        int n = e1000_rx_poll(pkt_rx_buf, 1514);
        if (n >= 54 && *(pkt_rx_buf + 23) == 6 && ((*(pkt_rx_buf + 47)) & 0x12) == 0x12) {
            srv_seq = ((uint32_t)(*(pkt_rx_buf + 38)) << 24) | ((uint32_t)(*(pkt_rx_buf + 39)) << 16) |
                      ((uint32_t)(*(pkt_rx_buf + 40)) << 8) | *(pkt_rx_buf + 41);
            connected = 1; break;
        }
    }
    if (!connected) return -2;
    seq += 1; srv_seq += 1;
    send_tcp_seg(ip, sp, 80, seq, srv_seq, 0x10, 0, 0); // ACK
    char req[220]; int rl = 0;
    const char* p1 = "GET / HTTP/1.0\r\nHost: ";
    while (*p1) *(req + rl++) = *p1++;
    for (int i = 0; *(host + i) && rl < 160; i++) *(req + rl++) = *(host + i);
    const char* p2 = "\r\nConnection: close\r\n\r\n";
    while (*p2) *(req + rl++) = *p2++;
    send_tcp_seg(ip, sp, 80, seq, srv_seq, 0x18, (const uint8_t*)req, (uint16_t)rl); // PSH+ACK
    seq += (uint32_t)rl;

    int got = 0;
    for (int t = 0; t < 800000 && got + 1 < max_out; t++) {
        int n = e1000_rx_poll(pkt_rx_buf, 1514);
        if (n > 54 && *(pkt_rx_buf + 23) == 6) {
            uint16_t ihl = (uint16_t)((*(pkt_rx_buf + 14) & 0x0F) * 4);
            uint16_t thl = (uint16_t)((*(pkt_rx_buf + 14 + ihl + 12) >> 4) * 4);
            int hdr = 14 + ihl + thl;
            if (n > hdr) {
                int dlen = n - hdr;
                for (int k = 0; k < dlen && got + 1 < max_out; k++) {
                    char ch = (char)(*(pkt_rx_buf + hdr + k));
                    if (ch >= 32 && ch < 127) *(out_buf + got++) = ch;
                    else if (ch == '\n') *(out_buf + got++) = ' ';
                }
                srv_seq += (uint32_t)dlen;
                send_tcp_seg(ip, sp, 80, seq, srv_seq, 0x10, 0, 0);
            }
            if ((*(pkt_rx_buf + 14 + ihl + 13)) & 0x01) break; // FIN
        }
    }
    *(out_buf + got) = 0;
    return got;
}

void net_set_ipv4(uint8_t a,uint8_t b,uint8_t c,uint8_t d,uint8_t ga,uint8_t gb,uint8_t gc,uint8_t gd) {
    *(my_ip+0)=a; *(my_ip+1)=b; *(my_ip+2)=c; *(my_ip+3)=d;
    *(gw_ip+0)=ga; *(gw_ip+1)=gb; *(gw_ip+2)=gc; *(gw_ip+3)=gd;
    have_gw_mac = 0;
}
int net_dhcp_discover(void) { return resolve_gw_arp(); }
int net_real_ping_gw(void) { return net_real_ping_ip(gw_ip); }
int net_ping_host(const char* host, uint8_t* out_ip) {
    if (!net_dns_resolve(host, out_ip)) return -1;
    return net_real_ping_ip(out_ip) ? 1 : 0;
}

int net_http_get_path(const char* host, const char* path, char* out_buf, int max_out) {
    uint8_t ip_a[4];
    if (!net_dns_resolve(host, ip_a)) return -1;
    uint16_t sp = (uint16_t)(42000 + (ip_id_seq & 1023));
    uint32_t seq = 0x20004000U, srv_seq = 0;
    send_tcp_seg(ip_a, sp, 80, seq, 0, 0x02, 0, 0);
    int connected = 0;
    for (int t = 0; t < 500000; t++) {
        int n = e1000_rx_poll(pkt_rx_buf, 1514);
        if (n >= 54 && *(pkt_rx_buf + 23) == 6 && ((*(pkt_rx_buf + 47)) & 0x12) == 0x12) {
            srv_seq = ((uint32_t)(*(pkt_rx_buf + 38)) << 24) | ((uint32_t)(*(pkt_rx_buf + 39)) << 16) |
                      ((uint32_t)(*(pkt_rx_buf + 40)) << 8) | *(pkt_rx_buf + 41);
            connected = 1; break;
        }
    }
    if (!connected) return -2;
    seq += 1; srv_seq += 1;
    send_tcp_seg(ip_a, sp, 80, seq, srv_seq, 0x10, 0, 0);
    char req_b[256]; int rl = 0;
    const char* p1 = "GET "; while (*p1) *(req_b + rl++) = *p1++;
    if (path && *path) { for (int i = 0; *(path + i) && rl < 96; i++) *(req_b + rl++) = *(path + i); }
    else *(req_b + rl++) = '/';
    const char* p2 = " HTTP/1.0\r\nHost: "; while (*p2) *(req_b + rl++) = *p2++;
    for (int i = 0; *(host + i) && rl < 180; i++) *(req_b + rl++) = *(host + i);
    const char* p3 = "\r\nUser-Agent: HyperBrowse/1.0\r\nConnection: close\r\n\r\n";
    while (*p3 && rl < 245) *(req_b + rl++) = *p3++;
    send_tcp_seg(ip_a, sp, 80, seq, srv_seq, 0x18, (const uint8_t*)req_b, (uint16_t)rl);
    seq += (uint32_t)rl;

    int got = 0;
    for (int t = 0; t < 900000 && got + 1 < max_out; t++) {
        int n = e1000_rx_poll(pkt_rx_buf, 1514);
        if (n > 54 && *(pkt_rx_buf + 23) == 6) {
            uint16_t ihl = (uint16_t)((*(pkt_rx_buf + 14) & 0x0F) * 4);
            uint16_t thl = (uint16_t)((*(pkt_rx_buf + 14 + ihl + 12) >> 4) * 4);
            int hdr = 14 + ihl + thl;
            if (n > hdr) {
                int dlen = n - hdr;
                for (int k = 0; k < dlen && got + 1 < max_out; k++) {
                    char ch = (char)(*(pkt_rx_buf + hdr + k));
                    if (ch >= 32 && ch < 127) *(out_buf + got++) = ch;
                    else if (ch == '\n') *(out_buf + got++) = ' ';
                }
                srv_seq += (uint32_t)dlen;
                send_tcp_seg(ip_a, sp, 80, seq, srv_seq, 0x10, 0, 0);
            }
            if ((*(pkt_rx_buf + 14 + ihl + 13)) & 0x01) break;
        }
    }
    *(out_buf + got) = 0;
    return got;
}

// Real ARP Subnet Probe: broadcasts real ARP WHO-HAS frames and records only IPs that send real ARP IS-AT replies
int net_real_arp_scan(uint8_t* found_ips, uint8_t* found_macs, int max_hosts) {
    if (!net_e1000_init()) return 0;
    int count = 0;
    for (uint8_t host = 1; host <= 16 && count < max_hosts; host++) {
        uint8_t target[4];
        *(target+0)=*(my_ip+0); *(target+1)=*(my_ip+1); *(target+2)=*(my_ip+2); *(target+3)=host;
        mset(pkt_tx_buf, 0, 60);
        for (int i = 0; i < 6; i++) *(pkt_tx_buf + i) = 0xFF;
        mcpy(pkt_tx_buf + 6, mac_b, 6);
        *(pkt_tx_buf + 12) = 0x08; *(pkt_tx_buf + 13) = 0x06;
        *(pkt_tx_buf + 15) = 1; *(pkt_tx_buf + 16) = 0x08;
        *(pkt_tx_buf + 18) = 6; *(pkt_tx_buf + 19) = 4; *(pkt_tx_buf + 21) = 1;
        mcpy(pkt_tx_buf + 22, mac_b, 6); mcpy(pkt_tx_buf + 28, my_ip, 4);
        mcpy(pkt_tx_buf + 38, target, 4);
        e1000_tx(pkt_tx_buf, 60);
        for (int t = 0; t < 45000; t++) {
            int n = e1000_rx_poll(pkt_rx_buf, 1514);
            if (n >= 42 && *(pkt_rx_buf + 12) == 0x08 && *(pkt_rx_buf + 13) == 0x06 && *(pkt_rx_buf + 21) == 2) {
                if (*(pkt_rx_buf+28)==*(target+0) && *(pkt_rx_buf+29)==*(target+1) && *(pkt_rx_buf+30)==*(target+2) && *(pkt_rx_buf+31)==*(target+3)) {
                    mcpy(found_ips + count * 4, pkt_rx_buf + 28, 4);
                    mcpy(found_macs + count * 6, pkt_rx_buf + 22, 6);
                    count++;
                    break;
                }
            }
        }
    }
    return count;
}

// Real TCP SYN Port Scanner: sends real TCP SYN packets and returns bitmask of ports that respond with SYN-ACK
uint16_t net_real_port_scan(const uint8_t* dst_ip) {
    if (!net_e1000_init() || !resolve_gw_arp()) return 0;
    uint16_t ports[6] = {21, 22, 53, 80, 443, 8080};
    uint16_t open_mask = 0;
    for (int i = 0; i < 6; i++) {
        uint16_t dp = *(ports + i);
        uint16_t sp = (uint16_t)(51000 + i);
        send_tcp_seg(dst_ip, sp, dp, 0x30001000U, 0, 0x02, 0, 0);
        for (int t = 0; t < 90000; t++) {
            int n = e1000_rx_poll(pkt_rx_buf, 1514);
            if (n >= 54 && *(pkt_rx_buf + 23) == 6) {
                uint16_t r_sp = ((uint16_t)(*(pkt_rx_buf + 34)) << 8) | *(pkt_rx_buf + 35);
                uint8_t fl = *(pkt_rx_buf + 47);
                if (r_sp == dp && (fl & 0x12) == 0x12) {
                    open_mask |= (uint16_t)(1U << i);
                    send_tcp_seg(dst_ip, sp, dp, 0x30001001U, 0, 0x04, 0, 0); // RST
                    break;
                } else if (r_sp == dp && (fl & 0x04)) {
                    break; // RST = closed
                }
            }
        }
    }
    return open_mask;
}

// Real PCI Hardware Network Controller Scanner (I/O Ports 0xCF8 / 0xCFC)
int net_pci_hw_scan(char* out_buf, int max_len) {
    int p = 0, found = 0;
    for (uint32_t bus = 0; bus < 8; bus++) {
        for (uint32_t dev = 0; dev < 32; dev++) {
            uint32_t addr = 0x80000000U | (bus << 16) | (dev << 11);
            outl(0xCF8, addr);
            uint32_t id = inl(0xCFC);
            if (id == 0xFFFFFFFFU || id == 0) continue;
            outl(0xCF8, addr | 0x08U);
            uint32_t cls = inl(0xCFC);
            if (((cls >> 24) & 0xFFU) == 0x02U) {
                uint16_t vid = (uint16_t)(id & 0xFFFFU);
                const char* nm = (vid == 0x8086U) ? "INTEL-E1000 " : (vid == 0x10ECU) ? "REALTEK-NIC " : (vid == 0x1AF4U) ? "VIRTIO-NET " : "PCI-NIC ";
                while (*nm && p + 1 < max_len) *(out_buf + p++) = *nm++;
                found++;
            }
        }
    }
    if (!found) { const char* no = "NO PCI NIC"; while (*no && p + 1 < max_len) *(out_buf + p++) = *no++; }
    *(out_buf + p) = 0;
    return found;
}
