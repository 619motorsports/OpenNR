.686p
.model flat
option casemap:none

EXTERN ?crt_fdiv_flag_00f9f1d0@core@nr2003@@3IA:BYTE
EXTERN ?crt_x87_error_dispatch_006d7209@core@nr2003@@YAXHPAXPAG@Z:PROC
EXTERN ?crt_x87_fast_mode_00f9f1cc@core@nr2003@@3HA:BYTE
EXTERN ?crt_x87_matherr_selector_00760470@core@nr2003@@3HA:BYTE
EXTERN ?crt_x87_nan_0075d5a0@core@nr2003@@3PAEA:BYTE
EXTERN _crt_binary_fmod_descriptor_0075cbc0:BYTE
EXTERN _crt_binary_one_0075d5b4:BYTE
EXTERN _crt_binary_pentium_extended_0075d624:BYTE
EXTERN _crt_binary_pentium_mask_0075d5ec:BYTE
EXTERN _crt_binary_pentium_scale_0075d604:BYTE
EXTERN _crt_binary_pentium_scale_0075d60c:BYTE
EXTERN _crt_binary_pentium_scale_0075d61c:BYTE
EXTERN _crt_binary_post_scale_006fff40:BYTE
EXTERN _crt_binary_post_scale_006fff48:BYTE
EXTERN _crt_binary_post_scale_006fff50:BYTE
EXTERN _crt_binary_post_scale_006fff58:BYTE
EXTERN _crt_binary_post_scale_006fff60:BYTE
EXTERN _crt_binary_post_scale_006fff68:BYTE
EXTERN _crt_binary_type_map_0075d5bc:BYTE

.code

; Main 006C522A, 10 bytes. Keep the shared x87 frame.
PUBLIC ?model_render_binary_math_006c522a@network@nr2003@@YAXXZ
?model_render_binary_math_006c522a@network@nr2003@@YAXXZ PROC
native_006c522a:
    mov edx, OFFSET _crt_binary_fmod_descriptor_0075cbc0
native_006c522f:
    jmp NEAR PTR _crt_binary_intrinsic_006cd7e0
?model_render_binary_math_006c522a@network@nr2003@@YAXXZ ENDP

; Main 006C5234, 30 bytes. Keep the shared x87 frame.
PUBLIC _crt_binary_remainder_006c5234
_crt_binary_remainder_006c5234 PROC
native_006c5234:
    fxch st(1)
native_006c5236:
    cmp dword ptr [?crt_fdiv_flag_00f9f1d0@core@nr2003@@3IA], 01h
native_006c523d:
    je native_006c5243
native_006c523f:
    fprem
native_006c5241:
    jmp native_006c5248
native_006c5243:
    call _crt_binary_pentium_remainder_006ce62c
native_006c5248:
    wait
native_006c5249:
    fnstsw ax
native_006c524b:
    wait
native_006c524c:
    sahf
native_006c524d:
    jp native_006c5236
native_006c524f:
    fstp st(1)
native_006c5251:
    DB 0C3h
_crt_binary_remainder_006c5234 ENDP

; Main 006CD7E0, 62 bytes. Keep the shared x87 frame.
PUBLIC _crt_binary_intrinsic_006cd7e0
_crt_binary_intrinsic_006cd7e0 PROC
native_006cd7e0:
    push ebp
native_006cd7e1:
    mov ebp, esp
native_006cd7e3:
    add esp, 0fffffd30h
native_006cd7e9:
    push ebx
native_006cd7ea:
    wait
native_006cd7eb:
    fnstcw word ptr [ebp - 0a4h]
native_006cd7f1:
    wait
native_006cd7f2:
    cmp dword ptr [?crt_x87_matherr_selector_00760470@core@nr2003@@3HA], 00h
native_006cd7f9:
    je native_006cd80f
native_006cd7fb:
    call _crt_binary_classify_006cdab7
native_006cd800:
    or byte ptr [ebp - 02c8h], 03h
native_006cd807:
    call _crt_binary_postdispatch_006cd8aa
