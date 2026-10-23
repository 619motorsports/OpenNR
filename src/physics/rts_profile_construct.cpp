#include "rts_profile_construction.h"

namespace nr::physics {

// RTS 10012760: 77 bytes.
__declspec(naked) nr2003::core::SeriesProfileValue* __fastcall rts_ProfileValue_construct(
    nr2003::core::SeriesProfileValue*, void*, std::int32_t, const char*, const char*,
    const char*, std::int32_t, std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 4h]
        mov edx, dword ptr [esp + 0ch]
        push esi
        mov esi, ecx
        mov ecx, dword ptr [esp + 0ch]
        push esi
        mov dword ptr [esi + 4h], eax
        mov eax, dword ptr [esp + 18h]
        mov dword ptr [esi + 8h], ecx
        mov ecx, dword ptr [esp + 1ch]
        mov dword ptr [esi + 0ch], edx
        mov edx, dword ptr [esp + 20h]
        mov dword ptr [esi + 10h], eax
        xor eax, eax
        mov dword ptr [esi + 14h], ecx
        mov dword ptr [esi + 18h], edx
        mov byte ptr [esi + 1ch], al
        mov byte ptr [esi + 1dh], al
        mov dword ptr [esi + 1eh], eax
        mov dword ptr [esi], offset rts_profile_value_table_100251e8
        call rts_register_profile_10010500
        add esp, 4h
        mov eax, esi
        pop esi
        ret 18h
    }
}
}
