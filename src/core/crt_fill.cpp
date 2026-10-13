#include "crt_heap.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

__declspec(naked) void* __cdecl crt_fill_006d5d40(void*, std::int32_t, std::uint32_t) {
    __asm {
        mov edx, dword ptr [esp + 0Ch]
        mov ecx, dword ptr [esp + 4]
        test edx, edx
        je fill_empty
        xor eax, eax
        mov al, byte ptr [esp + 8]
        push edi
        mov edi, ecx
        cmp edx, 4
        jb fill_tail
        neg ecx
        and ecx, 3
        je fill_words
        sub edx, ecx
    fill_align:
        mov byte ptr [edi], al
        inc edi
        dec ecx
        jne fill_align
    fill_words:
        mov ecx, eax
        shl eax, 8
        add eax, ecx
        mov ecx, eax
        shl eax, 10h
        add eax, ecx
        mov ecx, edx
        and edx, 3
        shr ecx, 2
        je fill_tail
        rep stosd
        test edx, edx
        je fill_done
    fill_tail:
        mov byte ptr [edi], al
        inc edi
        dec edx
        jne fill_tail
    fill_done:
        mov eax, dword ptr [esp + 8]
        pop edi
        ret
    fill_empty:
        mov eax, dword ptr [esp + 4]
        ret
    }
}

}