native_006cd80c:
    pop ebx
native_006cd80d:
    leave
native_006cd80e:
    DB 0C3h
native_006cd80f:
    fxch st(1)
native_006cd811:
    fst qword ptr [ebp - 086h]
native_006cd817:
    fxch st(1)
native_006cd819:
    fst qword ptr [ebp - 07eh]
native_006cd81c:
    jmp native_006cd7fb
_crt_binary_intrinsic_006cd7e0 ENDP

; Main 006CDAB7, 140 bytes. Keep the shared x87 frame.
PUBLIC _crt_binary_classify_006cdab7
_crt_binary_classify_006cdab7 PROC
native_006cdab7:
    cmp byte ptr [edx + 0eh], 05h
native_006cdabb:
    jne native_006cdace
native_006cdabd:
    mov bx, word ptr [ebp - 0a4h]
native_006cdac4:
    or bh, 02h
native_006cdac7:
    and bh, -02h
native_006cdaca:
    mov bl, 03fh
native_006cdacc:
    jmp native_006cdad2
native_006cdace:
    mov bx, 0133fh
native_006cdad2:
    mov word ptr [ebp - 0a2h], bx
native_006cdad9:
    fldcw word ptr [ebp - 0a2h]
native_006cdadf:
    mov ebx, OFFSET _crt_binary_type_map_0075d5bc
native_006cdae4:
    fxam
native_006cdae6:
    mov dword ptr [ebp - 094h], edx
native_006cdaec:
    wait
native_006cdaed:
    fnstsw word ptr [ebp - 0a0h]
native_006cdaf3:
    mov byte ptr [ebp - 090h], 00h
native_006cdafa:
    fxch st(1)
native_006cdafc:
    mov cl, byte ptr [ebp - 09fh]
native_006cdb02:
    fxam
native_006cdb04:
    wait
native_006cdb05:
    fnstsw word ptr [ebp - 0a0h]
native_006cdb0b:
    fxch st(1)
native_006cdb0d:
    mov ch, byte ptr [ebp - 09fh]
native_006cdb13:
    shl ch, 1
native_006cdb15:
    sar ch, 1
native_006cdb17:
    rol ch, 1
native_006cdb19:
    mov al, ch
native_006cdb1b:
    and al, 0fh
native_006cdb1d:
    xlatb
native_006cdb1e:
    mov ah, al
native_006cdb20:
    shl cl, 1
native_006cdb22:
    sar cl, 1
native_006cdb24:
    rol cl, 1
native_006cdb26:
    mov al, cl
native_006cdb28:
    and al, 0fh
native_006cdb2a:
    xlatb
native_006cdb2b:
    shl ah, 1
native_006cdb2d:
    shl ah, 1
native_006cdb2f:
    or al, ah
native_006cdb31:
    movsx eax, al
native_006cdb34:
    and ecx, 0404h
native_006cdb3a:
    mov ebx, edx
native_006cdb3c:
    add ebx, eax
native_006cdb3e:
    add ebx, 010h
native_006cdb41:
    jmp dword ptr [ebx]
_crt_binary_classify_006cdab7 ENDP

; Main 006CD8AA, 305 bytes. Keep the shared x87 frame.
PUBLIC _crt_binary_postdispatch_006cd8aa
_crt_binary_postdispatch_006cd8aa PROC
native_006cd8aa:
    cmp dword ptr [?crt_x87_fast_mode_00f9f1cc@core@nr2003@@3HA], 00h
native_006cd8b1:
    jne native_006cd8ff
native_006cd8b3:
    fst qword ptr [ebp - 02d0h]
native_006cd8b9:
    mov al, byte ptr [ebp - 090h]
native_006cd8bf:
    or al, al
native_006cd8c1:
    je native_006cd8dd
native_006cd8c3:
    cmp al, -01h
native_006cd8c5:
    je native_006cd907
native_006cd8c7:
    cmp al, -02h
native_006cd8c9:
    je native_006cd907
native_006cd8cb:
    or al, al
