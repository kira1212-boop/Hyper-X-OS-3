@mode 32

U0 Main {
    asm {
        jmp _mb_entry
        align 4
        dd 0x1BADB002              ; Multiboot1 Magic
        dd 0x00000003              ; Flags (Align modules + Memory info)
        dd -(0x1BADB002 + 0x00000003) ; Checksum

    _mb_entry:
        cli
        mov esp, 0x90000

        ; Print "HX-MB" in Light Cyan (0x0B) directly to VGA linear memory (0xB8000)
        mov dword [0xB8000], 0x0B580B48
        mov dword [0xB8004], 0x0B4D0B2D
        mov word  [0xB8008], 0x0B42

    .halt:
        hlt
        jmp .halt
    }
}
