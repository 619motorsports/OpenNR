#include "crt_locale.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl classify_character_006cbb7b(std::int32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        mov eax, dword ptr [ebp + 8]
        lea ecx, [eax + 1]
        cmp ecx, 100h
        ja multibyte_character
        mov ecx, ctype_table_0075d250
        movzx eax, word ptr [ecx + eax * 2]
        jmp apply_mask
    multibyte_character:
        mov ecx, eax
        push esi
        mov esi, ctype_table_0075d250
        sar ecx, 8
        movzx edx, cl
        test byte ptr [esi + edx * 2 + 1], 80h
        pop esi
        jz single_byte
        and byte ptr [ebp - 2], 0
        mov byte ptr [ebp - 4], cl
        mov byte ptr [ebp - 3], al
        push 2
        jmp query_type
    single_byte:
        and byte ptr [ebp - 3], 0
        mov byte ptr [ebp - 4], al
        push 1
    query_type:
        pop eax
        // The original helper writes its result into the argument's high WORD.
        lea ecx, [ebp + 0Ah]
        push 1
        push 0
        push 0
        push ecx
        push eax
        lea eax, [ebp - 4]
        push eax
        push 1
        call locale_character_type_006d67bf
        add esp, 1Ch
        test eax, eax
        jnz query_succeeded
        leave
        ret
    query_succeeded:
        movzx eax, word ptr [ebp + 0Ah]
    apply_mask:
        and eax, dword ptr [ebp + 0Ch]
        leave
        ret
    }
}

}