native_006cd8cd:
    je native_006cd8ff
native_006cd8cf:
    movsx eax, al
native_006cd8d2:
    mov dword ptr [ebp - 08eh], eax
native_006cd8d8:
    jmp NEAR PTR native_006cd979
native_006cd8dd:
    mov ax, word ptr [ebp - 0a4h]
native_006cd8e4:
    and ax, 020h
native_006cd8e8:
    jne native_006cd8ff
native_006cd8ea:
    wait
native_006cd8eb:
    fnstsw ax
native_006cd8ed:
    and ax, 020h
native_006cd8f1:
    je native_006cd8ff
native_006cd8f3:
    mov dword ptr [ebp - 08eh], 08h
native_006cd8fd:
    jmp native_006cd979
native_006cd8ff:
    fldcw word ptr [ebp - 0a4h]
native_006cd905:
    wait
native_006cd906:
    DB 0C3h
native_006cd907:
    mov ax, word ptr [ebp - 02cah]
native_006cd90e:
    and ax, 07ff0h
native_006cd912:
    or ax, ax
native_006cd915:
    je native_006cd91f
native_006cd917:
    cmp ax, 07ff0h
native_006cd91b:
    je native_006cd94d
native_006cd91d:
    jmp native_006cd8dd
native_006cd91f:
    mov dword ptr [ebp - 08eh], 04h
native_006cd929:
    fld qword ptr [_crt_binary_post_scale_006fff58]
native_006cd92f:
    fxch st(1)
native_006cd931:
    fscale
native_006cd933:
    fstp st(1)
native_006cd935:
    fld st(0)
native_006cd937:
    fabs
native_006cd939:
    fcomp qword ptr [_crt_binary_post_scale_006fff48]
native_006cd93f:
    wait
native_006cd940:
    fnstsw ax
native_006cd942:
    sahf
native_006cd943:
    jae native_006cd979
native_006cd945:
    fmul qword ptr [_crt_binary_post_scale_006fff68]
native_006cd94b:
    jmp native_006cd979
native_006cd94d:
    mov dword ptr [ebp - 08eh], 03h
native_006cd957:
    fld qword ptr [_crt_binary_post_scale_006fff50]
native_006cd95d:
    fxch st(1)
native_006cd95f:
    fscale
native_006cd961:
    fstp st(1)
native_006cd963:
    fld st(0)
native_006cd965:
    fabs
native_006cd967:
    fcomp qword ptr [_crt_binary_post_scale_006fff40]
native_006cd96d:
    wait
native_006cd96e:
    fnstsw ax
native_006cd970:
    sahf
native_006cd971:
    jbe native_006cd979
native_006cd973:
    fmul qword ptr [_crt_binary_post_scale_006fff60]
native_006cd979:
    push esi
native_006cd97a:
    push edi
native_006cd97b:
    mov ebx, dword ptr [ebp - 094h]
native_006cd981:
    inc ebx
native_006cd982:
    mov dword ptr [ebp - 08ah], ebx
native_006cd988:
    test byte ptr [ebp - 02c8h], 01h
native_006cd98f:
    jne native_006cd9ab
native_006cd991:
    cld
native_006cd992:
    lea esi, [ebp + 08h]
native_006cd995:
    lea edi, [ebp - 086h]
native_006cd99b:
    movsd dword ptr es:[edi], dword ptr [esi]
native_006cd99c:
    movsd dword ptr es:[edi], dword ptr [esi]
native_006cd99d:
    cmp byte ptr [ebx + 0ch], 01h
native_006cd9a1:
    je native_006cd9ab
native_006cd9a3:
    lea esi, [ebp + 010h]
native_006cd9a6:
    lea edi, [ebp - 07eh]
native_006cd9a9:
    movsd dword ptr es:[edi], dword ptr [esi]
native_006cd9aa:
    movsd dword ptr es:[edi], dword ptr [esi]
native_006cd9ab:
    fstp qword ptr [ebp - 076h]
native_006cd9ae:
    lea eax, [ebp - 08eh]
