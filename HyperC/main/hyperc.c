#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int bits = 16;
char *vars;

void map_regs(char *s) {
    char *r8[] = {"al","bl","cl","dl"}, *r16[] = {"ax","bx","cx","dx"};
    char *r32[] = {"eax","ebx","ecx","edx"}, *r64[] = {"rax","rbx","rcx","rdx"};
    char **t = (bits <= 8) ? r8 : (bits == 16) ? r16 : (bits == 32) ? r32 : r64;
    for (int i = 0; i < 4; i++) {
        char k[3] = {'R', (char)('0' + i), 0}, *p;
        while ((p = strstr(s, k))) {
            memmove(p + strlen(*(t + i)), p + 2, strlen(p + 2) + 1);
            memcpy(p, *(t + i), strlen(*(t + i)));
        }
    }
}

void parse(const char *file, FILE *out) {
    FILE *f = fopen(file, "r"); if (!f) exit(1);
    char *l = malloc(256), *a = malloc(64), *b = malloc(64);
    int in_asm = 0;
    while (fgets(l, 256, f)) {
        char *c = strstr(l, "//"); if (c) *c = 0;
        char *s = l; while (*s == ' ' || *s == '\t') s++;
        int n = strlen(s);
        while (n > 0 && (*(s+n-1)=='\r' || *(s+n-1)=='\n' || *(s+n-1)==' ' || *(s+n-1)==';')) *(s + --n) = 0;
        if (!*s || strstr(s, "#boot")) continue;
        if (strncmp(s, "asm {", 5) == 0) { in_asm = 1; continue; }
        if (in_asm) { if (*s == '}') in_asm = 0; else fprintf(out, "    %s\n", s); continue; }
        if (sscanf(s, "#include \"%63[^\"]\"", a) == 1) { parse(a, out); continue; }
        if (sscanf(s, "@mode %d", &bits) == 1 || sscanf(s, "#mode %d", &bits) == 1) {
            if (bits >= 16) fprintf(out, "[BITS %d]\n", bits);
            continue;
        }
        if (sscanf(s, "U8 %63s = %63s", a, b) == 2 || sscanf(s, "U1 %63s = %63s", a, b) == 2) {
            sprintf(vars + strlen(vars), "%s: db %s\n", a, b); continue;
        }
        if (sscanf(s, "U16 %63s = %63s", a, b) == 2) { sprintf(vars + strlen(vars), "%s: dw %s\n", a, b); continue; }
        if (sscanf(s, "U32 %63s = %63s", a, b) == 2) { sprintf(vars + strlen(vars), "%s: dd %s\n", a, b); continue; }
        if (sscanf(s, "U64 %63s = %63s", a, b) == 2) { sprintf(vars + strlen(vars), "%s: dq %s\n", a, b); continue; }
        if (strncmp(s, "U0 Main", 7) == 0) { fprintf(out, "_start:\n"); continue; }
        if (sscanf(s, "U0 %63s", a) == 1) { fprintf(out, "%s:\n", a); continue; }
        if (strcmp(s, "loop {}") == 0) { fprintf(out, ".halt:\n    hlt\n    jmp .halt\n"); continue; }
        if (strcmp(s, "}") == 0) { fprintf(out, "    ret\n"); continue; }
        map_regs(s);
        if (sscanf(s, "inb(%63[^,], %63[^)])", a, b) == 2) fprintf(out, "    in %s, %s\n", b, a);
        else if (sscanf(s, "int(%63[^)])", a) == 1) fprintf(out, "    int %s\n", a);
        else if (sscanf(s, "%63s += %63s", a, b) == 2) fprintf(out, "    add %s, %s\n", a, b);
        else if (sscanf(s, "%63s -= %63s", a, b) == 2) fprintf(out, "    sub %s, %s\n", a, b);
        else if (sscanf(s, "%63s = %63s", a, b) == 2) fprintf(out, "    mov %s, %s\n", a, b);
        else fprintf(out, "    %s\n", s);
    }
    free(l); free(a); free(b); fclose(f);
}

int main(int c, char **v) {
    if (c < 3) return 1;
    vars = calloc(1, 8192);
    FILE *f = fopen(*(v + 1), "r"), *o = fopen("bootstrapped/temp.asm", "w");
    char *l = malloc(256), *cmd = malloc(512); int boot = 0;
    while (fgets(l, 256, f)) if (strstr(l, "#boot")) boot = 1;
    fclose(f);
    fprintf(o, "[BITS 16]\n%s\n", boot ? "[ORG 0x7C00]\njmp _start" : "[ORG 0x8000]\ndb 'H','C','D',1\ndw 2, _start-$$\ndd _end-$$, 0");
    parse(*(v + 1), o);
    fprintf(o, "\n%s\n%s\n", vars, boot ? "times 510-($-$$) db 0\ndw 0xAA55" : "_end:");
    fclose(o);
    sprintf(cmd, "nasm -O0 -f bin bootstrapped/temp.asm -o %s", *(v + 2));
    return system(cmd);
}
