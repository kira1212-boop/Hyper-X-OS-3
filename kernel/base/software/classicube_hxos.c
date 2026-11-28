#define CC_NO_UPDATER
#define CC_NO_DYNLIB
#define CC_NO_THREADING
#define CC_NO_ENCRYPTION
#define CC_NO_CRASHHANDLER
#define CC_NO_OPEN
#define CC_NO_FILESYSTEM
#define OVERRIDE_MEM_FUNCTIONS

void* memset(void*,int,unsigned long); void* memcpy(void*,const void*,unsigned long); void* memmove(void*,const void*,unsigned long); int memcmp(const void*,const void*,unsigned long);
#include "Core.h"
#include "Stream.h"
#include "ExtMath.h"
#include "Funcs.h"
#include "Window.h"
#include "Utils.h"
#include "Errors.h"
#include "Options.h"
#include "Input.h"
#include "Event.h"
#include "Bitmap.h"
#include "Game.h"
#include "TexturePack.h"
#include "../third_party/tinyalloc/tinyalloc.c"

const char* Platform_AppNameSuffix = " HXOS";
cc_bool Platform_ReadonlyFilesystem = true;
cc_uint8 Platform_Flags = PLAT_FLAG_SINGLE_PROCESS | PLAT_FLAG_APP_EXIT;
static cc_bool ParseIPv4(const cc_string* i,int p,cc_sockaddr* d){(void)i;(void)p;(void)d;return false;}
static cc_bool ParseIPv6(const char* i,int p,cc_sockaddr* d){(void)i;(void)p;(void)d;return false;}
static cc_result ParseHost(const char* h,int p,cc_sockaddr* a,int* n){(void)h;(void)p;(void)a;*n=0;return 1;}
#define Thread_Run Thread_Run_Stub
#include "_PlatformBase.h"
#undef Thread_Run
#include "main_impl.h"

static cc_uint8 cc_heap[6 * 1024 * 1024];
static BitmapCol cc_vram[320 * 200];
static cc_uint64 cc_ticks = 0;
static int cc_started = 0;

void* Mem_TryAlloc(cc_uint32 n, cc_uint32 s) { cc_uint32 z = CalcMemSize(n, s); return z ? ta_alloc(z) : 0; }
void* Mem_TryAllocCleared(cc_uint32 n, cc_uint32 s) { cc_uint32 z = CalcMemSize(n, s); void* p = z ? ta_alloc(z) : 0; if (p) Mem_Set(p, 0, z); return p; }
void* Mem_TryRealloc(void* m, cc_uint32 n, cc_uint32 s) { (void)m; (void)n; (void)s; return 0; }
void Mem_Free(void* m) { if (m) ta_free(m); }

void Platform_Log(const char* m, int l) { (void)m; (void)l; }
TimeMS DateTime_CurrentUTC(void) { return 0; }
void DateTime_CurrentLocal(struct cc_datetime* t) { Mem_Set(t, 0, sizeof(*t)); }
cc_uint64 Stopwatch_ElapsedMicroseconds(cc_uint64 b, cc_uint64 e) { return e > b ? (e - b) * 1000ULL : 0; }
cc_uint64 Stopwatch_Measure(void) { return ++cc_ticks; }
void Thread_Sleep(cc_uint32 ms) { cc_ticks += ms; }
void Thread_Run(void** h, Thread_StartFunc f, int s, const char* n) { (void)h;(void)s;(void)n; (void)f; }
void Platform_Init(void) { ta_init(cc_heap, cc_heap + sizeof(cc_heap), 512, 16, 4); }
void Platform_Free(void) { }
cc_bool Platform_DescribeError(cc_result r, cc_string* d) { (void)r; (void)d; return false; }
cc_result Process_StartGame2(const cc_string* a, int n) { (void)a; (void)n; return 0; }
int Platform_GetCommandLineArgs(int a, STRING_REF char** v, cc_string* r) { (void)a; (void)v; (void)r; return 0; }
cc_result Platform_SetDefaultCurrentDirectory(void) { return 0; }
void Process_Exit(cc_result c) { (void)c; Game_Running = false; }
void CPU_FlushDataCache(void* s, int l) { (void)s; (void)l; }