native_006cd9b4:
    lea ebx, [ebp - 0a4h]
native_006cd9ba:
    push ebx
native_006cd9bb:
    push eax
native_006cd9bc:
    mov ebx, dword ptr [ebp - 094h]
native_006cd9c2:
    mov al, byte ptr [ebx + 0eh]
native_006cd9c5:
    movsx eax, al
native_006cd9c8:
    push eax
native_006cd9c9:
    call ?crt_x87_error_dispatch_006d7209@core@nr2003@@YAXHPAXPAG@Z
native_006cd9ce:
    add esp, 0ch
native_006cd9d1:
    pop edi
native_006cd9d2:
    pop esi
native_006cd9d3:
    fld qword ptr [ebp - 076h]
native_006cd9d6:
    jmp NEAR PTR native_006cd8ff
_crt_binary_postdispatch_006cd8aa ENDP

; Main 006CDB54, 7 bytes. Keep the shared x87 frame.
PUBLIC _crt_binary_zero_006cdb54
_crt_binary_zero_006cdb54 PROC
native_006cdb54:
    fstp st(0)
native_006cdb56:
    fstp st(0)
native_006cdb58:
    fldz
native_006cdb5a:
    DB 0C3h
_crt_binary_zero_006cdb54 ENDP

; Main 006CDB8D, 42 bytes. Keep the shared x87 frame.
PUBLIC _crt_binary_nan_swap_006cdb8d
_crt_binary_nan_swap_006cdb8d PROC
native_006cdb8d:
    fxch st(1)
native_006cdb8f:
    fstp tbyte ptr [ebp - 09eh]
native_006cdb95:
    fld tbyte ptr [ebp - 09eh]
native_006cdb9b:
    test byte ptr [ebp - 097h], 040h
native_006cdba2:
    je native_006cdbad
native_006cdba4:
    mov byte ptr [ebp - 090h], 07h
native_006cdbab:
    jmp native_006cdbb4
native_006cdbad:
    mov byte ptr [ebp - 090h], 01h
native_006cdbb4:
    faddp st(1), st
native_006cdbb6:
    DB 0C3h
_crt_binary_nan_swap_006cdb8d ENDP

; Main 006CDBB7, 63 bytes. Keep the shared x87 frame.
PUBLIC _crt_binary_nan_pair_006cdbb7
_crt_binary_nan_pair_006cdbb7 PROC
native_006cdbb7:
    fstp tbyte ptr [ebp - 09eh]
native_006cdbbd:
    fld tbyte ptr [ebp - 09eh]
native_006cdbc3:
    test byte ptr [ebp - 097h], 040h
native_006cdbca:
    je native_006cdbec
native_006cdbcc:
    fxch st(1)
native_006cdbce:
    fstp tbyte ptr [ebp - 09eh]
native_006cdbd4:
    fld tbyte ptr [ebp - 09eh]
native_006cdbda:
    test byte ptr [ebp - 097h], 040h
native_006cdbe1:
    je native_006cdbec
native_006cdbe3:
    mov byte ptr [ebp - 090h], 07h
native_006cdbea:
    jmp native_006cdbf3
native_006cdbec:
    mov byte ptr [ebp - 090h], 01h
native_006cdbf3:
    faddp st(1), st
native_006cdbf5:
    DB 0C3h
_crt_binary_nan_pair_006cdbb7 ENDP

; Main 006CDBF6, 29 bytes. Keep the shared x87 frame.
PUBLIC _crt_binary_indefinite_006cdbf6
_crt_binary_indefinite_006cdbf6 PROC
native_006cdbf6:
    fstp st(0)
native_006cdbf8:
    fstp st(0)
native_006cdbfa:
    fld tbyte ptr [?crt_x87_nan_0075d5a0@core@nr2003@@3PAEA]
native_006cdc00:
    cmp byte ptr [ebp - 090h], 00h
native_006cdc07:
    jg native_006cdc10
native_006cdc09:
    mov byte ptr [ebp - 090h], 01h
