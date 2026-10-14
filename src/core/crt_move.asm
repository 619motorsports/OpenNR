.386
.model flat
.code
PUBLIC _crt_move_006c5390

_crt_move_006c5390 PROC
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
    jbe SHORT loc_6c53b0
    cmp edi, eax
    jb NEAR PTR loc_6c5528
loc_6c53b0:
    test edi, 03h
    jne SHORT loc_6c53cc
    shr ecx, 02h
    and edx, 03h
    cmp ecx, 08h
    jb SHORT loc_6c53ec
    rep movsd
    jmp dword ptr [4*edx + loc_6c54d8]
loc_6c53cc:
    mov eax, edi
    mov edx, 03h
    sub ecx, 04h
    jb SHORT loc_6c53e4
    and eax, 03h
    add ecx, eax
    jmp dword ptr [4*eax + loc_6c53f0]
loc_6c53e4:
    jmp dword ptr [4*ecx + loc_6c54e8]
    nop
loc_6c53ec:
    jmp dword ptr [4*ecx + loc_6c546c]
; The unused first alignment entry overlaps the preceding jump operand.
loc_6c53f0 EQU $-3
    nop
    dd OFFSET loc_6c5400
    dd OFFSET loc_6c542c
    dd OFFSET loc_6c5450
loc_6c5400:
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
    jb SHORT loc_6c53ec
    rep movsd
    jmp dword ptr [4*edx + loc_6c54d8]
    db 08Dh, 049h, 000h
loc_6c542c:
    and edx, ecx
    mov al, byte ptr [esi]
    mov byte ptr [edi], al
    mov al, byte ptr [esi + 01h]
    shr ecx, 02h
    mov byte ptr [edi + 01h], al
    add esi, 02h
    add edi, 02h
    cmp ecx, 08h
    jb SHORT loc_6c53ec
    rep movsd
    jmp dword ptr [4*edx + loc_6c54d8]
    nop
loc_6c5450:
    and edx, ecx
    mov al, byte ptr [esi]
    mov byte ptr [edi], al
    inc esi
    shr ecx, 02h
    inc edi
    cmp ecx, 08h
    jb SHORT loc_6c53ec
    rep movsd
    jmp dword ptr [4*edx + loc_6c54d8]
    db 08Dh, 049h, 000h
loc_6c546c:
    dd OFFSET loc_6c54cf
    dd OFFSET loc_6c54bc
    dd OFFSET loc_6c54b4
    dd OFFSET loc_6c54ac
    dd OFFSET loc_6c54a4
    dd OFFSET loc_6c549c
    dd OFFSET loc_6c5494
    dd OFFSET loc_6c548c
loc_6c548c:
    mov eax, dword ptr [esi + 4*ecx - 01ch]
    mov dword ptr [edi + 4*ecx - 01ch], eax
loc_6c5494:
    mov eax, dword ptr [esi + 4*ecx - 018h]
    mov dword ptr [edi + 4*ecx - 018h], eax
loc_6c549c:
    mov eax, dword ptr [esi + 4*ecx - 014h]
    mov dword ptr [edi + 4*ecx - 014h], eax
loc_6c54a4:
    mov eax, dword ptr [esi + 4*ecx - 010h]
    mov dword ptr [edi + 4*ecx - 010h], eax
loc_6c54ac:
    mov eax, dword ptr [esi + 4*ecx - 0ch]
    mov dword ptr [edi + 4*ecx - 0ch], eax
loc_6c54b4:
    mov eax, dword ptr [esi + 4*ecx - 08h]
    mov dword ptr [edi + 4*ecx - 08h], eax
loc_6c54bc:
    mov eax, dword ptr [esi + 4*ecx - 04h]
    mov dword ptr [edi + 4*ecx - 04h], eax
    lea eax, [4*ecx]
    add esi, eax
    add edi, eax
loc_6c54cf:
    jmp dword ptr [4*edx + loc_6c54d8]
    mov edi, edi
loc_6c54d8:
    dd OFFSET loc_6c54e8
    dd OFFSET loc_6c54f0
    dd OFFSET loc_6c54fc
    dd OFFSET loc_6c5510
loc_6c54e8:
    mov eax, dword ptr [ebp + 08h]
    pop esi
    pop edi
    leave
    ret
    nop
loc_6c54f0:
    mov al, byte ptr [esi]
    mov byte ptr [edi], al
    mov eax, dword ptr [ebp + 08h]
    pop esi
    pop edi
    leave
    ret
    nop