void* music_ctx;
void Audio_FreeChunks(void* c,int n){(void)c;(void)n;} void Audio_AllocChunks(cc_uint32 s,void* c,int n){(void)s;(void)c;(void)n;}
void Audio_Warn(cc_result r,const char* a){(void)r;(void)a;} void AudioPool_Close(void){} void AudioPool_Play(void* s){(void)s;}
cc_result StreamContext_Enqueue(void* c,void* b){(void)c;(void)b;return 1;} cc_result StreamContext_SetFormat(void* c,int ch,int sr,int b){(void)c;(void)ch;(void)sr;(void)b;return 1;}
cc_result StreamContext_Play(void* c){(void)c;return 1;} cc_result StreamContext_Update(void* c,void* f){(void)c;(void)f;return 1;}
void Audio_SetVolume(void* c,int v){(void)c;(void)v;} void Audio_Close(void* c){(void)c;} cc_result Audio_Init(void* c,int n){(void)c;(void)n;return 1;}
cc_bool AudioBackend_Init(void){return false;} void AudioBackend_Free(void){} void AudioBackend_Tick(void){} void AudioBackend_LoadSounds(void){}

const cc_result ReturnCode_SocketInProgess=1, ReturnCode_SocketWouldBlock=2, ReturnCode_SocketDropped=3;
cc_bool SockAddr_ToString(const cc_sockaddr* a,cc_string* d){(void)a;(void)d;return false;}
cc_result Socket_Create(cc_socket* s,cc_sockaddr* a){(void)s;(void)a;return 1;}
cc_result Socket_SetNonBlocking(cc_socket s,cc_bool n){(void)s;(void)n;return 1;}
void Socket_Close(cc_socket s){(void)s;}
cc_result Socket_Connect(cc_socket s,const void* a,int l){(void)s;(void)a;(void)l;return 1;}
cc_result Socket_Read(cc_socket s,cc_uint8* d,cc_uint32 c,cc_uint32* m){(void)s;(void)d;(void)c;*m=0;return 1;}
cc_result Socket_Write(cc_socket s,const cc_uint8* d,cc_uint32 c,cc_uint32* m){(void)s;(void)d;(void)c;*m=0;return 1;}
cc_result Socket_Poll(cc_socket s,int t,int md,cc_bool* ok){(void)s;(void)t;(void)md;*ok=false;return 1;}
void CPU_InvalidateDataCache(void* s, int l) { (void)s; (void)l; }

struct _DisplayData DisplayInfo;
struct cc_window WindowInfo;
void Window_PreInit(void) { DisplayInfo.CursorVisible = true; }
void Window_Init(void) {
    Input.Sources = INPUT_SOURCE_NORMAL;
    DisplayInfo.Width = 320; DisplayInfo.Height = 200; DisplayInfo.Depth = 4;
    DisplayInfo.ScaleX = 0.5f; DisplayInfo.ScaleY = 0.5f;
    Window_Main.Width = 320; Window_Main.Height = 200;
    Window_Main.Focused = true; Window_Main.Exists = true;
    Window_Main.UIScaleX = DEFAULT_UI_SCALE_X; Window_Main.UIScaleY = DEFAULT_UI_SCALE_Y;
}
void Window_Free(void) { }
void Window_Create2D(int w, int h) { (void)w; (void)h; }
void Window_Create3D(int w, int h) { (void)w; (void)h; }
void Window_Destroy(void) { }
void Window_SetTitle(const cc_string* t) { (void)t; }
void Clipboard_GetText(cc_string* v) { (void)v; }
void Clipboard_SetText(const cc_string* v) { (void)v; }
int Window_GetWindowState(void) { return WINDOW_STATE_NORMAL; }
cc_result Window_EnterFullscreen(void) { return 0; }
cc_result Window_ExitFullscreen(void) { return 0; }
int Window_IsObscured(void) { return 0; }
void Window_Show(void) { }
void Window_SetSize(int w, int h) { (void)w; (void)h; }
void Window_RequestClose(void) { Window_Main.Exists = false; }
void Window_ProcessEvents(float d) { (void)d; }
void Cursor_SetPosition(int x, int y) { (void)x; (void)y; }
void Window_EnableRawMouse(void) { Input.RawMode = true; }
void Window_DisableRawMouse(void) { Input.RawMode = false; }
void Window_UpdateRawMouse(void) { }
void Gamepads_PreInit(void) { }
void Gamepads_Init(void) { }
void Gamepads_Process(float d) { (void)d; }
void Window_AllocFramebuffer(struct Bitmap* b, int w, int h) { b->scan0 = cc_vram; b->width = w; b->height = h; }
void Window_DrawFramebuffer(Rect2D r, struct Bitmap* b) { (void)r; (void)b; }
void Window_FreeFramebuffer(struct Bitmap* b) { (void)b; }
void OnscreenKeyboard_Open(struct OpenKeyboardArgs* a) { (void)a; }
void OnscreenKeyboard_SetText(const cc_string* t) { (void)t; }
void OnscreenKeyboard_Close(void) { }
void Window_ShowDialog(const char* t, const char* m) { (void)t; (void)m; }
cc_result Window_OpenFileDialog(const struct OpenFileDialogArgs* a) { (void)a; return ERR_NOT_SUPPORTED; }
cc_result Window_SaveFileDialog(const struct SaveFileDialogArgs* a) { (void)a; return ERR_NOT_SUPPORTED; }