native_006cdc10:
    or cl, cl
native_006cdc12:
    DB 0C3h
_crt_binary_indefinite_006cdbf6 ENDP

; Main 006CE62C, 178 bytes. Keep the shared x87 frame.
PUBLIC _crt_binary_pentium_remainder_006ce62c
_crt_binary_pentium_remainder_006ce62c PROC
native_006ce62c:
    push edx
native_006ce62d:
    sub esp, 030h
native_006ce630:
    fstp tbyte ptr [esp + 018h]
native_006ce634:
    fstp tbyte ptr [esp]
native_006ce637:
    xor edx, edx
native_006ce639:
    mov eax, dword ptr [esp + 06h]
native_006ce63d:
    test eax, 07fff0000h
native_006ce642:
    je native_006ce64e
native_006ce644:
    call _crt_binary_pentium_kernel_006ce426
native_006ce649:
    add esp, 030h
native_006ce64c:
    pop edx
native_006ce64d:
    DB 0C3h
native_006ce64e:
    fld tbyte ptr [esp]
native_006ce651:
    fld tbyte ptr [esp + 018h]
native_006ce655:
    mov eax, dword ptr [esp]
native_006ce658:
    or eax, dword ptr [esp + 04h]
native_006ce65c:
    je native_006ce6d7
native_006ce65e:
    fxch st(1)
native_006ce660:
    fstp tbyte ptr [esp + 0ch]
native_006ce664:
    fld tbyte ptr [esp]
native_006ce667:
    fxch st(1)
native_006ce669:
    or edx, 02h
native_006ce66c:
    fnstcw word ptr [esp + 024h]
native_006ce670:
    mov eax, dword ptr [esp + 024h]
native_006ce674:
    or eax, 033fh
native_006ce679:
    mov dword ptr [esp + 028h], eax
native_006ce67d:
    fldcw word ptr [esp + 028h]
native_006ce681:
    mov eax, dword ptr [esp + 020h]
native_006ce685:
    and eax, 07fffh
native_006ce68a:
    cmp eax, 07fbeh
native_006ce68f:
    ja native_006ce6a9
native_006ce691:
    or edx, 01h
native_006ce694:
    fmul qword ptr [_crt_binary_pentium_scale_0075d604]
native_006ce69a:
    fstp tbyte ptr [esp + 018h]
native_006ce69e:
    fmul qword ptr [_crt_binary_pentium_scale_0075d604]
native_006ce6a4:
    fstp tbyte ptr [esp]
native_006ce6a7:
    jmp native_006ce6c9
native_006ce6a9:
    fnstcw word ptr [esp + 024h]
native_006ce6ad:
    mov eax, dword ptr [esp + 024h]
native_006ce6b1:
    or eax, 0300h
native_006ce6b6:
    mov dword ptr [esp + 028h], eax
native_006ce6ba:
    fldcw word ptr [esp + 028h]
native_006ce6be:
    fstp st(0)
native_006ce6c0:
    fmul qword ptr [_crt_binary_pentium_scale_0075d604]
native_006ce6c6:
    fstp tbyte ptr [esp]
native_006ce6c9:
    fldcw word ptr [esp + 024h]
native_006ce6cd:
    call _crt_binary_pentium_kernel_006ce426
native_006ce6d2:
    add esp, 030h
native_006ce6d5:
    pop edx
native_006ce6d6:
    DB 0C3h
native_006ce6d7:
    fprem
native_006ce6d9:
    add esp, 030h
native_006ce6dc:
    pop edx
native_006ce6dd:
    DB 0C3h
_crt_binary_pentium_remainder_006ce62c ENDP

; Main 006CE426, 518 bytes. Keep the shared x87 frame.
PUBLIC _crt_binary_pentium_kernel_006ce426
_crt_binary_pentium_kernel_006ce426 PROC
native_006ce426:
    push eax
native_006ce427:
    push ebx
native_006ce428:
    push ecx
native_006ce429:
    mov eax, dword ptr [esp + 016h]
