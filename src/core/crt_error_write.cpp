#include "crt_error_text.h"
#include "crt_old_small_heap.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_error_write_006d1063(std::int32_t) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x1a4
        mov edx, dword ptr [ebp + 0x8]
        xor ecx, ecx
        mov eax, offset crt_error_table_0075da88
    loc_6d1076:
        cmp edx, dword ptr [eax]
        je short loc_6d1085
        add eax, 0x8
        inc ecx
        cmp eax, offset crt_old_small_header_0075db18
        jl short loc_6d1076
    loc_6d1085:
        push esi
        mov esi, ecx
        shl esi, 0x3
        cmp edx, dword ptr [esi + crt_error_table_0075da88]
        jne loc_6d11b3
        mov eax, dword ptr [crt_error_mode_00f9f1f8]
        cmp eax, 0x1
        je loc_6d118d
        test eax, eax
        jne short loc_6d10b6
        cmp dword ptr [crt_application_type_0075cc24], 0x1
        je loc_6d118d
    loc_6d10b6:
        cmp edx, 0xfc
        je loc_6d11b3
        lea eax, [ebp - 0x1a4]
        push 0x104
        push eax
        push 0x0
        call dword ptr [GetModuleFileNameA]
        test eax, eax
        jne short loc_6d10ed
        lea eax, [ebp - 0x1a4]
        push offset crt_error_text_007002f4
        push eax
        call crt_strcpy_006d3a20
        pop ecx
        pop ecx
    loc_6d10ed:
        lea eax, [ebp - 0x1a4]
        push edi
        push eax
        lea edi, [ebp - 0x1a4]
        call crt_strlen_006cbb00
        inc eax
        pop ecx
        cmp eax, 0x3c
        jbe short loc_6d1130
        lea eax, [ebp - 0x1a4]
        push eax
        call crt_strlen_006cbb00
        mov edi, eax
        lea eax, [ebp - 0x1a4]
        sub eax, 0x3b
        push 0x3
        add edi, eax
        push offset crt_error_text_007002f0
        push edi
        call copy_n_006c4b00
        add esp, 0x10
    loc_6d1130:
        lea eax, [ebp - 0xa0]
        push offset crt_error_text_007002d4
        push eax
        call crt_strcpy_006d3a20
        lea eax, [ebp - 0xa0]
        push edi
        push eax
        call crt_strcat_006d3a30
        lea eax, [ebp - 0xa0]
        push offset crt_error_text_007002d0
        push eax
        call crt_strcat_006d3a30
        push dword ptr [esi + crt_error_table_0075da88 + 4]
        lea eax, [ebp - 0xa0]
        push eax
        call crt_strcat_006d3a30
        push 0x12010
        lea eax, [ebp - 0xa0]
        push offset crt_error_text_007002a8
        push eax
        call crt_message_box_006d75b8
        add esp, 0x2c
        pop edi
        jmp short loc_6d11b3
    loc_6d118d:
        lea eax, [ebp + 0x8]
        lea esi, [esi + crt_error_table_0075da88 + 4]
        push 0x0
        push eax
        push dword ptr [esi]
        call crt_strlen_006cbb00
        pop ecx
        push eax
        push dword ptr [esi]
        push -0xc
        call dword ptr [GetStdHandle]
        push eax
        call dword ptr [WriteFile]
    loc_6d11b3:
        pop esi
        leave
        ret
    }
}

}
