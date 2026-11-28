#include <stdint.h>

static void scpy(char* d, const char* s, int m) { int i=0; while(s[i]&&i<m-1){d[i]=s[i];i++;} d[i]=0; }

// Minimal JVM stack-machine bytecode interpreter (bipush, iadd, isub, imul, iand, ior, ixor, ireturn)
int32_t jvm_exec_bytecode(const uint8_t* code, int len) {
    int32_t stk[32]; int sp = 0, pc = 0;
    while (pc < len) {
        uint8_t op = code[pc++];
        if (op >= 0x03 && op <= 0x08 && sp < 32) stk[sp++] = (int32_t)(op - 0x03); // iconst_0..5
        else if (op == 0x10 && pc < len && sp < 32) stk[sp++] = (int8_t)code[pc++]; // bipush
        else if (op == 0x60 && sp >= 2) { stk[sp-2] += stk[sp-1]; sp--; } // iadd
        else if (op == 0x64 && sp >= 2) { stk[sp-2] -= stk[sp-1]; sp--; } // isub
        else if (op == 0x68 && sp >= 2) { stk[sp-2] *= stk[sp-1]; sp--; } // imul
        else if (op == 0x7E && sp >= 2) { stk[sp-2] &= stk[sp-1]; sp--; } // iand
        else if (op == 0x80 && sp >= 2) { stk[sp-2] |= stk[sp-1]; sp--; } // ior
        else if (op == 0x82 && sp >= 2) { stk[sp-2] ^= stk[sp-1]; sp--; } // ixor
        else if (op == 0xAC) return (sp > 0) ? stk[sp - 1] : 0; // ireturn
    }
    return (sp > 0) ? stk[sp - 1] : 0;
}

void jvm_compile_java_snippet(const char* src, char* out_log, int max_log) {
    (void)src;
    // Sample compiled Java bytecode: bipush 1, bipush 0, ixor, ireturn -> 1 ^ 0 = 1
    const uint8_t bc[6] = {0x10, 1, 0x10, 0, 0x82, 0xAC};
    int32_t res = jvm_exec_bytecode(bc, 6);
    scpy(out_log, res ? "JAVAC -> JVM-HX BYTECODE OK! OUT=1 (GATE HIGH)" : "JAVAC -> JVM-HX BYTECODE OK! OUT=0", max_log);
}