native_006ce42d:
    xor eax, 0700h
native_006ce432:
    test eax, 0700h
native_006ce437:
    jne native_006ce5c0
native_006ce43d:
    shr eax, 0bh
native_006ce440:
    and eax, 0fh
native_006ce443:
    cmp byte ptr [eax + _crt_binary_pentium_mask_0075d5ec], 00h
native_006ce44a:
    je native_006ce5c0
native_006ce450:
    mov eax, dword ptr [esp + 016h]
native_006ce454:
    and eax, 07fff0000h
native_006ce459:
    cmp eax, 07fff0000h
native_006ce45e:
    je native_006ce5c0
native_006ce464:
    mov eax, dword ptr [esp + 02eh]
native_006ce468:
    and eax, 07fff0000h
native_006ce46d:
    je native_006ce5c0
native_006ce473:
    cmp eax, 07fff0000h
native_006ce478:
    je native_006ce5c0
native_006ce47e:
    mov eax, dword ptr [esp + 02ch]
native_006ce482:
    add eax, eax
native_006ce484:
    jne native_006ce5c0
native_006ce48a:
    mov eax, dword ptr [esp + 014h]
native_006ce48e:
    add eax, eax
native_006ce490:
    jne native_006ce5c0
native_006ce496:
    mov eax, dword ptr [esp + 018h]
native_006ce49a:
    and eax, 07fffh
native_006ce49f:
    add eax, 03fh
native_006ce4a2:
    mov ebx, dword ptr [esp + 030h]
native_006ce4a6:
    and ebx, 07fffh
native_006ce4ac:
    sub ebx, eax
native_006ce4ae:
    ja native_006ce50e
native_006ce4b0:
    mov eax, dword ptr [esp + 018h]
native_006ce4b4:
    and eax, 07fffh
native_006ce4b9:
    add eax, 0ah
native_006ce4bc:
    mov ebx, dword ptr [esp + 030h]
native_006ce4c0:
    and ebx, 07fffh
native_006ce4c6:
    sub ebx, eax
native_006ce4c8:
    js native_006ce5c0
native_006ce4ce:
    fld tbyte ptr [esp + 028h]
native_006ce4d2:
    mov eax, dword ptr [esp + 018h]
native_006ce4d6:
    mov ebx, dword ptr [esp + 030h]
native_006ce4da:
    and ebx, 07fffh
native_006ce4e0:
    mov ecx, ebx
native_006ce4e2:
    sub ebx, eax
native_006ce4e4:
    and ebx, 07h
native_006ce4e7:
    or ebx, 04h
native_006ce4ea:
    sub ecx, ebx
native_006ce4ec:
    mov ebx, eax
native_006ce4ee:
    and ebx, 08000h
native_006ce4f4:
    or ecx, ebx
native_006ce4f6:
    mov dword ptr [esp + 018h], ecx
native_006ce4fa:
    fld tbyte ptr [esp + 010h]
native_006ce4fe:
    mov dword ptr [esp + 018h], eax
native_006ce502:
    fxch st(1)
native_006ce504:
    fprem
native_006ce506:
    fstp tbyte ptr [esp + 028h]
native_006ce50a:
    fstp st(0)
native_006ce50c:
    jmp native_006ce4b0
native_006ce50e:
    test edx, 02h
native_006ce514:
    jne native_006ce51e
native_006ce516:
    fld tbyte ptr [esp + 010h]
native_006ce51a:
    fstp tbyte ptr [esp + 01ch]
native_006ce51e:
    fnstcw word ptr [esp + 034h]
native_006ce522:
    mov eax, dword ptr [esp + 034h]
native_006ce526:
    or eax, 033fh
native_006ce52b:
    mov dword ptr [esp + 038h], eax
native_006ce52f:
    fldcw word ptr [esp + 038h]
native_006ce533:
    mov eax, dword ptr [esp + 018h]
native_006ce537:
    and eax, 07fffh
native_006ce53c:
    mov ebx, dword ptr [esp + 030h]
