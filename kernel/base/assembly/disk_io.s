bits 32
section .text
global asm_ata_write_words
global asm_ata_read_words
global asm_brutal_format_range

asm_ata_write_words:
    push edi
    push esi
    mov edx, [esp + 12]   ; port (0x1F0 / 0x170)
    mov esi, [esp + 16]   ; source buffer
    mov ecx, 256          ; 256 words = 512 bytes
    cld
    rep outsw
    pop esi
    pop edi
    ret

asm_ata_read_words:
    push edi
    push esi
    mov edx, [esp + 12]   ; port
    mov edi, [esp + 16]   ; dest buffer
    mov ecx, 256
    cld
    rep insw
    pop edi
    pop esi
    ret

; void asm_brutal_format_range(uint16_t base_port, uint8_t drive_sel, uint32_t start_lba, uint32_t sector_count)
; Hammers raw 512-byte zero/wipe bursts directly across LBA ranges at full PIO bus speed
asm_brutal_format_range:
    push ebp
    mov ebp, esp
    push ebx
    push esi
    push edi

    mov ebx, [ebp + 8]    ; base_port (e.g. 0x1F0 or 0x170)
    mov esi, [ebp + 16]   ; current LBA
    mov edi, [ebp + 20]   ; remaining sector count

.sec_loop:
    test edi, edi
    jz .done

    ; Select drive + LBA bits 24..27
    lea edx, [ebx + 6]
    mov eax, esi
    shr eax, 24
    and al, 0x0F
    or al, [ebp + 12]
    out dx, al

    ; Sector count = 1
    lea edx, [ebx + 2]
    mov al, 1
    out dx, al

    ; LBA low, mid, high
    lea edx, [ebx + 3]
    mov eax, esi
    out dx, al
    lea edx, [ebx + 4]
    mov eax, esi
    shr eax, 8
    out dx, al
    lea edx, [ebx + 5]
    mov eax, esi
    shr eax, 16
    out dx, al

    ; Issue ATA WRITE SECTOR (0x30)
    lea edx, [ebx + 7]
    mov al, 0x30
    out dx, al

    ; Tight hardware BSY=0 & DRQ=1 spin-wait
    mov ecx, 200000
.wait_drq:
    in al, dx
    test al, 0x80         ; BSY bit
    jnz .spin_next
    test al, 0x08         ; DRQ bit
    jnz .blast_words
.spin_next:
    loop .wait_drq
    jmp .next_lba

.blast_words:
    mov edx, ebx          ; Data port (0x1F0 / 0x170)
    xor eax, eax          ; Zero/wipe payload
    mov ecx, 256          ; 256 x 16-bit words = 512 bytes
.word_burst:
    out dx, ax
    loop .word_burst

.next_lba:
    inc esi
    dec edi
    jmp .sec_loop

.done:
    ; Flush hardware write cache (0xE7)
    lea edx, [ebx + 7]
    mov al, 0xE7
    out dx, al
    mov ecx, 200000
.flush_wait:
    in al, dx
    test al, 0x80
    jz .exit
    loop .flush_wait
.exit:
    pop edi
    pop esi
    pop ebx
    pop ebp
    ret
