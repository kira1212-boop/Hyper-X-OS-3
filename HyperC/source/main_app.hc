U0 Main {
    asm {
        mov ax, 0xA000
        mov es, ax
        xor di, di
        mov cx, 64000
        mov al, 0x01
        rep stosb

        mov di, 16040
        mov cx, 240
        mov al, 0x0B
        rep stosb

    .app_loop:
        mov ah, 0x02
        int 0x16
        and al, 0x0D
        cmp al, 0x0D
        je .exit_app

        mov ah, 0x01
        int 0x16
        jz .app_loop
        xor ah, ah
        int 0x16
        cmp al, 27
        je .exit_app
        jmp .app_loop

    .exit_app:
    }
}
