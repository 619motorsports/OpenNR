.686p
.model flat
option casemap:none

EXTERN ?material_force_inputs_006f6148@physics@nr@@3PAEA:BYTE
EXTERN ?material_response_inputs_006f6198@physics@nr@@3PAEA:BYTE
EXTERN ?model_frame_channels_00d35928@core@nr2003@@3PAEA:BYTE
EXTERN ?model_frame_channels_00d35a18@core@nr2003@@3PAEA:BYTE
EXTERN ?model_prepare_scalar_00b8f258@core@nr2003@@3PAEA:BYTE
EXTERN ?track_half_006ea44c@physics@nr@@3MB:BYTE
EXTERN ?track_one_006e97d8@physics@nr@@3MB:BYTE

.code
PUBLIC ?initialize_track_materials_00579cd0@physics@nr@@YAXXZ
?initialize_track_materials_00579cd0@physics@nr@@YAXXZ PROC
    fld dword ptr [?model_prepare_scalar_00b8f258@core@nr2003@@3PAEA]
    fmul dword ptr [?track_half_006ea44c@physics@nr@@3MB]
    mov edx, 011h
L00579ce1:
    fld dword ptr [?track_one_006e97d8@physics@nr@@3MB]
    fld dword ptr [?track_one_006e97d8@physics@nr@@3MB]
    cmp edx, 012h
    jne L00579cfc
    fstp st
    fstp st
    fld st
    fld st(1)
    fsqrt
L00579cfc:
    lea ecx, [edx + 4*edx - 055h]
    xor eax, eax
    shl ecx, 04h
L00579d05:
    fld dword ptr [4*edx + ?material_force_inputs_006f6148@physics@nr@@3PAEA]
    fld dword ptr [eax + ?material_force_inputs_006f6148@physics@nr@@3PAEA]
    fld st
    fmul st, st(2)
    add eax, 04h
    cmp eax, 050h
    fmul st, st(4)
    fxch st(1)
    fadd st, st(2)
    fdivp st(1), st
    fstp dword ptr [ecx + eax + ?model_frame_channels_00d35a18@core@nr2003@@3PAEA - 4]
    fstp st
    fld dword ptr [4*edx + ?material_response_inputs_006f6198@physics@nr@@3PAEA]
    fld dword ptr [eax + ?material_response_inputs_006f6198@physics@nr@@3PAEA - 4]
    fld st
    fmul st, st(2)
    fmul st, st(3)
    fxch st(1)
    fadd st, st(2)
    fdivp st(1), st
    fstp dword ptr [ecx + eax + ?model_frame_channels_00d35928@core@nr2003@@3PAEA - 4]
    fstp st
    jl L00579d05
    inc edx
    fstp st
    cmp edx, 014h
    fstp st
    jl L00579ce1
    fstp st
    ret
?initialize_track_materials_00579cd0@physics@nr@@YAXXZ ENDP
END