static void cc_build_real_textures(void) {
    BitmapCol* px = (BitmapCol*)Mem_TryAlloc(256 * 128, sizeof(BitmapCol));
    if (!px) return;
    for (int id = 0; id < 128; id++) {
        int tx = (id & 15) * 16, ty = (id >> 4) * 16;
        for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) {
            uint32_t h = (uint32_t)((x * 73856093u) ^ (y * 19349663u) ^ (id * 83492791u));
            int n = (int)((h >> 8) & 31) - 16;
            int r = 128, g = 128, b = 128, a = 255;
            if (id == 0) { r = 86 + n; g = 168 + n; b = 58 + n/2; } // Grass Top
            else if (id == 1) { int s = ((y & 3) == 0 && ((x + (y >> 2) * 3) & 7) == 0) ? -22 : n; r = 128 + s; g = 128 + s; b = 128 + s; } // Stone
            else if (id == 2) { r = 134 + n; g = 96 + n; b = 67 + n/2; } // Dirt
            else if (id == 3) { // Grass Side
                int edge = 3 + ((x * 5 + 3) & 3);
                if (y < edge) { r = 82 + n; g = 162 + n; b = 54 + n/2; }
                else { r = 134 + n; g = 96 + n; b = 67 + n/2; }
            }
            else if (id == 4) { int p = ((y & 3) == 0 || ((x + (y >> 2) * 5) & 15) == 0) ? -28 : (n / 2); r = 168 + p; g = 132 + p; b = 78 + p; } // Wood Planks
            else if (id == 7) { int br = ((y & 3) == 3 || (((x + ((y >> 2) & 1) * 4) & 7) == 7)) ? 65 : 0; r = br ? 195 : (164 + n); g = br ? 190 : (76 + n/2); b = br ? 185 : (64 + n/2); } // Bricks
            else if (id == 12) { r = 218 + n/2; g = 208 + n/2; b = 152 + n/2; } // Sand
            else if (id == 13) { int g2 = ((h >> 13) & 31) - 16; r = 132 + g2; g = 126 + g2; b = 124 + g2; } // Gravel
            else if (id == 14) { int wv = (((x + y) & 3) == 0) ? 24 : 0; r = 42; g = 108 + wv; b = 218 + n/2; a = 210; } // Water
            else if (id == 16) { int c2 = ((x ^ y) & 3) == 0 ? -26 : n; r = 132 + c2; g = 132 + c2; b = 132 + c2; } // Cobblestone
            else if (id == 17) { r = 58 + n; g = 58 + n; b = 58 + n; } // Bedrock
            else if (id == 20) { int bk = ((x & 3) == 0) ? -22 : (n / 2); r = 104 + bk; g = 82 + bk; b = 52 + bk; } // Log Side
            else if (id == 21) { int rn = ((x - 8)*(x - 8) + (y - 8)*(y - 8)) & 4 ? -18 : 10; r = 165 + rn; g = 132 + rn; b = 82 + rn; } // Log Top
            else if (id == 22) { r = 56 + n; g = 138 + n; b = 44 + n/2; } // Leaves
            else if (id == 24) { int sh = (x == 0 || y == 0 || x == 15 || y == 15 || (x + y == 6)) ? 235 : 0; r = sh; g = sh ? 248 : 0; b = sh ? 255 : 0; a = sh ? 230 : 36; } // Glass
            else if (id == 30) { int lv = (((x * 3 + y) & 7) < 3) ? 40 : 0; r = 235; g = 92 + lv + n; b = 24; } // Lava
            else if (id == 32 || id == 33 || id == 34) { // Ores
                int ore = ((x > 3 && x < 12 && y > 3 && y < 12 && ((h >> 4) & 3) == 0));
                r = ore ? (id == 32 ? 238 : (id == 33 ? 216 : 45)) : (128 + n);
                g = ore ? (id == 32 ? 204 : (id == 33 ? 175 : 45)) : (128 + n);
                b = ore ? (id == 32 ? 56 : (id == 33 ? 148 : 48)) : (128 + n);
            }
            else if (id == 40) { r = 242 + n/2; g = 205 + n/2; b = 58 + n/2; } // Gold Block
            else if (id >= 64 && id < 80) { // Colored Wool
                static const uint8_t wc[16][3] = {{235,235,235},{228,125,45},{190,75,200},{105,155,225},{235,215,55},{110,205,60},{235,145,175},{75,75,75},{165,165,165},{55,145,165},{135,65,185},{55,75,185},{115,75,45},{65,115,50},{185,55,55},{38,38,38}};
                int ci = id & 15; r = wc[ci][0] + n/2; g = wc[ci][1] + n/2; b = wc[ci][2] + n/2;
            }
            else { r = 118 + n; g = 148 + n; b = 112 + n; }
            if (r < 0) r = 0; if (r > 255) r = 255;
            if (g < 0) g = 0; if (g > 255) g = 255;
            if (b < 0) b = 0; if (b > 255) b = 255;
            px[(ty + y) * 256 + (tx + x)] = BitmapCol_Make(r, g, b, a);
        }
    }
    struct Bitmap bmp;
    bmp.scan0 = px; bmp.width = 256; bmp.height = 128;
    Atlas_TryChange(&bmp);
}

