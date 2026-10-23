#include "ogl_pow.h"

namespace nr::graphics {

// rend_ogl.dll 10059662, 467 bytes. Native x87/register/frame entry.
__declspec(naked) void __cdecl ogl_x87_power_kernel_10059662() {
    __asm {
        MOV ecx, eax
        PUSH eax
        WAIT
        FNSTCW word ptr [esp]
        CMP word ptr [esp], 027fh
        JE pow_10059676
        CALL ogl_pow_set_precision_1005b445
    pow_10059676:
        AND ecx, 07ff00000h
        LEA edx, [esp + 08h]
        CMP ecx, 07ff00000h
        JE pow_10059729
        CALL ogl_pow_load_1005b475
        JE pow_10059725
        TEST eax, 07ff00000h
        JE pow_10059798
    pow_100596a2:
        MOV cl, byte ptr [esp + 0fh]
        AND cl, -080h
        JNE pow_10059810
    pow_100596af:
        FYL2X
        CALL ogl_pow_exp2_1005b430
        CMP cl, 01h
        JNE pow_100596bd
        FCHS
    pow_100596bd:
        CMP dword ptr [ogl_pow_fast_mode_1017a978], 00h
        JNE ogl_pow_control_exit_1005b4ce
        LEA ecx, [ogl_pow_name_100724c8]
        MOV edx, 01dh
        JMP ogl_pow_result_exit_1005b519
    pow_100596da:
        CMP dword ptr [ogl_pow_fast_mode_1017a978], 00h
        JNE ogl_pow_control_exit_1005b4ce
        LEA ecx, [ogl_pow_name_100724c8]
        MOV edx, 01dh
        CALL ogl_pow_binary_error_frame_1005b3d0
        POP edx
        RET
    pow_100596f9:
        LEA edx, [esp + 08h]
        CALL ogl_pow_load_1005b475
        TEST byte ptr [esp + 016h], 08h
        JNE pow_1005970c
        INC ecx
        JMP pow_1005973f
    pow_1005970c:
        FADDP ST(1), ST(0)
        MOV eax, 01h
        JMP pow_100596da
    pow_10059715:
        TEST byte ptr [esp + 0eh], 08h
        JNE pow_1005970c
    pow_1005971c:
        FADDP ST(1), ST(0)
        MOV eax, 07h
        JMP pow_100596da
    pow_10059725:
        XOR ecx, ecx
        JMP pow_1005973f
    pow_10059729:
        XOR ecx, ecx
        AND eax, 0fffffh
        OR eax, dword ptr [esp + 010h]
        JNE pow_100596f9
        LEA edx, [esp + 08h]
        CALL ogl_pow_load_1005b475
    pow_1005973f:
        MOV eax, dword ptr [esp + 0ch]
        MOV edx, eax
        AND eax, 07ff00000h
        AND edx, 0fffffh
        CMP eax, 07ff00000h
        JNE pow_1005975d
        OR edx, dword ptr [esp + 08h]
        JNE pow_10059715
    pow_1005975d:
        TEST ecx, ecx
        JNE pow_1005971c
        SUB esp, 074h
        MOV ecx, esp
        PUSH ecx
        SUB esp, 010h
        FSTP qword ptr [esp]
        FSTP qword ptr [esp + 08h]
        WAIT
        FNSAVE [ecx + 08h]
        CALL ogl_pow_special_1005b5bc
        ADD esp, 010h
        POP ecx
        FRSTOR [ecx + 08h]
        FLD qword ptr [ecx]
        ADD esp, 074h
        TEST eax, eax
        JE ogl_pow_control_exit_1005b4ce
        MOV eax, 01h
        JMP pow_100596da
    pow_10059798:
        MOV eax, dword ptr [esp + 0ch]
        AND eax, 0fffffh
        OR eax, dword ptr [esp + 08h]
        JNE pow_100596a2
        FSTP ST(0)
        MOV eax, dword ptr [esp + 014h]
        TEST eax, 07ff00000h
        JE pow_100597f5
        CALL ogl_pow_x87_parity_10059835
        MOV ch, byte ptr [esp + 0fh]
        SHR ch, 07h
        TEST dword ptr [esp + 017h], 080h
        JE pow_100597e4
        FLD tbyte ptr [ogl_pow_pole_10072810]
        TEST ch, cl
        JE pow_100597da
        FCHS
    pow_100597da:
        MOV eax, 02h
        JMP pow_100596da
    pow_100597e4:
        FLDZ
        TEST ch, cl
        JE ogl_pow_control_exit_1005b4ce
        FCHS
        JMP ogl_pow_control_exit_1005b4ce
    pow_100597f5:
        FSTP ST(0)
        AND eax, 0fffffh
        OR eax, dword ptr [esp + 010h]
        JNE pow_10059809
        FLD1
        JMP ogl_pow_control_exit_1005b4ce
    pow_10059809:
        FLDZ
        JMP ogl_pow_control_exit_1005b4ce
    pow_10059810:
        FLD ST(1)
        CALL ogl_pow_x87_parity_10059835
        FCHS
        TEST cl, cl
        JNE pow_100596af
        FSTP ST(0)
        FSTP ST(0)
        FLD tbyte ptr [ogl_pow_nan_10072870]
        MOV eax, 01h
        JMP pow_100596da
    }
}

// rend_ogl.dll 10059835, 40 bytes. Native x87/register/frame entry.
__declspec(naked) void __cdecl ogl_pow_x87_parity_10059835() {
    __asm {
        FLD ST(0)
        FRNDINT
        FCOMP ST(1)
        MOV cl, 00h
        WAIT
        FNSTSW ax
        SAHF
        JNE pow_1005985a
        FMUL qword ptr [ogl_pow_half_100724c0]
        INC cl
        FLD ST(0)
        FRNDINT
        FCOMPP
        WAIT
        FNSTSW ax
        SAHF
        JNE pow_10059859
        INC cl
    pow_10059859:
        RET
    pow_1005985a:
        FSTP ST(0)
        RET
    }
}
}
