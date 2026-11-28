[BITS 16]
[ORG 0x8000]
db 'H','C','D',1
dw 2, _start-$$
dd _end-$$, 0
RetroInit:
    mov ax, 0x0003
    int 0x10
    mov ax, 0x0600
    mov bh, 0x1F
    xor cx, cx
    mov dx, 0x184F
    int 0x10
    mov ah, 0x02
    xor bh, bh
    xor dx, dx
    int 0x10
    ret
PutChar:
    mov ah, 0x0E
    mov bl, 0x1E
    int 0x10
    ret
PrintStr:
    .next:
    lodsb
    cmp al, 0
    je .done
    mov ah, 0x0E
    mov bl, 0x1B
    int 0x10
    jmp .next
    .done:
    ret
ReadLine:
    mov di, 0x8E00
    xor cx, cx
    .rk:
    xor ah, ah
    int 0x16
    cmp al, 13
    je .done
    cmp al, 8
    je .bk
    cmp cx, 30
    jge .rk
    stosb
    inc cx
    call PutChar
    jmp .rk
    .bk:
    cmp cx, 0
    je .rk
    dec di
    dec cx
    mov al, 8
    call PutChar
    mov al, 32
    call PutChar
    mov al, 8
    call PutChar
    jmp .rk
    .done:
    mov byte [di], 0
    mov si, nl
    call PrintStr
    ret
MakeDir:
    mov si, 0x8E06
    mov di, [dir_cnt]
    shl di, 4
    add di, 0x9300
    mov cx, 15
    .cp:
    lodsb
    stosb
    cmp al, 0
    je .done
    loop .cp
    .done:
    mov byte [di], 0
    inc word [dir_cnt]
    mov si, dir_ok
    call PrintStr
    ret
IntoDir:
    mov si, 0x8E05
    mov di, cur_dir
    mov cx, 15
    .cp:
    lodsb
    stosb
    cmp al, 0
    je .done
    loop .cp
    .done:
    mov byte [di], 0
    ret
OutDir:
    mov byte [cur_dir], 0
    ret
ShowTree:
    mov si, tree_hdr
    call PrintStr
    mov si, 0x9300
    mov cx, [dir_cnt]
    cmp cx, 0
    je .files
    .d_lp:
    push cx
    push si
    mov si, tree_br
    call PrintStr
    pop si
    push si
    call PrintStr
    mov si, sl_nl
    call PrintStr
    pop si
    add si, 16
    pop cx
    loop .d_lp
    .files:
    mov si, 0x9200
    mov cx, [file_cnt]
    cmp cx, 0
    je .done
    .f_lp:
    push cx
    push si
    mov si, tree_br
    call PrintStr
    pop si
    push si
    call PrintStr
    mov si, nl
    call PrintStr
    pop si
    add si, 16
    pop cx
    loop .f_lp
    .done:
    ret
EmitHyperC:
    inc si
    .slp:
    lodsb
    cmp al, '"'
    je .done
    cmp al, 0
    je .done
    mov byte [di], 0xB8
    inc di
    mov [di], al
    inc di
    mov byte [di], 0x0E
    inc di
    mov word [di], 0x10CD
    add di, 2
    jmp .slp
    .done:
    ret
HcEditCompile:
    mov si, 0x8E0A
    mov di, [file_cnt]
    shl di, 4
    add di, 0x9200
    mov cx, 15
    .cp:
    lodsb
    stosb
    cmp al, 0
    je .end_cp
    loop .cp
    .end_cp:
    mov byte [di], 0
    inc word [file_cnt]
    call RetroInit
    mov si, ed_hdr
    call PrintStr
    mov dword [0x9500], 0x01444348
    mov word [0x9504], 0x0002
    mov word [0x9506], 0x0010
    mov di, 0x9510
    .line_lp:
    mov si, ed_ln
    call PrintStr
    push di
    call ReadLine
    pop di
    mov si, 0x8E00
    cmp word [si], 0x7572
    jne .jit_line
    cmp byte [si+2], 'n'
    je .compile_done
    .jit_line:
    cmp byte [si], '"'
    jne .line_lp
    inc si
    .s_lp:
    lodsb
    cmp al, '"'
    je .line_lp
    cmp al, 0
    je .line_lp
    mov byte [di], 0xB8
    inc di
    mov [di], al
    inc di
    mov byte [di], 0x0E
    inc di
    mov word [di], 0x10CD
    add di, 2
    jmp .s_lp
    .compile_done:
    mov byte [di], 0xC3
    mov si, comp_ok
    call PrintStr
    call 0x9510
    mov si, nl
    call PrintStr
    ret
