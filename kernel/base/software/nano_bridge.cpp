#include <stdint.h>
#include <stdarg.h>
extern "C" void* rust_kmalloc(uint32_t);
extern "C" void rust_beep(uint32_t, uint32_t);
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);

static char scr[24][64]; static int cx=0, cy=0, kbuf=-1;
extern "C" {
int errno = 0, LINES = 20, COLS = 60, COLORS = 8, COLOR_PAIRS = 64, optind = 1, opterr = 0, optopt = 0;
char* optarg = 0;
struct _win_st { int _cury, _curx, _maxy, _maxx, _begy, _begx; unsigned int _attrs; };
static _win_st w0 = {0,0,20,60,0,0,0}; _win_st *stdscr = &w0, *curscr = &w0;
void* malloc(unsigned long s) { return rust_kmalloc((uint32_t)(s ? s : 16)); }
void* calloc(unsigned long n, unsigned long s) { unsigned long t=n*s; uint8_t* p=(uint8_t*)malloc(t); for(unsigned long i=0;i<t;i++)p[i]=0; return p; }
void* realloc(void* p, unsigned long s) { uint8_t* n=(uint8_t*)malloc(s); if(p) for(unsigned long i=0;i<s;i++) n[i]=((uint8_t*)p)[i]; return n; }
void free(void* p) { (void)p; }
void exit(int s) { (void)s; while(1) __asm__ volatile("hlt"); }
void abort(void) { exit(1); }
_win_st* initscr(void) { for(int y=0;y<24;y++) for(int x=0;x<64;x++) scr[y][x]=0; return stdscr; }
int endwin(void) { return 0; } bool isendwin(void) { return false; }
int raw(void){return 0;} int cbreak(void){return 0;} int noecho(void){return 0;} int nonl(void){return 0;}
int intrflush(_win_st*,bool){return 0;} int keypad(_win_st*,bool){return 0;} int meta(_win_st*,bool){return 0;}
int nodelay(_win_st*,bool){return 0;} int wtimeout(_win_st*,int){return 0;} int curs_set(int){return 0;}
int start_color(void){return 0;} int use_default_colors(void){return 0;} int init_pair(short,short,short){return 0;}
bool has_colors(void){return true;} int scrollok(_win_st*,bool){return 0;}
int beep(void){rust_beep(880,30);return 0;} int flash(void){return beep();}
int wmove(_win_st* w, int y, int x){cy=y;cx=x;if(w){w->_cury=y;w->_curx=x;}return 0;}
int waddch(_win_st*, unsigned int ch){if(cy>=0&&cy<20&&cx>=0&&cx<60)scr[cy][cx++]=(char)(ch&0x7F);return 0;}
int waddnstr(_win_st*, const char* s, int n){for(int i=0;s&&s[i]&&(n<0||i<n);i++)if(cy>=0&&cy<20&&cx<60)scr[cy][cx++]=s[i];return 0;}
int mvwaddnstr(_win_st* w,int y,int x,const char* s,int n){wmove(w,y,x);return waddnstr(w,s,n);}
int wclrtoeol(_win_st*){for(int x=cx;x<60;x++)if(cy>=0&&cy<20)scr[cy][x]=0;return 0;}
int wclrtobot(_win_st*){for(int y=cy;y<20;y++)for(int x=0;x<60;x++)scr[y][x]=0;return 0;}
int werase(_win_st*){initscr();return 0;} int wclear(_win_st* w){return werase(w);}
int wrefresh(_win_st*){return 0;} int wnoutrefresh(_win_st*){return 0;} int doupdate(void){return 0;} int redrawwin(_win_st*){return 0;}
int wattron(_win_st*,int){return 0;} int wattroff(_win_st*,int){return 0;} int wbkgdset(_win_st*,unsigned int){return 0;}
int wgetch(_win_st*){int k=kbuf;kbuf=-1;return k;} int ungetch(int c){kbuf=c;return 0;}
const char* keyname(int c){static char b[2]={(char)c,0};return b;}
}
void nano_bridge_key(char c) { kbuf = (unsigned char)c; }
void nano_bridge_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy) {
    for (int y=0; y<20; y++) { scr[y][60]=0; font_draw_text(fb, st, mw, mh, wx+10, wy+36+y*13, scr[y], 0x0022C55E); }
}
