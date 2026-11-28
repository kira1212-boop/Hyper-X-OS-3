[BITS 32]
global asm_decode_ziponsys_hdr
global asm_decode_rle_bits
section .text

; int asm_decode_ziponsys_hdr(const uint8_t* pkg, uint32_t len, uint32_t* out_fields)
; Decodes raw magic bits ('HXZS' = 0x535A5848), version/ring0 flags, and entry count
asm_decode_ziponsys_hdr:
    push ebx
    mov esi, [esp + 8]      ; pkg ptr
    mov ecx, [esp + 12]     ; len
    mov edi, [esp + 16]     ; out_fields[3]: [0]=ver, [1]=ring0_flag, [2]=entry_count
    cmp ecx, 16
    jb .bad
    lodsd                   ; read raw 32-bit magic
    cmp eax, 0x535A5848     ; 'H','X','Z','S' in little-endian bits
    jne .bad
    lodsd                   ; bits 0..7=ver, 8..15=ring0, 16..31=count
    mov ebx, eax
    and eax, 0xFF
    mov [edi], eax          ; out_fields[0] = version
    mov eax, ebx
    shr eax, 8
    and eax, 0xFF
    mov [edi + 4], eax      ; out_fields[1] = ring0 privilege bitmask
    mov eax, ebx
    shr eax, 16
    and eax, 0xFFFF
    mov [edi + 8], eax      ; out_fields[2] = file entry count
    mov eax, 1
    pop ebx
    ret
.bad:
    xor eax, eax
    pop ebx
    ret

; uint32_t asm_decode_rle_bits(const uint8_t* src, uint32_t src_len, uint8_t* dst, uint32_t max_dst)
; Bit 7 of control byte = 1: repeat next byte (ctrl & 0x7F) times; Bit 7 = 0: copy (ctrl) literal bytes
asm_decode_rle_bits:
    push ebx
    push esi
    push edi
    mov esi, [esp + 16]     ; src
    mov edx, [esp + 20]     ; src_len
    mov edi, [esp + 24]     ; dst
    mov ebx, [esp + 28]     ; max_dst
    add edx, esi            ; src_end
    add ebx, edi            ; dst_end
    mov ecx, edi            ; dst_start
.loop:
    cmp esi, edx
    jae .done
    cmp edi, ebx
    jae .done
    xor eax, eax
    lodsb                   ; read control byte
    test al, 0x80           ; check raw bit 7 (RLE run vs literal run)
    jnz .run
    movzx ecx, al
.lit:
    test ecx, ecx
    jz .loop
    cmp esi, edx
    jae .done
    cmp edi, ebx
    jae .done
    movsb
    dec ecx
    jmp .lit
.run:
    and al, 0x7F            ; mask lower 7 bits = repeat count
    movzx ecx, al
    cmp esi, edx
    jae .done
    lodsb                   ; byte value to repeat
.rep_b:
    test ecx, ecx
    jz .loop
    cmp edi, ebx
    jae .done
    stosb
    dec ecx
    jmp .rep_b
.done:
    mov eax, edi
    sub eax, [esp + 24]     ; return decoded byte count
    pop edi
    pop esi
    pop ebx
    ret
