#include "ogl_pow.h"

namespace nr::graphics {

// rend_ogl.dll 1005B5BC, 304 bytes. Native x87/register/frame entry.
__declspec(naked) std::int32_t __cdecl ogl_pow_special_1005b5bc(double, double, double*) {
    __asm {
        PUSH ebp
        MOV ebp, esp
        PUSH ecx
        PUSH ecx
        FLD qword ptr [ebp + 08h]
        FCOMP qword ptr [ogl_float_zero_10067440]
        FLD qword ptr [ebp + 08h]
        PUSH esi
        XOR edx, edx
        XOR esi, esi
        FNSTSW ax
        SAHF
        JAE pow_1005b5d9
        FCHS
    pow_1005b5d9:
        FSTP qword ptr [ebp - 08h]
        MOV eax, 07ff00000h
        MOV ecx, 0fff00000h
        CMP dword ptr [ebp + 014h], eax
        JNE pow_1005b61f
        CMP dword ptr [ebp + 010h], edx
        JNE pow_1005b647
        FLD qword ptr [ebp - 08h]
        FCOMP qword ptr [ogl_divide_threshold_10067400]
        FNSTSW ax
        SAHF
        JA pow_1005b663
        FLD qword ptr [ebp - 08h]
        FCOMP qword ptr [ogl_divide_threshold_10067400]
        FNSTSW ax
        SAHF
        JB pow_1005b679
    pow_1005b60c:
        FLD qword ptr [ogl_pow_special_nan_10072c98]
        MOV eax, dword ptr [ebp + 018h]
        PUSH 01h
        POP esi
        FSTP qword ptr [eax]
        JMP pow_1005b6e7
    pow_1005b61f:
        CMP dword ptr [ebp + 014h], ecx
        JNE pow_1005b647
        CMP dword ptr [ebp + 010h], edx
        JNE pow_1005b647
        FLD qword ptr [ebp - 08h]
        FCOMP qword ptr [ogl_divide_threshold_10067400]
        FNSTSW ax
        SAHF
        JA pow_1005b679
        FLD qword ptr [ebp - 08h]
        FCOMP qword ptr [ogl_divide_threshold_10067400]
        FNSTSW ax
        SAHF
        JAE pow_1005b60c
        JMP pow_1005b663
    pow_1005b647:
        CMP dword ptr [ebp + 0ch], eax
        JNE pow_1005b67d
        CMP dword ptr [ebp + 08h], edx
        JNE pow_1005b6e7
        FLD qword ptr [ebp + 010h]
        FCOMP qword ptr [ogl_float_zero_10067440]
        FNSTSW ax
        SAHF
        JBE pow_1005b66b
    pow_1005b663:
        FLD qword ptr [ogl_pow_infinity_10072c90]
        JMP pow_1005b6e2
    pow_1005b66b:
        FLD qword ptr [ebp + 010h]
        FCOMP qword ptr [ogl_float_zero_10067440]
        FNSTSW ax
        SAHF
        JAE pow_1005b6e0
    pow_1005b679:
        FLDZ
        JMP pow_1005b6e2
    pow_1005b67d:
        CMP dword ptr [ebp + 0ch], ecx
        JNE pow_1005b6e7
        CMP dword ptr [ebp + 08h], edx
        JNE pow_1005b6e7
        FLD qword ptr [ebp + 010h]
        PUSH ecx
        PUSH ecx
        FSTP qword ptr [esp]
        CALL ogl_pow_special_parity_1005b6ec
        FLD qword ptr [ebp + 010h]
        FCOMP qword ptr [ogl_float_zero_10067440]
        POP ecx
        POP ecx
        MOV ecx, eax
        FNSTSW ax
        SAHF
        JBE pow_1005b6bb
        FLD qword ptr [ogl_pow_infinity_10072c90]
        CMP ecx, 01h
        JNE pow_1005b6b3
        FCHS
    pow_1005b6b3:
        FSTP qword ptr [ebp + 010h]
        FLD qword ptr [ebp + 010h]
        JMP pow_1005b6e2
    pow_1005b6bb:
        FLD qword ptr [ebp + 010h]
        FCOMP qword ptr [ogl_float_zero_10067440]
        FNSTSW ax
        SAHF
        JAE pow_1005b6e0
        CMP ecx, 01h
        JNE pow_1005b6d6
        FLD qword ptr [ogl_pow_negative_zero_10072cb0]
        JMP pow_1005b6d8
    pow_1005b6d6:
        FLDZ
    pow_1005b6d8:
        FSTP qword ptr [ebp + 010h]
        FLD qword ptr [ebp + 010h]
        JMP pow_1005b6e2
    pow_1005b6e0:
        FLD1
    pow_1005b6e2:
        MOV eax, dword ptr [ebp + 018h]
        FSTP qword ptr [eax]
    pow_1005b6e7:
        MOV eax, esi
        POP esi
        LEAVE
        RET
    }
}

// rend_ogl.dll 1005B6EC, 101 bytes. Native x87/register/frame entry.
__declspec(naked) std::int32_t __cdecl ogl_pow_special_parity_1005b6ec(double) {
    __asm {
        PUSH ebp
        MOV ebp, esp
        PUSH ecx
        PUSH ecx
        FLD qword ptr [ebp + 08h]
        PUSH ecx
        PUSH ecx
        FSTP qword ptr [esp]
        CALL ogl_pow_classify_10061c50
        POP ecx
        TEST al, -070h
        POP ecx
        JNE pow_1005b74d
        FLD qword ptr [ebp + 08h]
        PUSH ecx
        PUSH ecx
        FSTP qword ptr [esp]
        CALL ogl_pow_round_1005da78
        FSTP qword ptr [ebp - 08h]
        FLD qword ptr [ebp - 08h]
        FCOMP qword ptr [ebp + 08h]
        POP ecx
        POP ecx
        FNSTSW ax
        SAHF
        JNE pow_1005b74d
        FLD qword ptr [ebp + 08h]
        FDIV qword ptr [ogl_pow_two_100674e8]
        PUSH ecx
        PUSH ecx
        FSTP qword ptr [ebp + 08h]
        FLD qword ptr [ebp + 08h]
        FSTP qword ptr [esp]
        CALL ogl_pow_round_1005da78
        FCOMP qword ptr [ebp + 08h]
        POP ecx
        POP ecx
        FNSTSW ax
        SAHF
        JNE pow_1005b748
        PUSH 02h
        JMP pow_1005b74a
    pow_1005b748:
        PUSH 01h
    pow_1005b74a:
        POP eax
        LEAVE
        RET
    pow_1005b74d:
        XOR eax, eax
        LEAVE
        RET
    }
}

// rend_ogl.dll 1005DA78, 18 bytes. Native x87/register/frame entry.
__declspec(naked) double __cdecl ogl_pow_round_1005da78(double) {
    __asm {
        PUSH ebp
        MOV ebp, esp
        PUSH ecx
        PUSH ecx
        FLD qword ptr [ebp + 08h]
        FRNDINT
        FSTP qword ptr [ebp - 08h]
        FLD qword ptr [ebp - 08h]
        LEAVE
        RET
    }
}

// rend_ogl.dll 1005DAB3, 90 bytes. Native x87/register/frame entry.
__declspec(naked) std::uint32_t __cdecl ogl_pow_special_type_1005dab3(double) {
    __asm {
        PUSH ebp
        MOV ebp, esp
        XOR edx, edx
        CMP dword ptr [ebp + 0ch], 07ff00000h
        JNE pow_1005daca
        CMP dword ptr [ebp + 08h], edx
        JNE pow_1005dadc
        PUSH 01h
        JMP pow_1005db06
    pow_1005daca:
        CMP dword ptr [ebp + 0ch], 0fff00000h
        JNE pow_1005dadc
        CMP dword ptr [ebp + 08h], edx
        JNE pow_1005dadc
        PUSH 02h
        JMP pow_1005db06
    pow_1005dadc:
        MOV ecx, dword ptr [ebp + 0eh]
        MOV eax, 07ff8h
        AND ecx, eax
        CMP cx, ax
        JNE pow_1005daef
        PUSH 03h
        JMP pow_1005db06
    pow_1005daef:
        CMP cx, 07ff0h
        JNE pow_1005db09
        TEST dword ptr [ebp + 0ch], 07ffffh
        JNE pow_1005db04
        CMP dword ptr [ebp + 08h], edx
        JE pow_1005db09
    pow_1005db04:
        PUSH 04h
    pow_1005db06:
        POP eax
        POP ebp
        RET
    pow_1005db09:
        XOR eax, eax
        POP ebp
        RET
    }
}

// rend_ogl.dll 10061C50, 146 bytes. Native x87/register/frame entry.
__declspec(naked) std::uint32_t __cdecl ogl_pow_classify_10061c50(double) {
    __asm {
        PUSH ebp
        MOV ebp, esp
        MOV eax, dword ptr [ebp + 0eh]
        MOV ecx, 07ff0h
        MOV edx, eax
        AND edx, ecx
        CMP dx, cx
        JNE pow_10061c90
        FLD qword ptr [ebp + 08h]
        PUSH ecx
        PUSH ecx
        FSTP qword ptr [esp]
        CALL ogl_pow_special_type_1005dab3
        POP ecx
        DEC eax
        POP ecx
        JE pow_10061c89
        DEC eax
        JE pow_10061c85
        DEC eax
        JE pow_10061c81
        PUSH 01h
    pow_10061c7e:
        POP eax
        POP ebp
        RET
    pow_10061c81:
        PUSH 02h
        JMP pow_10061c7e
    pow_10061c85:
        PUSH 04h
        JMP pow_10061c7e
    pow_10061c89:
        MOV eax, 0200h
        POP ebp
        RET
    pow_10061c90:
        AND eax, 08000h
        TEST dx, dx
        MOV ecx, eax
        JNE pow_10061cba
        TEST dword ptr [ebp + 0ch], 0fffffh
        JNE pow_10061cab
        CMP dword ptr [ebp + 08h], 00h
        JE pow_10061cba
    pow_10061cab:
        MOV eax, ecx
        NEG eax
        SBB eax, eax
        AND al, -070h
        ADD eax, 080h
        POP ebp
        RET
    pow_10061cba:
        FLD qword ptr [ebp + 08h]
        FCOMP qword ptr [ogl_float_zero_10067440]
        FNSTSW ax
        SAHF
        MOV eax, ecx
        JNE pow_10061cd5
        NEG eax
        SBB eax, eax
        AND al, -020h
        ADD eax, 040h
        POP ebp
        RET
    pow_10061cd5:
        NEG eax
        SBB eax, eax
        AND al, 08h
        ADD eax, 0100h
        POP ebp
        RET
    }
}
}
