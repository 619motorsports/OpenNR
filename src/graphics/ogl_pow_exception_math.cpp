#include "ogl_pow_errors.h"
#include <Windows.h>

namespace nr::graphics {

// rend_ogl.dll 1005D75F, 535 bytes. Retain native register/flags and published frames.
__declspec(naked) std::uint32_t __cdecl ogl_pow_handle_masked_1005d75f(std::uint32_t, double*, std::uint32_t) {
    __asm {
        PUSH ebp
        MOV ebp, esp
        SUB esp, 0ch
        MOV eax, dword ptr [ebp + 08h]
        PUSH ebx
        PUSH edi
        MOV edi, eax
        AND edi, 01fh
        PUSH 01h
        TEST al, 08h
        POP ebx
        JE error_1005d78a
        TEST byte ptr [ebp + 010h], bl
        JE error_1005d78a
        PUSH ebx
        CALL ogl_pow_raise_flags_1005dc0e
        POP ecx
        AND edi, -09h
        JMP error_1005d954
    error_1005d78a:
        TEST al, 04h
        JE error_1005d7a4
        TEST byte ptr [ebp + 010h], 04h
        JE error_1005d7a4
        PUSH 04h
        CALL ogl_pow_raise_flags_1005dc0e
        POP ecx
        AND edi, -05h
        JMP error_1005d954
    error_1005d7a4:
        TEST bl, al
        JE error_1005d87e
        TEST byte ptr [ebp + 010h], 08h
        JE error_1005d87e
        PUSH 08h
        CALL ogl_pow_raise_flags_1005dc0e
        POP ecx
        MOV eax, 0c00h
        MOV ecx, dword ptr [ebp + 010h]
        AND ecx, eax
        JE error_1005d856
        CMP ecx, 0400h
        JE error_1005d82e
        CMP ecx, 0800h
        JE error_1005d806
        CMP ecx, eax
        JNE error_1005d876
        MOV ecx, dword ptr [ebp + 0ch]
        FLD qword ptr [ecx]
        FCOMP qword ptr [ogl_float_zero_10067440]
        FLD qword ptr [ogl_pow_exception_maximum_10072ca0]
        FNSTSW ax
        SAHF
        JA error_1005d7fe
        FCHS
    error_1005d7fe:
        FSTP qword ptr [ebp - 0ch]
        FLD qword ptr [ebp - 0ch]
        JMP error_1005d874
    error_1005d806:
        MOV ecx, dword ptr [ebp + 0ch]
        FLD qword ptr [ecx]
        FCOMP qword ptr [ogl_float_zero_10067440]
        FNSTSW ax
        SAHF
        JBE error_1005d81e
        FLD qword ptr [ogl_pow_infinity_10072c90]
        JMP error_1005d826
    error_1005d81e:
        FLD qword ptr [ogl_pow_exception_maximum_10072ca0]
        FCHS
    error_1005d826:
        FSTP qword ptr [ebp - 0ch]
        FLD qword ptr [ebp - 0ch]
        JMP error_1005d874
    error_1005d82e:
        MOV ecx, dword ptr [ebp + 0ch]
        FLD qword ptr [ecx]
        FCOMP qword ptr [ogl_float_zero_10067440]
        FNSTSW ax
        SAHF
        JBE error_1005d846
        FLD qword ptr [ogl_pow_exception_maximum_10072ca0]
        JMP error_1005d84e
    error_1005d846:
        FLD qword ptr [ogl_pow_infinity_10072c90]
        FCHS
    error_1005d84e:
        FSTP qword ptr [ebp - 0ch]
        FLD qword ptr [ebp - 0ch]
        JMP error_1005d874
    error_1005d856:
        MOV ecx, dword ptr [ebp + 0ch]
        FLD qword ptr [ecx]
        FCOMP qword ptr [ogl_float_zero_10067440]
        FLD qword ptr [ogl_pow_infinity_10072c90]
        FNSTSW ax
        SAHF
        JA error_1005d86e
        FCHS
    error_1005d86e:
        FSTP qword ptr [ebp - 0ch]
        FLD qword ptr [ebp - 0ch]
    error_1005d874:
        FSTP qword ptr [ecx]
    error_1005d876:
        AND edi, -02h
        JMP error_1005d954
    error_1005d87e:
        TEST al, 02h
        JE error_1005d954
        TEST byte ptr [ebp + 010h], 010h
        JE error_1005d954
        PUSH esi
        XOR esi, esi
        TEST al, 010h
        JE error_1005d899
        MOV esi, ebx
    error_1005d899:
        MOV eax, dword ptr [ebp + 0ch]
        FLD qword ptr [eax]
        FSTP qword ptr [ebp - 0ch]
        FLD qword ptr [ebp - 0ch]
        FCOMP qword ptr [ogl_float_zero_10067440]
        FNSTSW ax
        SAHF
        JE error_1005d942
        FLD qword ptr [ebp - 0ch]
        LEA eax, [ebp - 04h]
        PUSH eax
        PUSH ecx
        PUSH ecx
        FSTP qword ptr [esp]
        CALL ogl_pow_decompose_1005db0d
        MOV eax, dword ptr [ebp - 04h]
        ADD esp, 0ch
        FSTP qword ptr [ebp - 0ch]
        LEA ecx, [eax - 0600h]
        CMP ecx, 0fffffbceh
        JGE error_1005d8e4
        FLDZ
        MOV esi, ebx
        FSTP qword ptr [ebp - 0ch]
        JMP error_1005d938
    error_1005d8e4:
        FLD qword ptr [ebp - 0ch]
        FCOMP qword ptr [ogl_float_zero_10067440]
        FNSTSW ax
        SAHF
        JAE error_1005d8f6
        MOV edx, ebx
        JMP error_1005d8f8
    error_1005d8f6:
        XOR edx, edx
    error_1005d8f8:
        MOV al, byte ptr [ebp - 06h]
        AND eax, 0fh
        OR al, 010h
        MOV word ptr [ebp - 06h], ax
        MOV eax, 0fffffc03h
        CMP ecx, eax
        JGE error_1005d92c
        SUB eax, ecx
    error_1005d90f:
        TEST byte ptr [ebp - 0ch], bl
        JE error_1005d91a
        TEST esi, esi
        JNE error_1005d91a
        MOV esi, ebx
    error_1005d91a:
        SHR dword ptr [ebp - 0ch], 1
        TEST byte ptr [ebp - 08h], bl
        JE error_1005d926
        OR byte ptr [ebp - 09h], -080h
    error_1005d926:
        SHR dword ptr [ebp - 08h], 1
        DEC eax
        JNE error_1005d90f
    error_1005d92c:
        TEST edx, edx
        JE error_1005d938
        FLD qword ptr [ebp - 0ch]
        FCHS
        FSTP qword ptr [ebp - 0ch]
    error_1005d938:
        FLD qword ptr [ebp - 0ch]
        MOV eax, dword ptr [ebp + 0ch]
        FSTP qword ptr [eax]
        JMP error_1005d944
    error_1005d942:
        MOV esi, ebx
    error_1005d944:
        TEST esi, esi
        POP esi
        JE error_1005d951
        PUSH 010h
        CALL ogl_pow_raise_flags_1005dc0e
        POP ecx
    error_1005d951:
        AND edi, -03h
    error_1005d954:
        TEST byte ptr [ebp + 08h], 010h
        JE error_1005d96b
        TEST byte ptr [ebp + 010h], 020h
        JE error_1005d96b
        PUSH 020h
        CALL ogl_pow_raise_flags_1005dc0e
        POP ecx
        AND edi, -011h
    error_1005d96b:
        XOR eax, eax
        TEST edi, edi
        POP edi
        POP ebx
        SETE al
        LEAVE
        RET
    }
}

// rend_ogl.dll 1005DBEB, 35 bytes. Retain native register/flags and published frames.
__declspec(naked) std::int32_t __cdecl ogl_pow_control_1005dbeb(std::uint32_t, std::uint32_t) {
    __asm {
        PUSH ebp
        MOV ebp, esp
        PUSH ecx
        WAIT
        FNSTCW word ptr [ebp - 04h]
        MOV eax, dword ptr [ebp + 0ch]
        MOV ecx, eax
        AND eax, dword ptr [ebp + 08h]
        NOT ecx
        AND ecx, dword ptr [ebp - 04h]
        OR ecx, eax
        MOV dword ptr [ebp + 0ch], ecx
        FLDCW word ptr [ebp + 0ch]
        MOVSX eax, word ptr [ebp - 04h]
        LEAVE
        RET
    }
}

// rend_ogl.dll 1005DBCE, 14 bytes. Retain native register/flags and published frames.
__declspec(naked) std::int32_t __cdecl ogl_pow_status_1005dbce() {
    __asm {
        PUSH ebp
        MOV ebp, esp
        PUSH ecx
        WAIT
        FNSTSW word ptr [ebp - 02h]
        MOVSX eax, word ptr [ebp - 02h]
        LEAVE
        RET
    }
}

// rend_ogl.dll 1005DBDC, 15 bytes. Retain native register/flags and published frames.
__declspec(naked) std::int32_t __cdecl ogl_pow_clear_status_1005dbdc() {
    __asm {
        PUSH ebp
        MOV ebp, esp
        PUSH ecx
        FNSTSW word ptr [ebp - 02h]
        FNCLEX
        MOVSX eax, word ptr [ebp - 02h]
        LEAVE
        RET
    }
}

// rend_ogl.dll 1005DB0D, 193 bytes. Retain native register/flags and published frames.
__declspec(naked) double __cdecl ogl_pow_decompose_1005db0d(double, std::int32_t*) {
    __asm {
        PUSH ebp
        MOV ebp, esp
        PUSH ecx
        PUSH ecx
        FLD qword ptr [ebp + 08h]
        FCOMP qword ptr [ogl_float_zero_10067440]
        PUSH esi
        FNSTSW ax
        SAHF
        JNE error_1005db2d
        FLDZ
        XOR esi, esi
        FSTP qword ptr [ebp - 08h]
        JMP error_1005dbc3
    error_1005db2d:
        XOR ecx, ecx
        TEST word ptr [ebp + 0eh], 07ff0h
        JNE error_1005db9c
        TEST dword ptr [ebp + 0ch], 0fffffh
        JNE error_1005db45
        CMP dword ptr [ebp + 08h], ecx
        JE error_1005db9c
    error_1005db45:
        FLD qword ptr [ebp + 08h]
        FCOMP qword ptr [ogl_float_zero_10067440]
        MOV esi, 0fffffc03h
        FNSTSW ax
        SAHF
        JAE error_1005db5d
        PUSH 01h
        POP eax
        JMP error_1005db5f
    error_1005db5d:
        XOR eax, eax
    error_1005db5f:
        TEST byte ptr [ebp + 0eh], 010h
        JNE error_1005db78
        SHL dword ptr [ebp + 0ch], 1
        TEST byte ptr [ebp + 0bh], -080h
        JE error_1005db72
        OR dword ptr [ebp + 0ch], 01h
    error_1005db72:
        SHL dword ptr [ebp + 08h], 1
        DEC esi
        JMP error_1005db5f
    error_1005db78:
        AND word ptr [ebp + 0eh], 0ffefh
        CMP eax, ecx
        JE error_1005db86
        OR byte ptr [ebp + 0fh], -080h
    error_1005db86:
        FLD qword ptr [ebp + 08h]
        PUSH ecx
        PUSH ecx
        PUSH ecx
        FSTP qword ptr [esp]
        CALL ogl_pow_set_exponent_1005da8a
        FSTP qword ptr [ebp - 08h]
        ADD esp, 0ch
        JMP error_1005dbc3
    error_1005db9c:
        FLD qword ptr [ebp + 08h]
        PUSH ecx
        PUSH ecx
        PUSH ecx
        FSTP qword ptr [esp]
        CALL ogl_pow_set_exponent_1005da8a
        MOV eax, dword ptr [ebp + 0eh]
        ADD esp, 0ch
        FSTP qword ptr [ebp - 08h]
        SHR eax, 04h
        AND ax, 07ffh
        MOVSX esi, ax
        SUB esi, 03feh
    error_1005dbc3:
        MOV eax, dword ptr [ebp + 010h]
        FLD qword ptr [ebp - 08h]
        MOV dword ptr [eax], esi
        POP esi
        LEAVE
        RET
    }
}

// rend_ogl.dll 1005DC0E, 86 bytes. Retain native register/flags and published frames.
__declspec(naked) void __cdecl ogl_pow_raise_flags_1005dc0e(std::uint32_t) {
    __asm {
        PUSH ebp
        MOV ebp, esp
        PUSH ecx
        PUSH ecx
        MOV cl, byte ptr [ebp + 08h]
        TEST cl, 01h
        JE error_1005dc25
        FLD tbyte ptr [ogl_pow_exception_large_10072cb8]
        FISTP dword ptr [ebp + 08h]
        WAIT
    error_1005dc25:
        TEST cl, 08h
        JE error_1005dc3a
        WAIT
        FNSTSW ax
        FLD tbyte ptr [ogl_pow_exception_large_10072cb8]
        FSTP qword ptr [ebp - 08h]
        WAIT
        WAIT
        FNSTSW ax
    error_1005dc3a:
        TEST cl, 010h
        JE error_1005dc49
        FLD tbyte ptr [ogl_pow_exception_tiny_10072cc4]
        FSTP qword ptr [ebp - 08h]
        WAIT
    error_1005dc49:
        TEST cl, 04h
        JE error_1005dc57
        FLDZ
        FLD1
        FDIVRP ST(1), ST(0)
        FSTP ST(0)
        WAIT
    error_1005dc57:
        TEST cl, 020h
        JE error_1005dc62
        FLDPI
        FSTP qword ptr [ebp - 08h]
        WAIT
    error_1005dc62:
        LEAVE
        RET
    }
}

// rend_ogl.dll 1005DA8A, 41 bytes. Retain native register/flags and published frames.
__declspec(naked) double __cdecl ogl_pow_set_exponent_1005da8a(double, std::int32_t) {
    __asm {
        PUSH ebp
        MOV ebp, esp
        PUSH ecx
        PUSH ecx
        MOV eax, dword ptr [ebp + 010h]
        MOV ecx, dword ptr [ebp + 0eh]
        FLD qword ptr [ebp + 08h]
        ADD eax, 03feh
        AND cx, 0800fh
        FSTP qword ptr [ebp - 08h]
        SHL eax, 04h
        OR eax, ecx
        MOV word ptr [ebp - 02h], ax
        FLD qword ptr [ebp - 08h]
        LEAVE
        RET
    }
}
}
