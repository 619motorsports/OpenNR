.686p
.model flat
option casemap:none
EXTERN ?material_force_cap_006f6614@physics@nr@@3IB:BYTE
EXTERN ?model_frame_channel_00579e80@core@nr2003@@YAMII@Z:PROC
EXTERN ?model_frame_channel_00579ea0@core@nr2003@@YAMII@Z:PROC
EXTERN ?surface_quarter_006ea50c@physics@nr@@3IB:BYTE
EXTERN ?track_one_006e97d8@physics@nr@@3MB:BYTE
.code
PUBLIC ?solve_material_force_00579f10@physics@nr@@YAXPAX00IIMPBX11MMIMM@Z
?solve_material_force_00579f10@physics@nr@@YAXPAX00IIMPBX11MMIMM@Z PROC
    sub esp, 01ch
    fld dword ptr [esp + 054h]
    fmul dword ptr [esp + 054h]
    mov eax, dword ptr [esp + 024h]
    push ebx
    push esi
    mov esi, dword ptr [esp + 038h]
    push edi
    mov edi, dword ptr [esp + 038h]
    fstp dword ptr [esp + 0ch]
    push esi
    push edi
    mov dword ptr [eax], 00h
    call ?model_frame_channel_00579e80@core@nr2003@@YAMII@Z
    fmul dword ptr [esp + 014h]
    push esi
    push edi
    fmul dword ptr [esp + 068h]
    call ?model_frame_channel_00579ea0@core@nr2003@@YAMII@Z
    fmul dword ptr [esp + 060h]
    mov eax, dword ptr [esp + 054h]
    mov ecx, dword ptr [esp + 03ch]
    push esi
    push edi
    fmul dword ptr [esp + 078h]
    faddp st(1), st
    fst dword ptr [esp + 048h]
    fmul dword ptr [eax]
    fstp dword ptr [ecx]
    fld dword ptr [esp + 048h]
    fmul dword ptr [eax + 04h]
    fstp dword ptr [ecx + 04h]
    fld dword ptr [esp + 048h]
    fmul dword ptr [eax + 08h]
    fstp dword ptr [ecx + 08h]
    call ?model_frame_channel_00579e80@core@nr2003@@YAMII@Z
    fmul dword ptr [esp + 024h]
    mov eax, dword ptr [esp + 064h]
    push esi
    push edi
    fmul dword ptr [esp + 07ch]
    fld st
    fmul dword ptr [eax]
    fstp dword ptr [esp + 030h]
    fld st
    fmul dword ptr [eax + 04h]
    fstp dword ptr [esp + 034h]
    fmul dword ptr [eax + 08h]
    fstp dword ptr [esp + 038h]
    call ?model_frame_channel_00579ea0@core@nr2003@@YAMII@Z
    fmul dword ptr [esp + 074h]
    mov eax, dword ptr [esp + 068h]
    lea ecx, [esp + 03ch]
    lea edx, [esp + 030h]
    add esp, 020h
    fmul dword ptr [esp + 060h]
    mov dword ptr [esp + 060h], ecx
    mov dword ptr [esp + 03ch], edx
    fld st
    fmul dword ptr [eax]
    fstp dword ptr [esp + 01ch]
    fld st
    fmul dword ptr [eax + 04h]
    fstp dword ptr [esp + 020h]
    fmul dword ptr [eax + 08h]
    lea eax, [esp + 010h]
    mov dword ptr [esp + 038h], eax
    fstp dword ptr [esp + 024h]
    mov eax, dword ptr [esp + 038h]
    mov ebx, dword ptr [esp + 03ch]
    mov ecx, dword ptr [esp + 060h]
    fld dword ptr [ebx]
    fadd dword ptr [ecx]
    fld dword ptr [ebx + 04h]
    fadd dword ptr [ecx + 04h]
    fld dword ptr [ebx + 08h]
    fadd dword ptr [ecx + 08h]
    fxch st(2)
    fstp dword ptr [eax]
    fstp dword ptr [eax + 04h]
    fstp dword ptr [eax + 08h]
    fld dword ptr [esp + 018h]
    fmul dword ptr [esp + 018h]
    fld dword ptr [esp + 014h]
    fmul dword ptr [esp + 014h]
    faddp st(1), st
    fld dword ptr [esp + 010h]
    fmul dword ptr [esp + 010h]
    faddp st(1), st
    fsqrt
    fstp dword ptr [esp + 03ch]
    fld dword ptr [esp + 030h]
    fmul dword ptr [esp + 040h]
    fstp dword ptr [esp + 060h]
    mov eax, dword ptr [esp + 060h]
    and eax, 07fffffffh
    mov dword ptr [esp + 038h], eax
    fld dword ptr [esp + 038h]
    fcomp dword ptr [?material_force_cap_006f6614@physics@nr@@3IB]
    mov ecx, dword ptr [esp + 038h]
    mov dword ptr [esp + 060h], ecx
    fnstsw ax
    and eax, 04100h
    jne L0057a06d
    mov dword ptr [esp + 060h], 0471c4000h
L0057a06d:
    fld dword ptr [?track_one_006e97d8@physics@nr@@3MB]
    fld dword ptr [esp + 03ch]
    fcomp dword ptr [esp + 060h]
    fnstsw ax
    and eax, 04100h
    jne L0057a0b4
    fstp st
    fld dword ptr [esp + 060h]
    fdiv dword ptr [esp + 03ch]
    mov edx, dword ptr [esp + 060h]
    mov dword ptr [esp + 03ch], edx
    fld dword ptr [esp + 010h]
    fmul st, st(1)
    fstp dword ptr [esp + 010h]
    fld dword ptr [esp + 014h]
    fmul st, st(1)
    fstp dword ptr [esp + 014h]
    fld dword ptr [esp + 018h]
    fmul st, st(1)
    fstp dword ptr [esp + 018h]
L0057a0b4:
    fmul dword ptr [esp + 0ch]
    mov eax, dword ptr [esp + 034h]
    lea ecx, [esp + 010h]
    mov dword ptr [esp + 060h], ecx
    fmul dword ptr [esp + 05ch]
    fstp dword ptr [eax]
    mov eax, dword ptr [esp + 02ch]
    mov ebx, dword ptr [esp + 02ch]
    mov ecx, dword ptr [esp + 060h]
    fld dword ptr [ebx]
    fadd dword ptr [ecx]
    fld dword ptr [ebx + 04h]
    fadd dword ptr [ecx + 04h]
    fld dword ptr [ebx + 08h]
    fadd dword ptr [ecx + 08h]
    fxch st(2)
    fstp dword ptr [eax]
    fstp dword ptr [eax + 04h]
    fstp dword ptr [eax + 08h]
    mov edx, dword ptr [esp + 030h]
    mov dword ptr [esp + 060h], edx
    mov eax, dword ptr [esp + 060h]
    and eax, 07fffffffh
    mov dword ptr [esp + 05ch], eax
    fld dword ptr [esp + 03ch]
    fmul dword ptr [?surface_quarter_006ea50c@physics@nr@@3IB]
    pop edi
    pop esi
    pop ebx
    fadd dword ptr [esp + 050h]
    add esp, 01ch
    ret
?solve_material_force_00579f10@physics@nr@@YAXPAX00IIMPBX11MMIMM@Z ENDP
END
