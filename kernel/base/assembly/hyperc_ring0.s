section .text
global asm_ring0_cpl
global asm_ring0_outb
global asm_ring0_speaker_beep
global asm_ring0_exec_hccp

; Returns current CPU privilege level (0 = Ring 0 Kernel Mode)
asm_ring0_cpl:
    mov eax, cs
    and eax, 3
    ret

; void asm_ring0_outb(uint16_t port, uint8_t val)
asm_ring0_outb:
    mov dx, [esp + 4]
    mov al, [esp + 8]
    out dx, al
    ret

; void asm_ring0_speaker_beep(uint32_t div_val)
asm_ring0_speaker_beep:
    mov al, 0xB6
    out 0x43, al
    mov eax, [esp + 4]
    out 0x42, al
    mov al, ah
    out 0x42, al
    in al, 0x61
    or al, 3
    out 0x61, al
    mov ecx, 0x1FFFFF
.delay:
    dec ecx
    jnz .delay
    in al, 0x61
    and al, 0xFC
    out 0x61, al
    ret

; int asm_ring0_exec_hccp(const uint8_t* bytecode, uint32_t len, char* out_msg)
; Executes compiled HCCP opcodes directly in Ring 0:
; 0x01 <len> <bytes...> = SAY text
; 0x02 <port_lo> <port_hi> <val> = RING 0 OUTB
; 0x03 <div_lo> <div_hi> = RING 0 BEEP
; 0xFF = END
asm_ring0_exec_hccp:
    push ebx
    push esi
    push edi
    mov esi, [esp + 16]     ; bytecode
    mov ecx, [esp + 20]     ; len
    mov edi, [esp + 24]     ; out_msg buffer
    xor ebx, ebx            ; pc = 0
.loop:
    cmp ebx, ecx
    jge .done
    movzx eax, byte [esi + ebx]
    inc ebx
    cmp al, 0xFF
    je .done
    cmp al, 0x01
    je .op_say
    cmp al, 0x02
    je .op_port
    cmp al, 0x03
    je .op_beep
    jmp .loop
.op_say:
    movzx edx, byte [esi + ebx]
    inc ebx
.copy_str:
    test edx, edx
    jz .end_str
    mov al, [esi + ebx]
    mov [edi], al
    inc ebx
    inc edi
    dec edx
    jmp .copy_str
.end_str:
    mov byte [edi], 0
    jmp .loop
.op_port:
    mov dx, [esi + ebx]
    add ebx, 2
    mov al, [esi + ebx]
    inc ebx
    out dx, al
    jmp .loop
.op_beep:
    movzx eax, word [esi + ebx]
    add ebx, 2
    push ecx
    push eax
    call asm_ring0_speaker_beep
    add esp, 4
    pop ecx
    jmp .loop
.done:
    mov eax, 1
    pop edi
    pop esi
    pop ebx
    ret
