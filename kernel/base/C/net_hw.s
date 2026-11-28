[BITS 32]
global asm_pci_find_nic
section .text
asm_pci_find_nic:
    push ebx
    push esi
    xor esi, esi
.scan:
    cmp esi, 256
    jge .none
    mov eax, esi
    shl eax, 11
    or eax, 0x80000000
    mov ebx, eax
    mov dx, 0xCF8
    out dx, eax
    mov dx, 0xCFC
    in eax, dx
    cmp eax, 0xFFFFFFFF
    je .next
    mov ecx, eax
    mov eax, ebx
    or eax, 0x08
    mov dx, 0xCF8
    out dx, eax
    mov dx, 0xCFC
    in eax, dx
    shr eax, 24
    cmp al, 0x02
    jne .next
    mov eax, ecx
    pop esi
    pop ebx
    ret
.next:
    inc esi
    jmp .scan
.none:
    xor eax, eax
    pop esi
    pop ebx
    ret