CheckHotkey:
    mov ah, 0x02
    int 0x16
    and al, 0x0D
    cmp al, 0x0D
    jne .no_hk
    mov ah, 0x01
    int 0x16
    jz .no_hk
    cmp al, 'c'
    je .trigger
    cmp al, 'C'
    je .trigger
    jmp .no_hk
    .trigger:
    xor ah, ah
    int 0x16
    call RetroInit
    mov si, hk_msg
    call PrintStr
    .no_hk:
    ret
LoadAsmApp:
    mov ah, 0x02
    mov al, 0x02
    mov ch, 0x00
    mov cl, 10
    mov dh, 0x00
    xor bx, bx
    mov es, bx
    mov bx, 0x9600
    int 0x13
    cmp dword [0x9600], 0x53415848
    jne .bad_sig
    cmp word [0x9604], 0x024D
    jne .bad_sig
    mov si, load_ok
    call PrintStr
    call 0x9606
    ret
    .bad_sig:
    mov si, sig_err
    call PrintStr
    ret
ShellExec:
    mov si, 0x8E00
    mov di, 0x9000
    cmp byte [si], 0
    je .ok
    cmp dword [si], 0x706C6568
    je .do_help
    cmp dword [si], 0x6572542F
    je .do_tree
    cmp dword [si], 0x69646B6D
    je .do_mkdir
    cmp dword [si], 0x6F746E69
    je .do_into
    cmp dword [si], 0x64656368
    je .do_edit
    cmp dword [si], 0x64616F6C
    je .do_load
    cmp word [si], 0x6576
    je .do_ver
    cmp word [si], 0x6C63
    je .do_cls
    cmp word [si], 0x6572
    je .do_reb
    cmp byte [si], '"'
    je .jit_direct
    mov si, err_msg
    call PrintStr
    .ok:
    ret
    .do_help:
    mov si, help_msg
    call PrintStr
    ret
    .do_ver:
    mov si, banner
    call PrintStr
    ret
    .do_tree:
    call ShowTree
    ret
    .do_mkdir:
    call MakeDir
    ret
    .do_into:
    call IntoDir
    ret
    .do_edit:
    call HcEditCompile
    ret
    .do_load:
    call LoadAsmApp
    ret
    .do_cls:
    call RetroInit
    ret
    .do_reb:
    int 0x19
    .jit_direct:
    call EmitHyperC
    mov byte [di], 0xC3
    call 0x9000
    mov si, ok_msg
    call PrintStr
    ret
    ret
_start:
    call RetroInit
    mov si, banner
    call PrintStr
    .repl:
    call CheckHotkey
    mov si, prompt_pre
    call PrintStr
    mov si, cur_dir
    call PrintStr
    mov si, prompt_end
    call PrintStr
    call ReadLine
    call ShellExec
    jmp .repl
    dir_cnt: dw 0
    file_cnt: dw 0
    cur_dir: times 16 db 0
    banner: db '========================================', 13, 10
    db '   Hyper X OS SHELL 0.10 [HyperC JIT]   ', 13, 10
    db '========================================', 13, 10
    db 'Hotkey: Ctrl+Shift+Alt+C -> HyperC Trap', 13, 10, 0
    prompt_pre: db 'HyperX 0.10', 0
    prompt_end: db '> ', 0
    nl: db 13, 10, 0
    sl_nl: db '/', 13, 10, 0
    ok_msg: db ' [OK]', 13, 10, 0
    err_msg: db 'Unknown cmd. Type help.', 13, 10, 0
    help_msg: db 'help | ver | cls | /Tree | mkdir | into | hcedit -c | load | reboot', 13, 10, 0
    dir_ok: db 'Dir created.', 13, 10, 0
    comp_ok: db '[HCD Built & Running]', 13, 10, 0
    load_ok: db '[HXASM Signature Verified -> Launching...]', 13, 10, 0
    sig_err: db '[ERR: Missing HXASM\x02 Signature at Sector 6]', 13, 10, 0
    hk_msg: db '[TRAP: Ctrl+Shift+Alt+C -> HyperC Console]', 13, 10, 0
    ed_hdr: db '=== HCEdit | Hyper X OS SHELL 0.10 (Type "run" to build) ===', 13, 10, 0
    ed_ln: db '  | ', 0
    tree_hdr: db 'HyperX:/', 13, 10, ' |-- library/tty.hc', 13, 10, ' |-- library/fs.hc', 13, 10, ' |-- engine/jit.hc', 13, 10, ' |-- engine/editor.hc', 13, 10, ' |-- engine/loader.hc', 13, 10, 0
    tree_br: db ' |-- ', 0
    ret


_end:
