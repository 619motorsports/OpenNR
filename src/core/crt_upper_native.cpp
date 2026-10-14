#include "crt_locale.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl locale_upper_006c6c71(std::int32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        cmp dword ptr [locale_identifier_00f9f3a8], 0x0
        push ebx
        jne short loc_6c6c9c
        mov eax, dword ptr [ebp + 0x8]
        cmp eax, 0x61
        jl loc_6c6d3a
        cmp eax, 0x7a
        jg loc_6c6d3a
        sub eax, 0x20
        jmp loc_6c6d3a
    loc_6c6c9c:
        mov ebx, dword ptr [ebp + 0x8]
        cmp ebx, 0x100
        jge short loc_6c6ccf
        cmp dword ptr [multibyte_width_0075d45c], 0x1
        jle short loc_6c6cbc
        push 0x2
        push ebx
        call classify_character_006cbb7b
        pop ecx
        pop ecx
        jmp short loc_6c6cc7
    loc_6c6cbc:
        mov eax, dword ptr [ctype_table_0075d250]
        mov al, byte ptr [eax + 2*ebx]
        and eax, 0x2
    loc_6c6cc7:
        test eax, eax
        jne short loc_6c6ccf
    loc_6c6ccb:
        mov eax, ebx
        jmp short loc_6c6d3a
    loc_6c6ccf:
        mov edx, dword ptr [ctype_table_0075d250]
        mov eax, ebx
        sar eax, 0x8
        movzx ecx, al
        test byte ptr [edx + 2*ecx + 0x1], -0x80
        je short loc_6c6cf2
        and byte ptr [ebp + 0xa], 0x0
        mov byte ptr [ebp + 0x8], al
        mov byte ptr [ebp + 0x9], bl
        push 0x2
        jmp short loc_6c6cfb
    loc_6c6cf2:
        and byte ptr [ebp + 0x9], 0x0
        mov byte ptr [ebp + 0x8], bl
        push 0x1
    loc_6c6cfb:
        pop eax
        lea ecx, [ebp - 0x4]
        push 0x1
        push 0x0
        push 0x3
        push ecx
        push eax
        lea eax, [ebp + 0x8]
        push eax
        push 0x200
        push dword ptr [locale_identifier_00f9f3a8]
        call locale_map_006d02c4
        add esp, 0x20
        test eax, eax
        je short loc_6c6ccb
        cmp eax, 0x1
        jne short loc_6c6d2d
        movzx eax, byte ptr [ebp - 0x4]
        jmp short loc_6c6d3a
    loc_6c6d2d:
        movzx eax, byte ptr [ebp - 0x3]
        movzx ecx, byte ptr [ebp - 0x4]
        shl eax, 0x8
        or eax, ecx
    loc_6c6d3a:
        pop ebx
        leave
        ret
    }
}

}
