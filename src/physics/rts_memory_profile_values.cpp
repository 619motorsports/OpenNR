#include "rts_memory_profiles.h"
#include "rts_profile_native_error.h"
#include "rts_native_scan.h"
#include "network/rts_message_format.h"

namespace nr::physics {
using namespace nr2003::core;
using nr2003::network::rts_format_buffer_100166e0;

// RTS 1000CC10: 54 bytes.
__declspec(naked) void __fastcall rts_unsigned_set_1000cc10(RtsUnsignedProfile*, void*, char*, bool) {
    __asm {
        mov eax, dword ptr [esp + 4h]
        push esi
        mov esi, ecx
        push edi
        mov edi, dword ptr [esi + 22h]
        push edi
        push offset rts_unsigned_format_1002b60c
        push eax
        call rts_sscanf_10016938
        add esp, 0ch
        cmp eax, 1h
        je branch_cc34
        mov ecx, dword ptr [esi + 26h]
        mov dword ptr [edi], ecx
    branch_cc34:
        mov al, byte ptr [esp + 10h]
        test al, al
        je branch_cc41
        mov edx, dword ptr [edi]
        mov dword ptr [esi + 2ah], edx
    branch_cc41:
        pop edi
        pop esi
        ret 8h
    }
}

// RTS 1000CC50: 9 bytes.
__declspec(naked) void __fastcall rts_unsigned_restore_1000cc50(RtsUnsignedProfile*, void*) {
    __asm {
        mov eax, dword ptr [ecx + 22h]
        mov ecx, dword ptr [ecx + 26h]
        mov dword ptr [eax], ecx
        _emit 0c3h
    }
}

// RTS 1000CC60: 18 bytes.
__declspec(naked) std::uint32_t __fastcall rts_unsigned_equals_default_1000cc60(RtsUnsignedProfile*, void*) {
    __asm {
        mov eax, dword ptr [ecx + 22h]
        push esi
        mov esi, dword ptr [ecx + 26h]
        mov edx, dword ptr [eax]
        xor eax, eax
        cmp edx, esi
        pop esi
        sete al
        _emit 0c3h
    }
}

// RTS 1000CC80: 43 bytes.
__declspec(naked) const char* __fastcall rts_unsigned_value_string_1000cc80(RtsUnsignedProfile*, void*, char*, std::uint32_t) {
    __asm {
        cmp dword ptr [esp + 8h], 14h
        jb branch_cca6
        mov eax, dword ptr [ecx + 22h]
        push esi
        mov esi, dword ptr [esp + 8h]
        mov ecx, dword ptr [eax]
        push ecx
        push offset rts_unsigned_format_1002b60c
        push esi
        call rts_format_buffer_100166e0
        add esp, 0ch
        mov eax, esi
        pop esi
        ret 8h
    branch_cca6:
        xor eax, eax
        ret 8h
    }
}

// RTS 1000CCB0: 41 bytes.
__declspec(naked) const char* __fastcall rts_unsigned_default_string_1000ccb0(RtsUnsignedProfile*, void*, char*, std::uint32_t) {
    __asm {
        cmp dword ptr [esp + 8h], 14h
        jb branch_ccd4
        mov eax, dword ptr [ecx + 26h]
        push esi
        mov esi, dword ptr [esp + 8h]
        push eax
        push offset rts_unsigned_format_1002b60c
        push esi
        call rts_format_buffer_100166e0
        add esp, 0ch
        mov eax, esi
        pop esi
        ret 8h
    branch_ccd4:
        xor eax, eax
        ret 8h
    }
}

// RTS 1000CCE0: 41 bytes.
__declspec(naked) const char* __fastcall rts_unsigned_parsed_string_1000cce0(RtsUnsignedProfile*, void*, char*, std::uint32_t) {
    __asm {
        cmp dword ptr [esp + 8h], 14h
        jb branch_cd04
        mov eax, dword ptr [ecx + 2ah]
        push esi
        mov esi, dword ptr [esp + 8h]
        push eax
        push offset rts_unsigned_format_1002b60c
        push esi
        call rts_format_buffer_100166e0
        add esp, 0ch
        mov eax, esi
        pop esi
        ret 8h
    branch_cd04:
        xor eax, eax
        ret 8h
    }
}

// RTS 1000CD40: 34 bytes.
__declspec(naked) RtsUnsignedProfile* __fastcall rts_unsigned_delete_1000cd40(RtsUnsignedProfile*, void*, std::uint8_t) {
    __asm {
        push esi
        mov esi, ecx
        call SeriesProfileValue::destroy_rts_10012810
        test byte ptr [esp + 8h], 1h
        je branch_cd5c
        test esi, esi
        je branch_cd5c
        push esi
        call rts_memory_free_1000c5b0
        add esp, 4h
    branch_cd5c:
        mov eax, esi
        pop esi
        ret 4h
    }
}

// RTS 1000CBC0: 59 bytes.
__declspec(naked) void __fastcall rts_unsigned_initialize_1000cbc0(RtsUnsignedProfile*, void*, std::int32_t,
    const char*, const char*, const char*, std::uint32_t*, std::int32_t, std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 1ch]
        mov edx, dword ptr [esp + 10h]
        push esi
        mov esi, ecx
        mov ecx, dword ptr [esp + 1ch]
        push eax
        mov eax, dword ptr [esp + 14h]
        push ecx
        mov ecx, dword ptr [esp + 14h]
        push edx
        mov edx, dword ptr [esp + 14h]
        push eax
        push ecx
        push edx
        mov ecx, esi
        call SeriesProfileValue::initialize_rts_100127b0
        mov ecx, dword ptr [esp + 18h]
        mov dword ptr [esi + 22h], ecx
        mov eax, dword ptr [ecx]
        mov dword ptr [esi + 26h], eax
        mov dword ptr [esi + 2ah], eax
        pop esi
        ret 1ch
    }
}

// RTS 1000CC00: 9 bytes.
__declspec(naked) void __fastcall rts_unsigned_reset_default_1000cc00(RtsUnsignedProfile*, void*) {
    __asm {
        mov eax, dword ptr [ecx + 22h]
        mov edx, dword ptr [eax]
        mov dword ptr [ecx + 26h], edx
        _emit 0c3h
    }
}
}

