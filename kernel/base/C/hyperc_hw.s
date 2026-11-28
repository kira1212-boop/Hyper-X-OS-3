bits 32
global asm_stamp_format
global asm_mouse_scale_res
asm_stamp_format:
    mov edi, [esp+4]
    mov eax, [esp+8]
    mov [edi], eax
    ret
asm_mouse_scale_res:
    mov eax, [esp+4]
    add eax, [esp+8]
    mov ecx, [esp+12]
    cmp ecx, 1
    jge .ok_min
    mov ecx, 1
.ok_min:
    cmp ecx, 16896
    jle .ok_max
    mov ecx, 16896
.ok_max:
    dec ecx
    cmp eax, 0
    jge .chk_hi
    xor eax, eax
.chk_hi:
    cmp eax, ecx
    jle .done
    mov eax, ecx
.done:
    ret
