#include "rts_boolean_memory_profile.h"
#include "rts_cache_profile.h"
#include "rts_profile_native_error.h"
#include "rts_native_scan.h"
#include "network/rts_message_format.h"

namespace nr::physics {
using namespace nr2003::core;
using nr2003::network::rts_format_buffer_100166e0;

// RTS 10002F80: 69 bytes.
__declspec(naked) void __fastcall rts_boolean_set_10002f80(RtsBooleanProfile*, void*, char*, bool) {
    __asm {
        push esi
        lea eax, [esp + 08h]
        mov esi, ecx
        mov ecx, dword ptr [esp + 08h]
        push eax
        push offset rts_integer_format_1002b1e8
        push ecx
        call rts_sscanf_10016938
        add esp, 0ch
        cmp eax, 01h
        mov eax, dword ptr [esi + 022h]
        je branch_2fa9
        mov dl, byte ptr [esi + 026h]
        mov byte ptr [eax], dl
        jmp branch_2fb4
    branch_2fa9:
        mov ecx, dword ptr [esp + 08h]
        test ecx, ecx
        setne cl
        mov byte ptr [eax], cl
    branch_2fb4:
        mov cl, byte ptr [esp + 0ch]
        test cl, cl
        je branch_2fc1
        mov dl, byte ptr [eax]
        mov byte ptr [esi + 027h], dl
    branch_2fc1:
        pop esi
        ret 08h
    }
}

// RTS 10003CC0: 59 bytes.
__declspec(naked) void __fastcall rts_boolean_initialize_10003cc0(RtsBooleanProfile*, void*, std::int32_t, const char*, const char*, const char*, std::uint8_t*, std::int32_t, std::int32_t) {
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
        call SeriesProfileValue::initialize_rts_100127b0
        mov ecx, dword ptr [esp + 018h]
        mov dword ptr [esi + 022h], ecx
        mov al, byte ptr [ecx]
        mov byte ptr [esi + 026h], al
        mov byte ptr [esi + 027h], al
        pop esi
        ret 01ch
    }
}

// RTS 10003D00: 9 bytes.
__declspec(naked) void __fastcall rts_boolean_reset_default_10003d00(RtsBooleanProfile*, void*) {
    __asm {
        mov eax, dword ptr [ecx + 022h]
        mov dl, byte ptr [eax]
        mov byte ptr [ecx + 026h], dl
        ret
    }
}

// RTS 10003D10: 9 bytes.
__declspec(naked) void __fastcall rts_boolean_restore_10003d10(RtsBooleanProfile*, void*) {
    __asm {
        mov eax, dword ptr [ecx + 022h]
        mov cl, byte ptr [ecx + 026h]
        mov byte ptr [eax], cl
        ret
    }
}

// RTS 10003D20: 18 bytes.
__declspec(naked) std::uint32_t __fastcall rts_boolean_equals_default_10003d20(RtsBooleanProfile*, void*) {
    __asm {
        mov eax, dword ptr [ecx + 022h]
        push ebx
        mov bl, byte ptr [ecx + 026h]
        mov dl, byte ptr [eax]
        xor eax, eax
        cmp dl, bl
        pop ebx
        sete al
        ret
    }
}

// RTS 10003D40: 45 bytes.
__declspec(naked) const char* __fastcall rts_boolean_value_string_10003d40(RtsBooleanProfile*, void*, char*, std::uint32_t) {
    __asm {
        cmp dword ptr [esp + 08h], 014h
        jb branch_3d68
        mov eax, dword ptr [ecx + 022h]
        xor ecx, ecx
        push esi
        mov esi, dword ptr [esp + 08h]
        mov cl, byte ptr [eax]
        push ecx
        push offset rts_integer_format_1002b1e8
        push esi
        call rts_format_buffer_100166e0
        add esp, 0ch
        mov eax, esi
        pop esi
        ret 08h
    branch_3d68:
        xor eax, eax
        ret 08h
    }
}

// RTS 10003D70: 43 bytes.
__declspec(naked) const char* __fastcall rts_boolean_default_string_10003d70(RtsBooleanProfile*, void*, char*, std::uint32_t) {
    __asm {
        cmp dword ptr [esp + 08h], 014h
        jb branch_3d96
        xor eax, eax
        push esi
        mov al, byte ptr [ecx + 026h]
        mov esi, dword ptr [esp + 08h]
        push eax
        push offset rts_integer_format_1002b1e8
        push esi
        call rts_format_buffer_100166e0
        add esp, 0ch
        mov eax, esi
        pop esi
        ret 08h
    branch_3d96:
        xor eax, eax
        ret 08h
    }
}

// RTS 10003DA0: 43 bytes.
__declspec(naked) const char* __fastcall rts_boolean_parsed_string_10003da0(RtsBooleanProfile*, void*, char*, std::uint32_t) {
    __asm {
        cmp dword ptr [esp + 08h], 014h
        jb branch_3dc6
        xor eax, eax
        push esi
        mov al, byte ptr [ecx + 027h]
        mov esi, dword ptr [esp + 08h]
        push eax
        push offset rts_integer_format_1002b1e8
        push esi
        call rts_format_buffer_100166e0
        add esp, 0ch
        mov eax, esi
        pop esi
        ret 08h
    branch_3dc6:
        xor eax, eax
        ret 08h
    }
}

// RTS 1000CD10: 34 bytes.
__declspec(naked) RtsBooleanProfile* __fastcall rts_boolean_delete_1000cd10(RtsBooleanProfile*, void*, std::uint8_t) {
    __asm {
        push esi
        mov esi, ecx
        call SeriesProfileValue::destroy_rts_10012810
        test byte ptr [esp + 08h], 01h
        je branch_cd2c
        test esi, esi
        je branch_cd2c
        push esi
        call rts_memory_free_1000c5b0
        add esp, 04h
    branch_cd2c:
        mov eax, esi
        pop esi
        ret 04h
    }
}
}
