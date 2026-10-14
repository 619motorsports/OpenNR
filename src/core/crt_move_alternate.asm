.386
.model flat
.code
PUBLIC _crt_move_006d3fa0

_crt_move_006d3fa0 PROC
    push ebp
    mov ebp, esp
    push edi
    push esi
    mov esi, dword ptr [ebp + 0ch]
    mov ecx, dword ptr [ebp + 010h]
    mov edi, dword ptr [ebp + 08h]
    mov eax, ecx
    mov edx, ecx
    add eax, esi
    cmp edi, esi
    jbe SHORT loc_6d3fc0
    cmp edi, eax
    jb NEAR PTR loc_6d4138
loc_6d3fc0:
    test edi, 03h
    jne SHORT loc_6d3fdc
    shr ecx, 02h
    and edx, 03h
    cmp ecx, 08h
    jb SHORT loc_6d3ffc
    rep movsd
    jmp dword ptr [4*edx + loc_6d40e8]
loc_6d3fdc:
    mov eax, edi
    mov edx, 03h
    sub ecx, 04h
    jb SHORT loc_6d3ff4
    and eax, 03h
    add ecx, eax
    jmp dword ptr [4*eax + loc_6d4000]
loc_6d3ff4:
    jmp dword ptr [4*ecx + loc_6d40f8]
    nop
loc_6d3ffc:
    jmp dword ptr [4*ecx + loc_6d407c]
; The unused first alignment entry overlaps the preceding jump operand.
loc_6d4000 EQU $-3
    nop
    dd OFFSET loc_6d4010
    dd OFFSET loc_6d403c
    dd OFFSET loc_6d4060
loc_6d4010:
    and edx, ecx
    mov al, byte ptr [esi]
    mov byte ptr [edi], al
    mov al, byte ptr [esi + 01h]
    mov byte ptr [edi + 01h], al
    mov al, byte ptr [esi + 02h]
    shr ecx, 02h
    mov byte ptr [edi + 02h], al
    add esi, 03h
    add edi, 03h
    cmp ecx, 08h
    jb SHORT loc_6d3ffc
    rep movsd
    jmp dword ptr [4*edx + loc_6d40e8]
    db 08Dh, 049h, 000h
loc_6d403c:
    and edx, ecx
    mov al, byte ptr [esi]
    mov byte ptr [edi], al
    mov al, byte ptr [esi + 01h]
    shr ecx, 02h
    mov byte ptr [edi + 01h], al
    add esi, 02h
    add edi, 02h
    cmp ecx, 08h
    jb SHORT loc_6d3ffc
    rep movsd
    jmp dword ptr [4*edx + loc_6d40e8]
    nop
loc_6d4060:
    and edx, ecx
    mov al, byte ptr [esi]
    mov byte ptr [edi], al
    inc esi
    shr ecx, 02h
    inc edi
    cmp ecx, 08h
    jb SHORT loc_6d3ffc
    rep movsd
    jmp dword ptr [4*edx + loc_6d40e8]
    db 08Dh, 049h, 000h
loc_6d407c:
    dd OFFSET loc_6d40df
    dd OFFSET loc_6d40cc
    dd OFFSET loc_6d40c4
    dd OFFSET loc_6d40bc
    dd OFFSET loc_6d40b4
    dd OFFSET loc_6d40ac
    dd OFFSET loc_6d40a4
    dd OFFSET loc_6d409c
loc_6d409c:
    mov eax, dword ptr [esi + 4*ecx - 01ch]
    mov dword ptr [edi + 4*ecx - 01ch], eax
loc_6d40a4:
    mov eax, dword ptr [esi + 4*ecx - 018h]
    mov dword ptr [edi + 4*ecx - 018h], eax
loc_6d40ac:
    mov eax, dword ptr [esi + 4*ecx - 014h]
    mov dword ptr [edi + 4*ecx - 014h], eax
loc_6d40b4:
    mov eax, dword ptr [esi + 4*ecx - 010h]
    mov dword ptr [edi + 4*ecx - 010h], eax
loc_6d40bc:
    mov eax, dword ptr [esi + 4*ecx - 0ch]
    mov dword ptr [edi + 4*ecx - 0ch], eax
loc_6d40c4:
    mov eax, dword ptr [esi + 4*ecx - 08h]
    mov dword ptr [edi + 4*ecx - 08h], eax
loc_6d40cc:
    mov eax, dword ptr [esi + 4*ecx - 04h]
    mov dword ptr [edi + 4*ecx - 04h], eax
    lea eax, [4*ecx]
    add esi, eax
    add edi, eax
loc_6d40df:
    jmp dword ptr [4*edx + loc_6d40e8]
    mov edi, edi
loc_6d40e8:
    dd OFFSET loc_6d40f8
    dd OFFSET loc_6d4100
    dd OFFSET loc_6d410c
    dd OFFSET loc_6d4120
loc_6d40f8:
    mov eax, dword ptr [ebp + 08h]
    pop esi
    pop edi
    leave
    ret
    nop
loc_6d4100:
    mov al, byte ptr [esi]
    mov byte ptr [edi], al
    mov eax, dword ptr [ebp + 08h]
    pop esi
    pop edi
    leave
    ret
    nop
loc_6d410c:
    mov al, byte ptr [esi]
    mov byte ptr [edi], al
    mov al, byte ptr [esi + 01h]
    mov byte ptr [edi + 01h], al
    mov eax, dword ptr [ebp + 08h]
    pop esi
    pop edi
    leave
    ret
    db 08Dh, 049h, 000h
loc_6d4120:
    mov al, byte ptr [esi]
    mov byte ptr [edi], al
    mov al, byte ptr [esi + 01h]
    mov byte ptr [edi + 01h], al
    mov al, byte ptr [esi + 02h]
    mov byte ptr [edi + 02h], al
    mov eax, dword ptr [ebp + 08h]
    pop esi
    pop edi
    leave
    ret
    nop
