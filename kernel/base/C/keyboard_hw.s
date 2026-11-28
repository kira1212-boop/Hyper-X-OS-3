[BITS 32]
global asm_kbd_poll_raw
section .text
asm_kbd_poll_raw:
    in al, 0x64
    test al, 1
    jz .none
    test al, 0x20
    jnz .none
    xor eax, eax
    in al, 0x60
    ret
.none:
    mov eax, -1
    ret
