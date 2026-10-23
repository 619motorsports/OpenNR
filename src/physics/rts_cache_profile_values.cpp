#include "rts_cache_profile.h"
#include "rts_profile_native_error.h"
#include "rts_native_scan.h"
#include "network/rts_message_format.h"

namespace nr::physics {
using namespace nr2003::core;
using nr2003::network::rts_format_buffer_100166e0;

// RTS 10003E70: 54 bytes.
__declspec(naked) void __fastcall rts_integer_set_10003e70(SeriesIntegerProfile*, void*, char*, bool) {
    __asm {
        mov eax, dword ptr [esp + 4h]
        push esi
        mov esi, ecx
        push edi
        mov edi, dword ptr [esi + 22h]
        push edi
        push offset rts_integer_format_1002b1e8
        push eax
        call rts_sscanf_10016938
        add esp, 0ch
        cmp eax, 1h
        je branch_3e94
        mov ecx, dword ptr [esi + 26h]
        mov dword ptr [edi], ecx
    branch_3e94:
        mov al, byte ptr [esp + 10h]
        test al, al
        je branch_3ea1
        mov edx, dword ptr [edi]
        mov dword ptr [esi + 2ah], edx
    branch_3ea1:
        pop edi
        pop esi
        ret 8h
    }
}

// RTS 10003EB0: 9 bytes.
__declspec(naked) void __fastcall rts_integer_restore_10003eb0(SeriesIntegerProfile*, void*) {
    __asm {
        mov eax, dword ptr [ecx + 22h]
        mov ecx, dword ptr [ecx + 26h]
        mov dword ptr [eax], ecx
        _emit 0c3h
    }
}

// RTS 10003EC0: 18 bytes.
__declspec(naked) std::uint32_t __fastcall rts_integer_equals_default_10003ec0(SeriesIntegerProfile*, void*) {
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

// RTS 10003EE0: 43 bytes.
__declspec(naked) const char* __fastcall rts_integer_value_string_10003ee0(SeriesIntegerProfile*, void*, char*, std::uint32_t) {
    __asm {
        cmp dword ptr [esp + 8h], 14h
        jb branch_3f06
        mov eax, dword ptr [ecx + 22h]
        push esi
        mov esi, dword ptr [esp + 8h]
        mov ecx, dword ptr [eax]
        push ecx
        push offset rts_integer_format_1002b1e8
        push esi
        call rts_format_buffer_100166e0
        add esp, 0ch
        mov eax, esi
        pop esi
        ret 8h
    branch_3f06:
        xor eax, eax
        ret 8h
    }
}

// RTS 10003F10: 41 bytes.
__declspec(naked) const char* __fastcall rts_integer_default_string_10003f10(SeriesIntegerProfile*, void*, char*, std::uint32_t) {
    __asm {
        cmp dword ptr [esp + 8h], 14h
        jb branch_3f34
        mov eax, dword ptr [ecx + 26h]
        push esi
        mov esi, dword ptr [esp + 8h]
        push eax
        push offset rts_integer_format_1002b1e8
        push esi
        call rts_format_buffer_100166e0
        add esp, 0ch
        mov eax, esi
        pop esi
        ret 8h
    branch_3f34:
        xor eax, eax
        ret 8h
    }
}

// RTS 10003F40: 41 bytes.
__declspec(naked) const char* __fastcall rts_integer_parsed_string_10003f40(SeriesIntegerProfile*, void*, char*, std::uint32_t) {
    __asm {
        cmp dword ptr [esp + 8h], 14h
        jb branch_3f64
        mov eax, dword ptr [ecx + 2ah]
        push esi
        mov esi, dword ptr [esp + 8h]
        push eax
        push offset rts_integer_format_1002b1e8
        push esi
        call rts_format_buffer_100166e0
        add esp, 0ch
        mov eax, esi
        pop esi
        ret 8h
    branch_3f64:
        xor eax, eax
        ret 8h
    }
}

// RTS 10004190: 34 bytes.
__declspec(naked) SeriesIntegerProfile* __fastcall rts_integer_delete_10004190(SeriesIntegerProfile*, void*, std::uint8_t) {
    __asm {
        push esi
        mov esi, ecx
        call SeriesProfileValue::destroy_rts_10012810
        test byte ptr [esp + 8h], 1h
        je branch_41ac
        test esi, esi
        je branch_41ac
        push esi
        call rts_memory_free_1000c5b0
        add esp, 4h
    branch_41ac:
        mov eax, esi
        pop esi
        ret 4h
    }
}

// RTS 10003E20: 59 bytes.
__declspec(naked) void __fastcall rts_integer_initialize_10003e20(SeriesIntegerProfile*, void*, std::int32_t,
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

// RTS 10003E60: 9 bytes.
__declspec(naked) void __fastcall rts_integer_reset_default_10003e60(SeriesIntegerProfile*, void*) {
    __asm {
        mov eax, dword ptr [ecx + 22h]
        mov edx, dword ptr [eax]
        mov dword ptr [ecx + 26h], edx
        _emit 0c3h
    }
}
}
