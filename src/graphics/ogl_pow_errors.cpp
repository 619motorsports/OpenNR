#include "ogl_pow_errors.h"
#include <Windows.h>

namespace nr::graphics {

// rend_ogl.dll 10061B80, 208 bytes. Retain native register/flags and published frames.
__declspec(naked) void __cdecl ogl_pow_error_dispatch_10061b80(std::uint32_t, void*, std::uint16_t*) {
    __asm {
        PUSH ebp
        MOV ebp, esp
        SUB esp, 058h
        MOV eax, dword ptr [ebp + 010h]
        PUSH ebx
        PUSH esi
        MOV esi, dword ptr [ebp + 0ch]
        MOVZX ecx, word ptr [eax]
        MOV eax, dword ptr [esi]
        PUSH edi
        DEC eax
        MOV dword ptr [ebp + 010h], ecx
        JE error_10061bc5
        DEC eax
        JE error_10061bc1
        DEC eax
        JE error_10061bbd
        DEC eax
        JE error_10061bb9
        DEC eax
        JE error_10061bc5
        DEC eax
        DEC eax
        JE error_10061bb1
        DEC eax
        JNE error_10061c1b
        PUSH 010h
        JMP error_10061bc7
    error_10061bb1:
        MOV dword ptr [esi], 01h
        JMP error_10061c1b
    error_10061bb9:
        PUSH 012h
        JMP error_10061bc7
    error_10061bbd:
        PUSH 011h
        JMP error_10061bc7
    error_10061bc1:
        PUSH 04h
        JMP error_10061bc7
    error_10061bc5:
        PUSH 08h
    error_10061bc7:
        POP ebx
        LEA edi, [esi + 018h]
        PUSH ecx
        PUSH edi
        PUSH ebx
        CALL ogl_pow_handle_masked_1005d75f
        ADD esp, 0ch
        TEST eax, eax
        JNE error_10061c1b
        MOV eax, dword ptr [ebp + 08h]
        CMP eax, 010h
        JE error_10061bf2
        CMP eax, 016h
        JE error_10061bf2
        CMP eax, 01dh
        JE error_10061bf2
        AND dword ptr [ebp - 020h], -02h
        JMP error_10061c04
    error_10061bf2:
        MOV ecx, dword ptr [ebp - 020h]
        FLD qword ptr [esi + 010h]
        AND ecx, -01dh
        FSTP qword ptr [ebp - 030h]
        OR ecx, 03h
        MOV dword ptr [ebp - 020h], ecx
    error_10061c04:
        LEA ecx, [esi + 08h]
        PUSH edi
        PUSH ecx
        PUSH eax
        LEA eax, [ebp + 010h]
        PUSH ebx
        PUSH eax
        LEA eax, [ebp - 058h]
        PUSH eax
        CALL ogl_pow_raise_record_1005d4ac
        ADD esp, 018h
    error_10061c1b:
        PUSH 0ffffh
        PUSH dword ptr [ebp + 010h]
        CALL ogl_pow_control_1005dbeb
        CMP dword ptr [esi], 08h
        POP ecx
        POP ecx
        JE error_10061c43
        CMP dword ptr [ogl_pow_matherr_selector_100750a8], 00h
        JNE error_10061c43
        PUSH esi
        CALL ogl_pow_default_matherr_100626c7
        TEST eax, eax
        POP ecx
        JNE error_10061c4b
    error_10061c43:
        PUSH dword ptr [esi]
        CALL ogl_pow_set_errno_1005d9fe
        POP ecx
    error_10061c4b:
        POP edi
        POP esi
        POP ebx
        LEAVE
        RET
    }
}

// rend_ogl.dll 1005D9FE, 40 bytes. Retain native register/flags and published frames.
__declspec(naked) void __cdecl ogl_pow_set_errno_1005d9fe(std::int32_t) {
    __asm {
        MOV eax, dword ptr [esp + 04h]
        CMP eax, 01h
        JE error_1005da1a
        JLE error_1005da25
        CMP eax, 03h
        JG error_1005da25
        CALL ogl_error_pointer_100626b5
        MOV dword ptr [eax], 022h
        RET
    error_1005da1a:
        CALL ogl_error_pointer_100626b5
        MOV dword ptr [eax], 021h
    error_1005da25:
        RET
    }
}

// rend_ogl.dll 100626C7, 3 bytes. Retain native register/flags and published frames.
__declspec(naked) std::int32_t __cdecl ogl_pow_default_matherr_100626c7(void*) {
    __asm {
        XOR eax, eax
        RET
    }
}
}
