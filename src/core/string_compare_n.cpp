#include "crt_strings.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl compare_n_006c4fe0(const char*, const char*, std::size_t) {
    __asm {
        push ebp
        mov ebp, esp
        push edi
        push esi
        push ebx
        mov ecx, dword ptr [ebp + 0x10]
        jecxz finish
        mov ebx, ecx
        mov edi, dword ptr [ebp + 8]
        mov esi, edi
        xor eax, eax
        repne scasb
        neg ecx
        add ecx, ebx
        mov edi, esi
        mov esi, dword ptr [ebp + 0xC]
        repe cmpsb
        mov al, byte ptr [esi - 1]
        xor ecx, ecx
        cmp al, byte ptr [edi - 1]
        ja short invert
        jz short finish
        dec ecx
        dec ecx
    invert:
        not ecx
    finish:
        mov eax, ecx
        pop ebx
        pop esi
        pop edi
        leave
        ret
    }
}

}
