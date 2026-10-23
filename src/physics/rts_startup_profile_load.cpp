#include "rts_startup_providers.h"
#include "rts_profile.h"

namespace nr::physics {

// rts.dll 10010B50, 98 bytes; retain the identifier output home and callback frames.
__declspec(naked) std::int32_t __cdecl rts_memory_load_profiles_10010b50(std::int32_t, const char*) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 0x8]
        push edi
        push esi
        xor edi, edi
        call rts_restore_profile_defaults_10010ee0
        mov eax, dword ptr [esp + 0x14]
        lea ecx, [esp + 0x10]
        push eax
        push ecx
        call rts_profile_open_read_10008340
        add esp, 0xc
        test eax, eax
        je load_10010ba4
        mov edx, dword ptr [esp + 0xc]
        push edi
        push edx
        push esi
        call rts_profile_load_file_10011380
        add esp, 0xc
        test eax, eax
        je load_10010b8e
        mov edi, 0x1
        jmp load_10010b97
    load_10010b8e:
        push esi
        call rts_restore_profile_defaults_10010ee0
        add esp, 0x4
    load_10010b97:
        mov eax, dword ptr [esp + 0xc]
        push eax
        call rts_profile_close_file_10005bf0
        add esp, 0x4
    load_10010ba4:
        push esi
        call rts_profile_command_line_10011410
        add esp, 0x4
        mov eax, edi
        pop edi
        pop esi
        ret
    }
}

// rts.dll 10011380, 130 bytes; retain the public file slot and memory callback homes.
__declspec(naked) std::uint32_t __cdecl rts_profile_load_file_10011380(std::int32_t, void*, std::uint32_t) {
    __asm {
        push ebx
        mov ebx, dword ptr [esp + 0xc]
        test ebx, ebx
        push esi
        jne buffer_1001138f
        pop esi
        xor eax, eax
        pop ebx
        ret
    buffer_1001138f:
        push ebx
        call rts_profile_file_size_100069f0
        mov esi, eax
        add esp, 0x4
        test esi, esi
        jne buffer_100113a6
        pop esi
        mov eax, 0x1
        pop ebx
        ret
    buffer_100113a6:
        push ebp
        lea eax, [esi + 0x1]
        push edi
        lea ecx, [esp + 0x18]
        push eax
        push ecx
        xor ebp, ebp
        call rts_memory_allocate_1000c530
        add esp, 0x8
        test eax, eax
        je buffer_100113fb
        mov edi, dword ptr [esp + 0x18]
        test edi, edi
        je buffer_100113fb
        push esi
        push edi
        push ebx
        call rts_profile_read_file_10006680
        add esp, 0xc
        test eax, eax
        je buffer_100113f2
        mov edx, dword ptr [esp + 0x1c]
        mov eax, dword ptr [esp + 0x14]
        push edx
        push edi
        push eax
        mov byte ptr [edi + esi], 0x0
        call rts_parse_profile_text_10011790
        add esp, 0xc
        mov ebp, 0x1
    buffer_100113f2:
        push edi
        call rts_memory_free_1000c5b0
        add esp, 0x4
    buffer_100113fb:
        mov eax, ebp
        pop edi
        pop ebp
        pop esi
        pop ebx
        ret
    }
}

}