native_006ce540:
    and ebx, 07fffh
native_006ce546:
    sub ebx, eax
native_006ce548:
    and ebx, 03fh
native_006ce54b:
    or ebx, 020h
native_006ce54e:
    add ebx, 01h
native_006ce551:
    mov ecx, ebx
native_006ce553:
    mov eax, dword ptr [esp + 018h]
native_006ce557:
    mov ebx, dword ptr [esp + 030h]
native_006ce55b:
    and ebx, 07fffh
native_006ce561:
    and eax, 08000h
native_006ce566:
    or ebx, eax
native_006ce568:
    mov dword ptr [esp + 018h], ebx
native_006ce56c:
    fld tbyte ptr [esp + 010h]
native_006ce570:
    fabs
native_006ce572:
    fld tbyte ptr [esp + 028h]
native_006ce576:
    fabs
native_006ce578:
    fcom st(1)
native_006ce57a:
    fnstsw ax
native_006ce57c:
    and eax, 0100h
native_006ce581:
    jne native_006ce585
native_006ce583:
    fsub st(0), st(1)
native_006ce585:
    fxch st(1)
native_006ce587:
    fmul qword ptr [_crt_binary_pentium_scale_0075d61c]
native_006ce58d:
    fxch st(1)
native_006ce58f:
    sub ecx, 01h
native_006ce592:
    jne native_006ce578
native_006ce594:
    mov ebx, dword ptr [esp + 030h]
native_006ce598:
    fstp tbyte ptr [esp + 028h]
native_006ce59c:
    fstp st(0)
native_006ce59e:
    fld tbyte ptr [esp + 01ch]
native_006ce5a2:
    fld tbyte ptr [_crt_binary_pentium_extended_0075d624]
native_006ce5a8:
    fprem
native_006ce5aa:
    fstp st(0)
native_006ce5ac:
    fld tbyte ptr [esp + 028h]
native_006ce5b0:
    fldcw word ptr [esp + 034h]
native_006ce5b4:
    and ebx, 08000h
native_006ce5ba:
    je native_006ce5ca
native_006ce5bc:
    fchs
native_006ce5be:
    jmp native_006ce5ca
native_006ce5c0:
    fld tbyte ptr [esp + 010h]
native_006ce5c4:
    fld tbyte ptr [esp + 028h]
native_006ce5c8:
    fprem
native_006ce5ca:
    test edx, 03h
native_006ce5d0:
    je native_006ce628
native_006ce5d2:
    fnstsw word ptr [esp + 03ch]
native_006ce5d6:
    test edx, 01h
native_006ce5dc:
    je native_006ce5fd
native_006ce5de:
    fnstcw word ptr [esp + 034h]
native_006ce5e2:
    mov eax, dword ptr [esp + 034h]
native_006ce5e6:
    or eax, 0300h
native_006ce5eb:
    mov dword ptr [esp + 038h], eax
native_006ce5ef:
    fldcw word ptr [esp + 038h]
native_006ce5f3:
    fmul qword ptr [_crt_binary_pentium_scale_0075d60c]
native_006ce5f9:
    fldcw word ptr [esp + 034h]
native_006ce5fd:
    mov eax, dword ptr [esp + 03ch]
native_006ce601:
    fxch st(1)
native_006ce603:
    fstp st(0)
native_006ce605:
    fld tbyte ptr [esp + 01ch]
native_006ce609:
    fxch st(1)
native_006ce60b:
    and eax, 04300h
native_006ce610:
    sub esp, 01ch
native_006ce613:
    fnstenv [esp]
native_006ce616:
    and dword ptr [esp + 04h], 0bcffh
native_006ce61e:
    or dword ptr [esp + 04h], eax
native_006ce622:
    fldenv [esp]
native_006ce625:
    add esp, 01ch
native_006ce628:
    pop ecx
native_006ce629:
    pop ebx
native_006ce62a:
    pop eax
native_006ce62b:
    DB 0C3h
_crt_binary_pentium_kernel_006ce426 ENDP
END
