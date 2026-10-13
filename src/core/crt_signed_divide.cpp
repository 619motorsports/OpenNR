#include "crt_integer_math.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

__declspec(naked) std::int64_t __stdcall divide_signed64_006c6b50(std::int64_t, std::int64_t) {
    __asm {
        push edi
        push esi
        push ebx
        xor edi, edi
        mov eax, dword ptr [esp + 14h]
        or eax, eax
        jge divide_divisor
        inc edi
        mov edx, dword ptr [esp + 10h]
        neg eax
        neg edx
        sbb eax, 0
        mov dword ptr [esp + 14h], eax
        mov dword ptr [esp + 10h], edx
    divide_divisor:
        mov eax, dword ptr [esp + 1Ch]
        or eax, eax
        jge divide_unsigned
        inc edi
        mov edx, dword ptr [esp + 18h]
        neg eax
        neg edx
        sbb eax, 0
        mov dword ptr [esp + 1Ch], eax
        mov dword ptr [esp + 18h], edx
    divide_unsigned:
        or eax, eax
        jne divide_wide
        mov ecx, dword ptr [esp + 18h]
        mov eax, dword ptr [esp + 14h]
        xor edx, edx
        div ecx
        mov ebx, eax
        mov eax, dword ptr [esp + 10h]
        div ecx
        mov edx, ebx
        jmp divide_sign
    divide_wide:
        mov ebx, eax
        mov ecx, dword ptr [esp + 18h]
        mov edx, dword ptr [esp + 14h]
        mov eax, dword ptr [esp + 10h]
    divide_shift:
        shr ebx, 1
        rcr ecx, 1
        shr edx, 1
        rcr eax, 1
        or ebx, ebx
        jne divide_shift
        div ecx
        mov esi, eax
        mul dword ptr [esp + 1Ch]
        mov ecx, eax
        mov eax, dword ptr [esp + 18h]
        mul esi
        add edx, ecx
        jb divide_adjust
        cmp edx, dword ptr [esp + 14h]
        ja divide_adjust
        jb divide_finish_wide
        cmp eax, dword ptr [esp + 10h]
        jbe divide_finish_wide
    divide_adjust:
        dec esi
    divide_finish_wide:
        xor edx, edx
        mov eax, esi
    divide_sign:
        dec edi
        jne divide_done
        neg edx
        neg eax
        sbb edx, 0
    divide_done:
        pop ebx
        pop esi
        pop edi
        ret 10h
    }
}

}
