#include "rts_typed_profile_constructors.h"

namespace nr::physics {

// RTS 1000CB20: 67 bytes.
__declspec(naked) RtsBooleanProfile* __fastcall rts_boolean_construct_1000cb20(RtsBooleanProfile*, void*, std::int32_t, const char*, const char*, const char*, std::uint8_t*, std::int32_t, std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 01ch]
        mov edx, dword ptr [esp + 010h]
        push esi
        mov esi, ecx
        mov ecx, dword ptr [esp + 01ch]
        push eax
        mov eax, dword ptr [esp + 014h]
        push ecx
        mov ecx, dword ptr [esp + 014h]
        push edx
        mov edx, dword ptr [esp + 014h]
        push eax
        push ecx
        push edx
        mov ecx, esi
        call rts_ProfileValue_construct
        mov eax, dword ptr [esp + 018h]
        mov dword ptr [esi], offset rts_boolean_profile_table_10025354
        mov dword ptr [esi + 022h], eax
        mov al, byte ptr [eax]
        mov byte ptr [esi + 026h], al
        mov byte ptr [esi + 027h], al
        mov eax, esi
        pop esi
        ret 01ch
    }
}

// RTS 1000CB70: 67 bytes.
__declspec(naked) RtsUnsignedProfile* __fastcall rts_unsigned_construct_1000cb70(RtsUnsignedProfile*, void*, std::int32_t, const char*, const char*, const char*, std::uint32_t*, std::int32_t, std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 01ch]
        mov edx, dword ptr [esp + 010h]
        push esi
        mov esi, ecx
        mov ecx, dword ptr [esp + 01ch]
        push eax
        mov eax, dword ptr [esp + 014h]
        push ecx
        mov ecx, dword ptr [esp + 014h]
        push edx
        mov edx, dword ptr [esp + 014h]
        push eax
        push ecx
        push edx
        mov ecx, esi
        call rts_ProfileValue_construct
        mov eax, dword ptr [esp + 018h]
        mov dword ptr [esi], offset rts_unsigned_profile_table_10025320
        mov dword ptr [esi + 022h], eax
        mov eax, dword ptr [eax]
        mov dword ptr [esi + 026h], eax
        mov dword ptr [esi + 02ah], eax
        mov eax, esi
        pop esi
        ret 01ch
    }
}
}
