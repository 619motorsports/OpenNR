#include "crt_strings.h"

namespace nr2003::core {

__declspec(naked) const char* __cdecl find_last_character_006c5b20(const char*, std::int32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push edi
        mov edi, dword ptr [ebp + 8]
        xor eax, eax
        or ecx, -1
        repne scasb
        inc ecx
        neg ecx
        dec edi
        mov al, byte ptr [ebp + 0xC]
        std
        repne scasb
        inc edi
        cmp byte ptr [edi], al
        jz short found
        xor eax, eax
        jmp short finish
    found:
        mov eax, edi
    finish:
        cld
        pop edi
        leave
        ret
    }
}

}
