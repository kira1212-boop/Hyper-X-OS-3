bits 32
global asm_boot_hyperos_img

section .rodata
hyperos_img:
    incbin "HyperC/bootstrapped/hyperos.img"
hyperos_img_end:

align 16
gdt16:
    dq 0x0000000000000000
    dq 0x00CF9A000000FFFF
    dq 0x00CF92000000FFFF
    dq 0x00009A000000FFFF
    dq 0x000092000000FFFF
gdt16_desc:
    dw $ - gdt16 - 1
    dd gdt16

section .text
asm_boot_hyperos_img:
    cli

    ; 1. Restore standard BIOS 8259 PIC vector offsets (0x08 & 0x70)
    mov al, 0x11
    out 0x20, al
    out 0xA0, al
    mov al, 0x08
    out 0x21, al
    mov al, 0x70
    out 0xA1, al
    mov al, 0x04
    out 0x21, al
    mov al, 0x02
    out 0xA1, al
    mov al, 0x01
    out 0x21, al
    out 0xA1, al
    xor al, al
    out 0x21, al
    out 0xA1, al

    ; 2. Copy Sector 0 of hyperos.img to 0x7C00
    mov esi, hyperos_img
    mov edi, 0x7C00
    mov ecx, 512
    rep movsb

    ; 3. Copy 16-bit Real Mode chainloader stub to 0x0600
    mov esi, rm_boot_stub
    mov edi, 0x0600
    mov ecx, rm_boot_stub_end - rm_boot_stub
    rep movsb

    lgdt [gdt16_desc]
    jmp 0x18:0x0600

bits 16
rm_boot_stub:
    mov ax, 0x20
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov word [0x0500], 0x03FF
    mov dword [0x0502], 0x00000000
    lidt [0x0500]

    mov eax, cr0
    and al, 0xFE
    mov cr0, eax
    jmp 0x0000:(0x0600 + (.real_boot - rm_boot_stub))

.real_boot:
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00

    ; Switch from GRUB VESA framebuffer back to BIOS 80x25 VGA text mode
    mov ax, 0x0003
    int 0x10

    ; Set floppy drive DL=0x00 (matching -fda bootstrapped/hyperos.img) & boot!
    xor dx, dx
    sti
    jmp 0x0000:0x7C00
rm_boot_stub_end:
