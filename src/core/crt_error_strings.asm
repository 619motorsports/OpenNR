.386
.model flat
.code
PUBLIC _crt_strcpy_006d3a20
PUBLIC _crt_strcat_006d3a30
_crt_strcpy_006d3a20 LABEL BYTE
    push edi
    mov edi, dword ptr [esp + 08h]
    jmp SHORT loc_6d3a91
    DB 08Dh, 0A4h, 024h, 0, 0, 0, 0
    mov edi, edi
_crt_strcat_006d3a30 LABEL BYTE
loc_6d3a30:
    mov ecx, dword ptr [esp + 04h]
    push edi
    test ecx, 03h
    je SHORT loc_6d3a4c
loc_6d3a3d:
    mov al, byte ptr [ecx]
    inc ecx
    test al, al
    je SHORT loc_6d3a7f
    test ecx, 03h
    jne SHORT loc_6d3a3d
loc_6d3a4c:
    mov eax, dword ptr [ecx]
    mov edx, 07efefeffh
    add edx, eax
    xor eax, -01h
    xor eax, edx
    add ecx, 04h
    test eax, 081010100h
    je SHORT loc_6d3a4c
    mov eax, dword ptr [ecx - 04h]
    test al, al
    je SHORT loc_6d3a8e
    test ah, ah
    je SHORT loc_6d3a89
    test eax, 0ff0000h
    je SHORT loc_6d3a84
    test eax, 0ff000000h
    je SHORT loc_6d3a7f
    jmp SHORT loc_6d3a4c
loc_6d3a7f:
    lea edi, [ecx - 01h]
    jmp SHORT loc_6d3a91
loc_6d3a84:
    lea edi, [ecx - 02h]
    jmp SHORT loc_6d3a91
loc_6d3a89:
    lea edi, [ecx - 03h]
    jmp SHORT loc_6d3a91
loc_6d3a8e:
    lea edi, [ecx - 04h]
loc_6d3a91:
    mov ecx, dword ptr [esp + 0ch]
    test ecx, 03h
    je SHORT loc_6d3ab6
loc_6d3a9d:
    mov dl, byte ptr [ecx]
    inc ecx
    test dl, dl
    je SHORT loc_6d3b08
    mov byte ptr [edi], dl
    inc edi
    test ecx, 03h
    jne SHORT loc_6d3a9d
    jmp SHORT loc_6d3ab6
loc_6d3ab1:
    mov dword ptr [edi], edx
    add edi, 04h
loc_6d3ab6:
    mov edx, 07efefeffh
    mov eax, dword ptr [ecx]
    add edx, eax
    xor eax, -01h
    xor eax, edx
    mov edx, dword ptr [ecx]
    add ecx, 04h
    test eax, 081010100h
    je SHORT loc_6d3ab1
    test dl, dl
    je SHORT loc_6d3b08
    test dh, dh
    je SHORT loc_6d3aff
    test edx, 0ff0000h
    je SHORT loc_6d3af2
    test edx, 0ff000000h
    je SHORT loc_6d3aea
    jmp SHORT loc_6d3ab1
loc_6d3aea:
    mov dword ptr [edi], edx
    mov eax, dword ptr [esp + 08h]
    pop edi
    ret 
loc_6d3af2:
    mov word ptr [edi], dx
    mov eax, dword ptr [esp + 08h]
    mov byte ptr [edi + 02h], 00h
    pop edi
    ret 
loc_6d3aff:
    mov word ptr [edi], dx
    mov eax, dword ptr [esp + 08h]
    pop edi
    ret 
loc_6d3b08:
    mov byte ptr [edi], dl
    mov eax, dword ptr [esp + 08h]
    pop edi
    ret 
END