loc_6c54fc:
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
loc_6c5510:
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
loc_6c5528:
    lea esi, [ecx + esi - 04h]
    lea edi, [ecx + edi - 04h]
    test edi, 03h
    jne SHORT loc_6c555c
    shr ecx, 02h
    and edx, 03h
    cmp ecx, 08h
    jb SHORT loc_6c5550
    std
    rep movsd
    cld
    jmp dword ptr [4*edx + loc_6c5670]
    mov edi, edi
loc_6c5550:
    neg ecx
    jmp dword ptr [4*ecx + loc_6c5620]
    db 08Dh, 049h, 000h
loc_6c555c:
    mov eax, edi
    mov edx, 03h
    cmp ecx, 04h
    jb SHORT loc_6c5574
    and eax, 03h
    sub ecx, eax
    jmp dword ptr [4*eax + loc_6c5578]
loc_6c5574:
    jmp dword ptr [4*ecx + loc_6c5670]
loc_6c5578 EQU $-3
    nop
    dd OFFSET loc_6c5588
    dd OFFSET loc_6c55a8
    dd OFFSET loc_6c55d0
loc_6c5588:
    mov al, byte ptr [esi + 03h]
    and edx, ecx
    mov byte ptr [edi + 03h], al
    dec esi
    shr ecx, 02h
    dec edi
    cmp ecx, 08h
    jb SHORT loc_6c5550
    std
    rep movsd
    cld
    jmp dword ptr [4*edx + loc_6c5670]
    db 08Dh, 049h, 000h
loc_6c55a8:
    mov al, byte ptr [esi + 03h]
    and edx, ecx
    mov byte ptr [edi + 03h], al
    mov al, byte ptr [esi + 02h]
    shr ecx, 02h
    mov byte ptr [edi + 02h], al
    sub esi, 02h
    sub edi, 02h
    cmp ecx, 08h
    jb SHORT loc_6c5550
    std
    rep movsd
    cld
    jmp dword ptr [4*edx + loc_6c5670]
    nop
loc_6c55d0:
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
    jb NEAR PTR loc_6c5550
    std
    rep movsd
    cld
    jmp dword ptr [4*edx + loc_6c5670]
    db 08Dh, 049h, 000h
    dd OFFSET loc_6c5624
    dd OFFSET loc_6c562c
    dd OFFSET loc_6c5634
    dd OFFSET loc_6c563c
    dd OFFSET loc_6c5644
    dd OFFSET loc_6c564c
    dd OFFSET loc_6c5654
loc_6c5620:
    dd OFFSET loc_6c5667
loc_6c5624:
    mov eax, dword ptr [esi + 4*ecx + 01ch]
    mov dword ptr [edi + 4*ecx + 01ch], eax
loc_6c562c:
    mov eax, dword ptr [esi + 4*ecx + 018h]
    mov dword ptr [edi + 4*ecx + 018h], eax
loc_6c5634:
    mov eax, dword ptr [esi + 4*ecx + 014h]
    mov dword ptr [edi + 4*ecx + 014h], eax
loc_6c563c:
    mov eax, dword ptr [esi + 4*ecx + 010h]
    mov dword ptr [edi + 4*ecx + 010h], eax
loc_6c5644:
    mov eax, dword ptr [esi + 4*ecx + 0ch]
    mov dword ptr [edi + 4*ecx + 0ch], eax
loc_6c564c:
    mov eax, dword ptr [esi + 4*ecx + 08h]
    mov dword ptr [edi + 4*ecx + 08h], eax
loc_6c5654:
    mov eax, dword ptr [esi + 4*ecx + 04h]
    mov dword ptr [edi + 4*ecx + 04h], eax
    lea eax, [4*ecx]
    add esi, eax
    add edi, eax
loc_6c5667:
    jmp dword ptr [4*edx + loc_6c5670]
    mov edi, edi
loc_6c5670:
    dd OFFSET loc_6c5680
    dd OFFSET loc_6c5688
    dd OFFSET loc_6c5698
    dd OFFSET loc_6c56ac
loc_6c5680:
    mov eax, dword ptr [ebp + 08h]
    pop esi
    pop edi
    leave
    ret
    nop
loc_6c5688:
    mov al, byte ptr [esi + 03h]
    mov byte ptr [edi + 03h], al
    mov eax, dword ptr [ebp + 08h]
    pop esi
    pop edi
    leave
    ret
    db 08Dh, 049h, 000h
loc_6c5698:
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
loc_6c56ac:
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
_crt_move_006c5390 ENDP
END

