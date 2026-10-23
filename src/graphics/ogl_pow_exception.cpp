#include "ogl_pow_errors.h"
#include <Windows.h>

namespace nr::graphics {

// rend_ogl.dll 1005D4AC, 691 bytes. Retain native register/flags and published frames.
__declspec(naked) void __cdecl ogl_pow_raise_record_1005d4ac(void*, std::uint32_t*, std::uint32_t, std::uint32_t, const double*, double*) {
    __asm {
        PUSH ebp
        MOV ebp, esp
        MOV ecx, dword ptr [ebp + 08h]
        XOR eax, eax
        PUSH ebx
        PUSH esi
        MOV dword ptr [ecx + 04h], eax
        MOV ecx, dword ptr [ebp + 08h]
        PUSH edi
        PUSH 01h
        MOV dword ptr [ecx + 08h], eax
        MOV ecx, dword ptr [ebp + 08h]
        POP ebx
        MOV dword ptr [ecx + 0ch], eax
        MOV cl, byte ptr [ebp + 010h]
        TEST cl, 010h
        JE error_1005d4de
        MOV eax, dword ptr [ebp + 08h]
        MOV dword ptr [ebp + 010h], 0c000008fh
        OR dword ptr [eax + 04h], ebx
    error_1005d4de:
        TEST cl, 02h
        JE error_1005d4f1
        MOV eax, dword ptr [ebp + 08h]
        MOV dword ptr [ebp + 010h], 0c0000093h
        OR dword ptr [eax + 04h], 02h
    error_1005d4f1:
        TEST bl, cl
        JE error_1005d503
        MOV eax, dword ptr [ebp + 08h]
        MOV dword ptr [ebp + 010h], 0c0000091h
        OR dword ptr [eax + 04h], 04h
    error_1005d503:
        TEST cl, 04h
        JE error_1005d516
        MOV eax, dword ptr [ebp + 08h]
        MOV dword ptr [ebp + 010h], 0c000008eh
        OR dword ptr [eax + 04h], 08h
    error_1005d516:
        TEST cl, 08h
        JE error_1005d529
        MOV eax, dword ptr [ebp + 08h]
        MOV dword ptr [ebp + 010h], 0c0000090h
        OR dword ptr [eax + 04h], 010h
    error_1005d529:
        MOV esi, dword ptr [ebp + 0ch]
        MOV eax, dword ptr [ebp + 08h]
        PUSH 02h
        MOV ecx, dword ptr [esi]
        MOV edx, dword ptr [eax + 08h]
        NOT ecx
        AND ecx, ebx
        AND edx, -011h
        SHL ecx, 04h
        OR ecx, edx
        POP edi
        MOV dword ptr [eax + 08h], ecx
        MOV ecx, dword ptr [esi]
        MOV eax, dword ptr [ebp + 08h]
        NOT ecx
        MOV edx, dword ptr [eax + 08h]
        AND ecx, 04h
        SHL ecx, 1
        AND edx, -09h
        OR ecx, edx
        MOV dword ptr [eax + 08h], ecx
        MOV ecx, dword ptr [esi]
        MOV eax, dword ptr [ebp + 08h]
        NOT ecx
        MOV edx, dword ptr [eax + 08h]
        SHR ecx, 1
        AND ecx, 04h
        AND edx, -05h
        OR ecx, edx
        MOV dword ptr [eax + 08h], ecx
        MOV ecx, dword ptr [esi]
        MOV eax, dword ptr [ebp + 08h]
        NOT ecx
        MOV edx, dword ptr [eax + 08h]
        SHR ecx, 03h
        AND ecx, edi
        AND edx, -03h
        OR ecx, edx
        MOV dword ptr [eax + 08h], ecx
        MOV ecx, dword ptr [esi]
        MOV eax, dword ptr [ebp + 08h]
        NOT ecx
        MOV edx, dword ptr [eax + 08h]
        SHR ecx, 05h
        AND ecx, ebx
        AND edx, -02h
        OR ecx, edx
        MOV dword ptr [eax + 08h], ecx
        CALL ogl_pow_status_1005dbce
        TEST bl, al
        JE error_1005d5b2
        MOV ecx, dword ptr [ebp + 08h]
        OR dword ptr [ecx + 0ch], 010h
    error_1005d5b2:
        TEST al, 04h
        JE error_1005d5bd
        MOV ecx, dword ptr [ebp + 08h]
        OR dword ptr [ecx + 0ch], 08h
    error_1005d5bd:
        TEST al, 08h
        JE error_1005d5c8
        MOV ecx, dword ptr [ebp + 08h]
        OR dword ptr [ecx + 0ch], 04h
    error_1005d5c8:
        TEST al, 010h
        JE error_1005d5d2
        MOV ecx, dword ptr [ebp + 08h]
        OR dword ptr [ecx + 0ch], edi
    error_1005d5d2:
        TEST al, 020h
        JE error_1005d5dc
        MOV eax, dword ptr [ebp + 08h]
        OR dword ptr [eax + 0ch], ebx
    error_1005d5dc:
        MOV eax, dword ptr [esi]
        MOV ecx, 0c00h
        AND eax, ecx
        JE error_1005d61b
        CMP eax, 0400h
        JE error_1005d60d
        CMP eax, 0800h
        JE error_1005d601
        CMP eax, ecx
        JNE error_1005d621
        MOV eax, dword ptr [ebp + 08h]
        OR dword ptr [eax], 03h
        JMP error_1005d621
    error_1005d601:
        MOV eax, dword ptr [ebp + 08h]
        MOV ecx, dword ptr [eax]
        AND ecx, -02h
        OR ecx, edi
        JMP error_1005d617
    error_1005d60d:
        MOV eax, dword ptr [ebp + 08h]
        MOV ecx, dword ptr [eax]
        AND ecx, -03h
        OR ecx, ebx
    error_1005d617:
        MOV dword ptr [eax], ecx
        JMP error_1005d621
    error_1005d61b:
        MOV eax, dword ptr [ebp + 08h]
        AND dword ptr [eax], -04h
    error_1005d621:
        MOV eax, dword ptr [esi]
        MOV ecx, 0300h
        AND eax, ecx
        JE error_1005d64c
        CMP eax, 0200h
        JE error_1005d63f
        CMP eax, ecx
        JNE error_1005d659
        MOV eax, dword ptr [ebp + 08h]
        AND dword ptr [eax], -01dh
        JMP error_1005d659
    error_1005d63f:
        MOV eax, dword ptr [ebp + 08h]
        MOV ecx, dword ptr [eax]
        AND ecx, -019h
        OR ecx, 04h
        JMP error_1005d657
    error_1005d64c:
        MOV eax, dword ptr [ebp + 08h]
        MOV ecx, dword ptr [eax]
        AND ecx, -015h
        OR ecx, 08h
    error_1005d657:
        MOV dword ptr [eax], ecx
    error_1005d659:
        MOV eax, dword ptr [ebp + 08h]
        MOV ecx, dword ptr [ebp + 014h]
        AND ecx, 0fffh
        MOV edx, dword ptr [eax]
        SHL ecx, 05h
        AND edx, 0fffe001fh
        OR ecx, edx
        MOV dword ptr [eax], ecx
        MOV eax, dword ptr [ebp + 08h]
        OR dword ptr [eax + 020h], ebx
        MOV eax, dword ptr [ebp + 08h]
        MOV ecx, dword ptr [eax + 020h]
        AND ecx, -01dh
        OR ecx, edi
        MOV dword ptr [eax + 020h], ecx
        MOV eax, dword ptr [ebp + 018h]
        FLD qword ptr [eax]
        MOV eax, dword ptr [ebp + 08h]
        FSTP qword ptr [eax + 010h]
        MOV eax, dword ptr [ebp + 08h]
        OR dword ptr [eax + 050h], ebx
        MOV eax, dword ptr [ebp + 08h]
        MOV ecx, dword ptr [eax + 050h]
        AND ecx, -01dh
        OR ecx, edi
        MOV edi, dword ptr [ebp + 01ch]
        MOV dword ptr [eax + 050h], ecx
        MOV eax, dword ptr [ebp + 08h]
        FLD qword ptr [edi]
        FSTP qword ptr [eax + 040h]
        CALL ogl_pow_clear_status_1005dbdc
        LEA eax, [ebp + 08h]
        PUSH eax
        PUSH ebx
        PUSH 00h
        PUSH dword ptr [ebp + 010h]
        CALL RaiseException
        MOV eax, dword ptr [ebp + 08h]
        TEST byte ptr [eax + 08h], 010h
        JE error_1005d6d3
        AND dword ptr [esi], -02h
    error_1005d6d3:
        TEST byte ptr [eax + 08h], 08h
        JE error_1005d6dc
        AND dword ptr [esi], -05h
    error_1005d6dc:
        TEST byte ptr [eax + 08h], 04h
        JE error_1005d6e5
        AND dword ptr [esi], -09h
    error_1005d6e5:
        TEST byte ptr [eax + 08h], 02h
        JE error_1005d6ee
        AND dword ptr [esi], -011h
    error_1005d6ee:
        TEST byte ptr [eax + 08h], bl
        JE error_1005d6f6
        AND dword ptr [esi], -021h
    error_1005d6f6:
        MOV ecx, dword ptr [eax]
        MOV edx, 0fffff3ffh
        AND ecx, 03h
        SUB ecx, 00h
        JE error_1005d72a
        DEC ecx
        JE error_1005d71e
        DEC ecx
        JE error_1005d714
        DEC ecx
        JNE error_1005d72c
        OR byte ptr [esi + 01h], 0ch
        JMP error_1005d72c
    error_1005d714:
        MOV ecx, dword ptr [esi]
        AND ch, -05h
        OR ch, 08h
        JMP error_1005d726
    error_1005d71e:
        MOV ecx, dword ptr [esi]
        AND ch, -09h
        OR ch, 04h
    error_1005d726:
        MOV dword ptr [esi], ecx
        JMP error_1005d72c
    error_1005d72a:
        AND dword ptr [esi], edx
    error_1005d72c:
        MOV ecx, dword ptr [eax]
        SHR ecx, 02h
        AND ecx, 07h
        SUB ecx, 00h
        JE error_1005d74c
        DEC ecx
        JE error_1005d743
        DEC ecx
        JNE error_1005d755
        AND dword ptr [esi], edx
        JMP error_1005d755
    error_1005d743:
        MOV ecx, dword ptr [esi]
        AND ecx, edx
        OR ch, 02h
        JMP error_1005d753
    error_1005d74c:
        MOV ecx, dword ptr [esi]
        AND ecx, edx
        OR ch, 03h
    error_1005d753:
        MOV dword ptr [esi], ecx
    error_1005d755:
        FLD qword ptr [eax + 040h]
        FSTP qword ptr [edi]
        POP edi
        POP esi
        POP ebx
        POP ebp
        RET
    }
}
}
