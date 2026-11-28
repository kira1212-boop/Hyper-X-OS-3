bits 32
section .text
global rust_beep
global asm_pit_delay_ms

; void asm_pit_delay_ms(uint32_t ms) - Exact 1.193182 MHz PIT Channel 0 hardware delay
asm_pit_delay_ms:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    mov ebx, [ebp + 8]          ; ms count
.ms_loop:
    test ebx, ebx
    jz .done
    ; Program PIT Channel 0 mode 0 (one-shot) for 1193 ticks (~1.000 ms)
    mov al, 0x30
    out 0x43, al
    mov al, 0xA9                ; 1193 = 0x04A9 low byte
    out 0x40, al
    mov al, 0x04                ; high byte
    out 0x40, al
.poll_pit:
    mov al, 0xE2                ; Read-back command for Channel 0 status
    out 0x43, al
    in al, 0x40
    test al, 0x80               ; Bit 7 = OUT pin high when countdown completes
    jz .poll_pit
    dec ebx
    jmp .ms_loop
.done:
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret

; void rust_beep(uint32_t freq_hz, uint32_t duration_ms)
rust_beep:
    push ebp
    mov ebp, esp
    push ebx
    push edx

    mov ecx, [ebp + 8]          ; freq_hz
    test ecx, ecx
    jz .silence_only

    ; Divisor = 1193180 / freq_hz
    mov eax, 1193180
    xor edx, edx
    div ecx
    mov ebx, eax

    ; Program PIT Channel 2 (PC Speaker) square wave (0xB6)
    mov al, 0xB6
    out 0x43, al
    mov al, bl
    out 0x42, al
    mov al, bh
    out 0x42, al

    ; Enable speaker gate (bits 0 and 1 of port 0x61)
    in al, 0x61
    or al, 0x03
    out 0x61, al

.silence_only:
    push dword [ebp + 12]       ; duration_ms
    call asm_pit_delay_ms
    add esp, 4

    ; Gate off speaker + 25ms clean note separation
    in al, 0x61
    and al, 0xFC
    out 0x61, al

    push dword 25
    call asm_pit_delay_ms
    add esp, 4

    pop edx
    pop ebx
    pop ebp
    ret
