#include "ogl_pow.h"

namespace nr::graphics {

// rend_ogl.dll 1005B3D0, 23 bytes. Native x87/register/frame entry.
__declspec(naked) void __cdecl ogl_pow_binary_error_frame_1005b3d0() {
    __asm {
        PUSH ebp
        MOV ebp, esp
        ADD esp, -020h
        MOV dword ptr [ebp - 020h], eax
        MOV eax, dword ptr [ebp + 018h]
        MOV dword ptr [ebp - 010h], eax
        MOV eax, dword ptr [ebp + 01ch]
        MOV dword ptr [ebp - 0ch], eax
        JMP ogl_pow_unary_error_frame_1005b3e7 + 9
    }
}

// rend_ogl.dll 1005B3E7, 60 bytes. Native x87/register/frame entry.
__declspec(naked) void __cdecl ogl_pow_unary_error_frame_1005b3e7() {
    __asm {
        PUSH ebp
        MOV ebp, esp
        ADD esp, -020h
        MOV dword ptr [ebp - 020h], eax
        FSTP qword ptr [ebp - 08h]
        MOV dword ptr [ebp - 01ch], ecx
        MOV eax, dword ptr [ebp + 010h]
        MOV ecx, dword ptr [ebp + 014h]
        MOV dword ptr [ebp - 018h], eax
        MOV dword ptr [ebp - 014h], ecx
        LEA eax, [ebp + 08h]
        LEA ecx, [ebp - 020h]
        PUSH eax
        PUSH ecx
        PUSH edx
        CALL ogl_pow_error_dispatch_10061b80
        ADD esp, 0ch
        FLD qword ptr [ebp - 08h]
        CMP word ptr [ebp + 08h], 027fh
        JE pow_1005b421
        FLDCW word ptr [ebp + 08h]
    pow_1005b421:
        LEAVE
        RET
    }
}

// rend_ogl.dll 1005B430, 21 bytes. Native x87/register/frame entry.
__declspec(naked) void __cdecl ogl_pow_exp2_1005b430() {
    __asm {
        FLD ST(0)
        FRNDINT
        FSUBR ST(1), ST(0)
        FXCH ST(1)
        FCHS
        F2XM1
        FLD1
        FADDP ST(1), ST(0)
        FSCALE
        FSTP ST(1)
        RET
    }
}

// rend_ogl.dll 1005B445, 23 bytes. Native x87/register/frame entry.
__declspec(naked) void __cdecl ogl_pow_set_precision_1005b445() {
    __asm {
        MOV edx, dword ptr [esp + 04h]
        AND edx, 0300h
        OR edx, 07fh
        MOV word ptr [esp + 06h], dx
        FLDCW word ptr [esp + 06h]
        RET
    }
}

// rend_ogl.dll 1005B475, 67 bytes. Native x87/register/frame entry.
__declspec(naked) void __cdecl ogl_pow_load_1005b475() {
    __asm {
        MOV eax, dword ptr [edx + 04h]
        AND eax, 07ff00000h
        CMP eax, 07ff00000h
        JE pow_1005b487
        FLD qword ptr [edx]
        RET
    pow_1005b487:
        MOV eax, dword ptr [edx + 04h]
        SUB esp, 0ah
        OR eax, 07fff0000h
        MOV dword ptr [esp + 06h], eax
        MOV eax, dword ptr [edx + 04h]
        MOV ecx, dword ptr [edx]
        SHLD eax, ecx, 0bh
        SHL ecx, 0bh
        MOV dword ptr [esp + 04h], eax
        MOV dword ptr [esp], ecx
        FLD tbyte ptr [esp]
        ADD esp, 0ah
        TEST eax, 00h
        MOV eax, dword ptr [edx + 04h]
        RET
    }
}

// rend_ogl.dll 1005B4CE, 13 bytes. Native x87/register/frame entry.
__declspec(naked) void __cdecl ogl_pow_control_exit_1005b4ce() {
    __asm {
        CMP word ptr [esp], 027fh
        JE pow_1005b4d9
        FLDCW word ptr [esp]
    pow_1005b4d9:
        POP edx
        RET
    }
}

// rend_ogl.dll 1005B519, 163 bytes. Native x87/register/frame entry.
__declspec(naked) void __cdecl ogl_pow_result_exit_1005b519() {
    __asm {
        SUB esp, 08h
        FST qword ptr [esp]
        MOV eax, dword ptr [esp + 04h]
        ADD esp, 08h
        AND eax, 07ff00000h
        JE pow_1005b56a
        CMP eax, 07ff00000h
        JE pow_1005b593
        MOV ax, word ptr [esp]
        CMP ax, 027fh
        JE pow_1005b568
        AND ax, 020h
        JNE pow_1005b565
        WAIT
        FNSTSW ax
        AND ax, 020h
        JE pow_1005b565
        MOV eax, 08h
    pow_1005b552:
        CMP edx, 01dh
        JE pow_1005b55e
        CALL ogl_pow_unary_error_frame_1005b3e7
        POP edx
        RET
    pow_1005b55e:
        CALL ogl_pow_binary_error_frame_1005b3d0
        POP edx
        RET
    pow_1005b565:
        FLDCW word ptr [esp]
    pow_1005b568:
        POP edx
        RET
    pow_1005b56a:
        FLD qword ptr [ogl_pow_upshift_100674cc]
        FXCH ST(1)
        FSCALE
        FSTP ST(1)
        FLD ST(0)
        FABS
        FCOMP qword ptr [ogl_pow_minimum_100674bc]
        WAIT
        FNSTSW ax
        SAHF
        MOV eax, 04h
        JAE pow_1005b552
        FMUL qword ptr [ogl_pow_underflow_100674dc]
        JMP pow_1005b552
    pow_1005b593:
        FLD qword ptr [ogl_pow_downshift_100674c4]
        FXCH ST(1)
        FSCALE
        FSTP ST(1)
        FLD ST(0)
        FABS
        FCOMP qword ptr [ogl_pow_maximum_100674b4]
        WAIT
        FNSTSW ax
        SAHF
        MOV eax, 03h
        JBE pow_1005b552
        FMUL qword ptr [ogl_pow_overflow_100674d4]
        JMP pow_1005b552
    }
}
}
