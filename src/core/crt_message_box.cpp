#include "crt_error_text.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_message_box_006d75b8(const char*, const char*, std::uint32_t) {
    __asm {
        push ebx
        xor ebx, ebx
        cmp dword ptr [crt_message_box_api_00f9f55c], ebx
        push esi
        push edi
        jne short loc_6d7607
        push offset crt_error_text_00700a94
        call dword ptr [LoadLibraryA]
        mov edi, eax
        cmp edi, ebx
        je short loc_6d763d
        mov esi, dword ptr [GetProcAddress]
        push offset crt_error_text_00700a88
        push edi
        call esi
        test eax, eax
        mov dword ptr [crt_message_box_api_00f9f55c], eax
        je short loc_6d763d
        push offset crt_error_text_00700a78
        push edi
        call esi
        push offset crt_error_text_00700a64
        push edi
        mov dword ptr [crt_active_window_api_00f9f560], eax
        call esi
        mov dword ptr [crt_last_popup_api_00f9f564], eax
    loc_6d7607:
        mov eax, dword ptr [crt_active_window_api_00f9f560]
        test eax, eax
        je short loc_6d7626
        call eax
        mov ebx, eax
        test ebx, ebx
        je short loc_6d7626
        mov eax, dword ptr [crt_last_popup_api_00f9f564]
        test eax, eax
        je short loc_6d7626
        push ebx
        call eax
        mov ebx, eax
    loc_6d7626:
        push dword ptr [esp + 0x18]
        push dword ptr [esp + 0x18]
        push dword ptr [esp + 0x18]
        push ebx
        call dword ptr [crt_message_box_api_00f9f55c]
    loc_6d7639:
        pop edi
        pop esi
        pop ebx
        ret
    loc_6d763d:
        xor eax, eax
        jmp short loc_6d7639
    }
}

}
