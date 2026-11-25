#include "rts_memory_profiles.h"

namespace nr::physics {
using namespace nr2003::core;

// RTS 10025320. The thirteen slots are read-only pointers.
static_assert(sizeof(RtsUnsignedProfileTable) == 13 * sizeof(void*));
extern "C" const RtsUnsignedProfileTable rts_unsigned_profile_table_10025320{
    &rts_unsigned_delete_1000cd40,
    &SeriesProfileValue::initialize_rts_100127b0,
    &SeriesProfileValue::uninitialize_rts_10012800,
    &rts_unsigned_set_1000cc10,
    &rts_unsigned_restore_1000cc50,
    &rts_unsigned_equals_default_1000cc60,
    &rts_unsigned_value_string_1000cc80,
    &rts_unsigned_default_string_1000ccb0,
    &rts_unsigned_parsed_string_1000cce0,
    &SeriesProfileValue::set_found_in_file_rts_10002ea0,
    &SeriesProfileValue::set_found_on_command_line_rts_10002eb0,
    &rts_unsigned_initialize_1000cbc0,
    &rts_unsigned_reset_default_1000cc00,
};

// RTS 1000AF70: 10 bytes.
__declspec(naked) void __cdecl rts_initializer_1000af70() {
    __asm {
        call rts_construct_pool_size_profile_1000af80
        jmp rts_register_pool_size_exit_1000afd0
    }
}

// RTS 1000AF80: 67 bytes.
__declspec(naked) void __cdecl rts_construct_pool_size_profile_1000af80() {
    __asm {
        push 2h
        push 2h
        push offset rts_pool_size_description_1002b4a8
        push offset rts_pool_size_key_1002b4bc
        push offset rts_pool_size_section_1002b4c8
        push 0h
        mov ecx, offset rts_pool_size_profile_1003efe0
        call rts_ProfileValue_construct
        mov eax, dword ptr [rts_custom_region_bytes_1002b49c]
        mov dword ptr [rts_pool_size_profile_1003efe0 + 22h], offset rts_custom_region_bytes_1002b49c
        mov dword ptr [rts_pool_size_profile_1003efe0 + 26h], eax
        mov dword ptr [rts_pool_size_profile_1003efe0 + 2ah], eax
        mov dword ptr [rts_pool_size_profile_1003efe0], offset rts_unsigned_profile_table_10025320
        _emit 0c3h
    }
}

// RTS 1000AFD0: 12 bytes.
__declspec(naked) void __cdecl rts_register_pool_size_exit_1000afd0() {
    __asm {
        push offset rts_pool_size_exit_1000afe0
        call rts_register_exit_100167b9
        pop ecx
        _emit 0c3h
    }
}

// RTS 1000AFE0: 10 bytes.
__declspec(naked) void __cdecl rts_pool_size_exit_1000afe0() {
    __asm {
        mov ecx, offset rts_pool_size_profile_1003efe0
        jmp SeriesProfileValue::destroy_rts_10012810
    }
}

// RTS 1000AFF0: 10 bytes.
__declspec(naked) void __cdecl rts_initializer_1000aff0() {
    __asm {
        call rts_construct_empty_pools_profile_1000b000
        jmp rts_register_empty_pools_exit_1000b050
    }
}

// RTS 1000B000: 67 bytes.
__declspec(naked) void __cdecl rts_construct_empty_pools_profile_1000b000() {
    __asm {
        push 2h
        push 2h
        push offset rts_empty_pools_description_1002b4d0
        push offset rts_empty_pools_key_1002b4f0
        push offset rts_empty_pools_section_1002b500
        push 0h
        mov ecx, offset rts_empty_pools_profile_1003ef80
        call rts_ProfileValue_construct
        mov eax, dword ptr [rts_custom_empty_region_limit_1002b4a0]
        mov dword ptr [rts_empty_pools_profile_1003ef80 + 22h], offset rts_custom_empty_region_limit_1002b4a0
        mov dword ptr [rts_empty_pools_profile_1003ef80 + 26h], eax
        mov dword ptr [rts_empty_pools_profile_1003ef80 + 2ah], eax
        mov dword ptr [rts_empty_pools_profile_1003ef80], offset rts_unsigned_profile_table_10025320
        _emit 0c3h
    }
}

// RTS 1000B050: 12 bytes.
__declspec(naked) void __cdecl rts_register_empty_pools_exit_1000b050() {
    __asm {
        push offset rts_empty_pools_exit_1000b060
        call rts_register_exit_100167b9
        pop ecx
        _emit 0c3h
    }
}

// RTS 1000B060: 10 bytes.
__declspec(naked) void __cdecl rts_empty_pools_exit_1000b060() {
    __asm {
        mov ecx, offset rts_empty_pools_profile_1003ef80
        jmp SeriesProfileValue::destroy_rts_10012810
    }
}

// RTS 1000B070: 10 bytes.
__declspec(naked) void __cdecl rts_initializer_1000b070() {
    __asm {
        call rts_construct_block_size_profile_1000b080
        jmp rts_register_block_size_exit_1000b0d0
    }
}

// RTS 1000B080: 67 bytes.
__declspec(naked) void __cdecl rts_construct_block_size_profile_1000b080() {
    __asm {
        push 2h
        push 2h
        push offset rts_block_size_description_1002b508
        push offset rts_block_size_key_1002b534
        push offset rts_block_size_section_1002b544
        push 0h
        mov ecx, offset rts_block_size_profile_1003efb0
        call rts_ProfileValue_construct
        mov eax, dword ptr [rts_custom_large_threshold_1002b4a4]
        mov dword ptr [rts_block_size_profile_1003efb0 + 22h], offset rts_custom_large_threshold_1002b4a4
        mov dword ptr [rts_block_size_profile_1003efb0 + 26h], eax
        mov dword ptr [rts_block_size_profile_1003efb0 + 2ah], eax
        mov dword ptr [rts_block_size_profile_1003efb0], offset rts_unsigned_profile_table_10025320
        _emit 0c3h
    }
}

// RTS 1000B0D0: 12 bytes.
__declspec(naked) void __cdecl rts_register_block_size_exit_1000b0d0() {
    __asm {
        push offset rts_block_size_exit_1000b0e0
        call rts_register_exit_100167b9
        pop ecx
        _emit 0c3h
    }
}

// RTS 1000B0E0: 10 bytes.
__declspec(naked) void __cdecl rts_block_size_exit_1000b0e0() {
    __asm {
        mov ecx, offset rts_block_size_profile_1003efb0
        jmp SeriesProfileValue::destroy_rts_10012810
    }
}

// RTS 1000B170: 10 bytes.
__declspec(naked) void __cdecl rts_initializer_1000b170() {
    __asm {
        call rts_construct_reserved_memory_profile_1000b180
        jmp rts_register_reserved_memory_exit_1000b1d0
    }
}

// RTS 1000B180: 67 bytes.
__declspec(naked) void __cdecl rts_construct_reserved_memory_profile_1000b180() {
    __asm {
        push 2h
        push 2h
        push offset rts_reserved_memory_description_1002b584
        push offset rts_reserved_memory_key_1002b5b8
        push offset rts_reserved_memory_section_1002b5cc
        push 0h
        mov ecx, offset rts_reserved_memory_profile_1003df00
        call rts_ProfileValue_construct
        mov eax, dword ptr [rts_custom_reserved_bytes_10045114]
        mov dword ptr [rts_reserved_memory_profile_1003df00 + 22h], offset rts_custom_reserved_bytes_10045114
        mov dword ptr [rts_reserved_memory_profile_1003df00 + 26h], eax
        mov dword ptr [rts_reserved_memory_profile_1003df00 + 2ah], eax
        mov dword ptr [rts_reserved_memory_profile_1003df00], offset rts_unsigned_profile_table_10025320
        _emit 0c3h
    }
}

// RTS 1000B1D0: 12 bytes.
__declspec(naked) void __cdecl rts_register_reserved_memory_exit_1000b1d0() {
    __asm {
        push offset rts_reserved_memory_exit_1000b1e0
        call rts_register_exit_100167b9
        pop ecx
        _emit 0c3h
    }
}

// RTS 1000B1E0: 10 bytes.
__declspec(naked) void __cdecl rts_reserved_memory_exit_1000b1e0() {
    __asm {
        mov ecx, offset rts_reserved_memory_profile_1003df00
        jmp SeriesProfileValue::destroy_rts_10012810
    }
}
}