loc_6d4138:
    lea esi, [ecx + esi - 04h]
    lea edi, [ecx + edi - 04h]
    test edi, 03h
    jne SHORT loc_6d416c
    shr ecx, 02h
    and edx, 03h
    cmp ecx, 08h
    jb SHORT loc_6d4160
    std
    rep movsd
    cld
    jmp dword ptr [4*edx + loc_6d4280]
    mov edi, edi
loc_6d4160:
    neg ecx
    jmp dword ptr [4*ecx + loc_6d4230]
    db 08Dh, 049h, 000h
loc_6d416c:
    mov eax, edi
    mov edx, 03h
    cmp ecx, 04h
    jb SHORT loc_6d4184
    and eax, 03h
    sub ecx, eax
    jmp dword ptr [4*eax + loc_6d4188]
loc_6d4184:
    jmp dword ptr [4*ecx + loc_6d4280]
loc_6d4188 EQU $-3
    nop
    dd OFFSET loc_6d4198
    dd OFFSET loc_6d41b8
    dd OFFSET loc_6d41e0
loc_6d4198:
    mov al, byte ptr [esi + 03h]
    and edx, ecx
    mov byte ptr [edi + 03h], al
    dec esi
    shr ecx, 02h
    dec edi
    cmp ecx, 08h
    jb SHORT loc_6d4160
    std
    rep movsd
    cld
    jmp dword ptr [4*edx + loc_6d4280]
    db 08Dh, 049h, 000h
loc_6d41b8:
    mov al, byte ptr [esi + 03h]
    and edx, ecx
    mov byte ptr [edi + 03h], al
    mov al, byte ptr [esi + 02h]
    shr ecx, 02h
    mov byte ptr [edi + 02h], al
    sub esi, 02h
    sub edi, 02h
    cmp ecx, 08h
    jb SHORT loc_6d4160
    std
    rep movsd
    cld
    jmp dword ptr [4*edx + loc_6d4280]
    nop
loc_6d41e0:
    mov al, byte ptr [esi + 03h]
    and edx, ecx
    mov byte ptr [edi + 03h], al
    mov al, byte ptr [esi + 02h]
    mov byte ptr [edi + 02h], al
    mov al, byte ptr [esi + 01h]
    shr ecx, 02h
    mov byte ptr [edi + 01h], al
    sub esi, 03h
    sub edi, 03h
    cmp ecx, 08h
    jb NEAR PTR loc_6d4160
    std
    rep movsd
    cld
    jmp dword ptr [4*edx + loc_6d4280]
    db 08Dh, 049h, 000h
    dd OFFSET loc_6d4234
    dd OFFSET loc_6d423c
    dd OFFSET loc_6d4244
    dd OFFSET loc_6d424c
    dd OFFSET loc_6d4254
    dd OFFSET loc_6d425c
    dd OFFSET loc_6d4264
loc_6d4230:
    dd OFFSET loc_6d4277
loc_6d4234:
    mov eax, dword ptr [esi + 4*ecx + 01ch]
    mov dword ptr [edi + 4*ecx + 01ch], eax
loc_6d423c:
    mov eax, dword ptr [esi + 4*ecx + 018h]
    mov dword ptr [edi + 4*ecx + 018h], eax
loc_6d4244:
    mov eax, dword ptr [esi + 4*ecx + 014h]
    mov dword ptr [edi + 4*ecx + 014h], eax
loc_6d424c:
    mov eax, dword ptr [esi + 4*ecx + 010h]
    mov dword ptr [edi + 4*ecx + 010h], eax
loc_6d4254:
    mov eax, dword ptr [esi + 4*ecx + 0ch]
    mov dword ptr [edi + 4*ecx + 0ch], eax
loc_6d425c:
    mov eax, dword ptr [esi + 4*ecx + 08h]
    mov dword ptr [edi + 4*ecx + 08h], eax
loc_6d4264:
    mov eax, dword ptr [esi + 4*ecx + 04h]
    mov dword ptr [edi + 4*ecx + 04h], eax
    lea eax, [4*ecx]
    add esi, eax
    add edi, eax
loc_6d4277:
    jmp dword ptr [4*edx + loc_6d4280]
    mov edi, edi
loc_6d4280:
    dd OFFSET loc_6d4290
    dd OFFSET loc_6d4298
    dd OFFSET loc_6d42a8
    dd OFFSET loc_6d42bc
loc_6d4290:
    mov eax, dword ptr [ebp + 08h]
    pop esi
    pop edi
    leave
    ret
    nop
loc_6d4298:
    mov al, byte ptr [esi + 03h]
    mov byte ptr [edi + 03h], al
    mov eax, dword ptr [ebp + 08h]
    pop esi
    pop edi
    leave
    ret
    db 08Dh, 049h, 000h
loc_6d42a8:
    mov al, byte ptr [esi + 03h]
    mov byte ptr [edi + 03h], al
    mov al, byte ptr [esi + 02h]
    mov byte ptr [edi + 02h], al
    mov eax, dword ptr [ebp + 08h]
    pop esi
    pop edi
    leave
    ret
    nop
loc_6d42bc:
    mov al, byte ptr [esi + 03h]
    mov byte ptr [edi + 03h], al
    mov al, byte ptr [esi + 02h]
    mov byte ptr [edi + 02h], al
    mov al, byte ptr [esi + 01h]
    mov byte ptr [edi + 01h], al
    mov eax, dword ptr [ebp + 08h]
    pop esi
    pop edi
    leave
    ret
_crt_move_006d3fa0 ENDP
END
