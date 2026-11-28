bits 32
global asm_ps2_inb
global asm_ps2_outb
asm_ps2_inb:
    mov dx, [esp+4]
    xor eax, eax
    in al, dx
    ret
asm_ps2_outb:
    mov dx, [esp+4]
    mov al, [esp+8]
    out dx, al
    ret