static int cc_held_key = 0, cc_held_ttl = 0;
void classicube_on_key(char c) {
    if (cc_held_key) { Input_SetReleased(cc_held_key); cc_held_key = 0; }
    int k = (c == ' ') ? CCKEY_SPACE : ((c >= 'a' && c <= 'z') ? (c - 32) : c);
    if (k > 0 && k < 128) {
        Input_SetPressed(k);
        cc_held_key = k;
        cc_held_ttl = 3;
    }
    if (c >= 32 && c < 127) Event_RaiseInt(&InputEvents.Press, (cc_unichar)c);
}

static int32_t cc_last_w = 320, cc_last_h = 200, cc_pmx = -1, cc_pmy = -1;
void classicube_on_mouse(int32_t dx, int32_t dy, uint8_t btn) {
    if (dx || dy) Event_RaiseRawMove(&PointerEvents.RawMoved, dx * 2, dy * 2);
    Input_Set(CCMOUSE_L, (btn & 1) != 0);
    Input_Set(CCMOUSE_R, (btn & 2) != 0);
}
void classicube_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    int32_t dw = cc_last_w > 8 ? cc_last_w : 320, dh = cc_last_h > 8 ? cc_last_h : 200;
    int mx = ((cx - (wx + 4)) * 320) / dw, my = ((cy - (wy + 27)) * 200) / dh;
    if (mx < 0) mx = 0; if (mx > 319) mx = 319;
    if (my < 0) my = 0; if (my > 199) my = 199;
    if (cc_pmx >= 0) Event_RaiseRawMove(&PointerEvents.RawMoved, (mx - cc_pmx) * 2, (my - cc_pmy) * 2);
    cc_pmx = mx; cc_pmy = my;
    Pointer_SetPosition(0, mx, my);
    
}

void classicube_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    int32_t dw = ww - 8, dh = wh - 31;
    if (dw < 64) dw = 64; if (dh < 64) dh = 64;
    cc_last_w = dw; cc_last_h = dh;
    if (!cc_started) { cc_started = 1; SetupProgram(0, 0); Game_Setup(); cc_build_real_textures(); }
    if (cc_held_ttl > 0 && --cc_held_ttl == 0 && cc_held_key) {
        Input_SetReleased(cc_held_key);
        cc_held_key = 0;
    }
    cc_ticks += 33;
    if (Window_Main.Exists && Game_Running) Game_RenderFrame();
    uint32_t step_x = (320u << 16) / (uint32_t)dw;
    uint32_t step_y = (200u << 16) / (uint32_t)dh;
    uint32_t sy_fp = 0;
    for (int32_t dy = 0; dy < dh; dy++, sy_fp += step_y) {
        int32_t py = wy + 27 + dy;
        if (py < 0 || (uint32_t)py >= mh) continue;
        const BitmapCol* row = cc_vram + (sy_fp >> 16) * 320;
        uint32_t* dst = fb + py * st + wx + 4;
        uint32_t sx_fp = 0;
        for (int32_t dx = 0; dx < dw; dx++, sx_fp += step_x) {
            int32_t px = wx + 4 + dx;
            if (px >= 0 && (uint32_t)px < mw) dst[dx] = (uint32_t)row[sx_fp >> 16];
        }
    }
    int32_t cxm = wx + 4 + dw / 2, cym = wy + 27 + dh / 2;
    for (int i = -5; i <= 5; i++) {
        if (cxm + i >= 0 && (uint32_t)(cxm + i) < mw && cym >= 0 && (uint32_t)cym < mh) fb[cym * st + cxm + i] = 0x00FFFFFF;
        if (cxm >= 0 && (uint32_t)cxm < mw && cym + i >= 0 && (uint32_t)(cym + i) < mh) fb[(cym + i) * st + cxm] = 0x00FFFFFF;
    }
}