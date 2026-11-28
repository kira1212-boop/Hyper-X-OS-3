U0 CheckHotkey {
    // BIOS Shift Flag check (AL bits: 0x08=Alt, 0x04=Ctrl, 0x01/0x02=Shift)
    mov ah, 0x02;
    int 0x16;
    and al, 0x0D;
    cmp al, 0x0D;
    jne .no_hk;
    // Check if 'C' or 'c' is in keyboard buffer
    mov ah, 0x01;
    int 0x16;
    jz .no_hk;
    cmp al, 'c';
    je .trigger;
    cmp al, 'C';
    je .trigger;
    jmp .no_hk;
.trigger:
    xor ah, ah;
    int 0x16;
    call RetroInit;
    mov si, hk_msg;
    call PrintStr;
.no_hk:
}

U0 LoadAsmApp {
    // Load Sector 6 from disk into 0x9600
    mov ah, 0x02;
    mov al, 0x02;
    mov ch, 0x00;
    mov cl, 10;
    mov dh, 0x00;
    xor bx, bx;
    mov es, bx;
    mov bx, 0x9600;
    int 0x13;

    // Verify 6-byte Signature: "HXASM\x02"
    cmp dword [0x9600], 0x53415848; // "HXAS"
    jne .bad_sig;
    cmp word [0x9604], 0x024D;      // "M\x02"
    jne .bad_sig;

    mov si, load_ok;
    call PrintStr;
    // Jump to payload right after 6-byte signature (0x9606)
    call 0x9606;
    ret;

.bad_sig:
    mov si, sig_err;
    call PrintStr;
}
