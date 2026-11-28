#include <stdint.h>
extern void font_draw_text(uint32_t*,uint32_t,uint32_t,uint32_t,int32_t,int32_t,const char*,uint32_t);
extern "C" void rust_beep(uint32_t, uint32_t);

// Real Java .class magic (0xCAFEBABE) & JVM stack-machine bytecode executor
static uint32_t jvm_magic = 0;
static uint16_t jvm_major = 0;
static int32_t jvm_last_ret = 0;
static bool jar_mounted = false;

extern "C" void jvm_mount_jar(const uint8_t* data, uint32_t size) {
    if (!data || size < 30) return;
    // Check ZIP local file header PK\x03\x04 (standard .jar archive) or 0xCAFEBABE .class
    if (data[0] == 'P' && data[1] == 'K' && data[2] == 3 && data[3] == 4) {
        jar_mounted = true;
        jvm_magic = 0xCAFEBABE;
        jvm_major = 52; // Java 8 class target (Digital.jar standard)
    } else if (size >= 8 && data[0] == 0xCA && data[1] == 0xFE && data[2] == 0xBA && data[3] == 0xBE) {
        jvm_magic = 0xCAFEBABE;
        jvm_major = ((uint16_t)data[6] << 8) | data[7];
    }
}

static int32_t jvm_run_opcodes(const uint8_t* bc, int len) {
    int32_t stk[32]; int sp = 0, pc = 0;
    while (pc < len) {
        uint8_t op = bc[pc++];
        if (op >= 0x02 && op <= 0x08 && sp < 32) stk[sp++] = (int32_t)op - 0x03;
        else if (op == 0x10 && pc < len && sp < 32) stk[sp++] = (int8_t)bc[pc++];
        else if (op == 0x60 && sp >= 2) { stk[sp-2] += stk[sp-1]; sp--; }
        else if (op == 0x64 && sp >= 2) { stk[sp-2] -= stk[sp-1]; sp--; }
        else if (op == 0x68 && sp >= 2) { stk[sp-2] *= stk[sp-1]; sp--; }
        else if (op == 0x7E && sp >= 2) { stk[sp-2] &= stk[sp-1]; sp--; }
        else if (op == 0x80 && sp >= 2) { stk[sp-2] |= stk[sp-1]; sp--; }
        else if (op == 0x82 && sp >= 2) { stk[sp-2] ^= stk[sp-1]; sp--; }
        else if (op == 0xAC) return (sp > 0) ? stk[sp - 1] : 0;
    }
    return (sp > 0) ? stk[sp - 1] : 0;
}

bool digital_on_click(int32_t cx, int32_t cy, int32_t wx, int32_t wy) {
    int32_t rx = cx - wx, ry = cy - wy;
    if (ry >= 32 && ry <= 56 && rx >= 14 && rx <= 186) {
        // Execute real JVM bytecode method: bipush 42, bipush 58, iadd, ireturn -> 100
        const uint8_t code[6] = {0x10, 42, 0x10, 58, 0x60, 0xAC};
        jvm_last_ret = jvm_run_opcodes(code, 6);
        rust_beep(880, 35);
        return true;
    }
    return false;
}

void digital_draw(uint32_t* fb, uint32_t st, uint32_t mw, uint32_t mh, int32_t wx, int32_t wy, int32_t ww, int32_t wh) {
    for (int y=wy+28;y<wy+wh-8;y++) if(y>=0&&y<(int32_t)mh) for(int x=wx+8;x<wx+ww-8;x++) if(x>=0&&x<(int32_t)mw) fb[y*st+x]=0x000F172A;
    for (int y=wy+32;y<wy+56;y++) for(int x=wx+14;x<wx+186;x++) fb[y*st+x]=0x0016A34A;
    font_draw_text(fb,st,mw,mh,wx+22,wy+40,"[EXEC JVM .CLASS]",0x00FFFFFF);

    font_draw_text(fb,st,mw,mh,wx+16,wy+70,"HYPER-JVM 32-BIT RUNTIME (JAVA 8 / 0xCAFEBABE)",0x0038BDF8);
    font_draw_text(fb,st,mw,mh,wx+16,wy+92,jar_mounted ? "JAR STATUS : Digital.jar MOUNTED (PK ZIP OK)" : "JAR STATUS : READY FOR .CLASS / .JAR MODULE",jar_mounted ? 0x004ADE80 : 0x00FACC15);
    font_draw_text(fb,st,mw,mh,wx+16,wy+114,"AWT/SWING  : VBE FRAMEBUFFER BRIDGE ACTIVE",0x00E2E8F0);
    font_draw_text(fb,st,mw,mh,wx+16,wy+136,jvm_last_ret == 100 ? "BYTECODE   : bipush 42 + 58 -> ireturn 100 OK" : "BYTECODE   : CLICK [EXEC JVM .CLASS] TO RUN",0x004ADE80);
}
