#include "rts_cache_profile.h"
#include "rts_profile_native_error.h"
#include "rts_native_scan.h"
#include "network/rts_message_format.h"

namespace nr::physics {
using namespace nr2003::core;
using nr2003::network::rts_format_buffer_100166e0;

// RTS 10003050: 10 bytes.
__declspec(naked) void __cdecl rts_initializer_10003050() {
    __asm {
        call rts_construct_cache_profile_10003060
        jmp rts_register_cache_exit_100030b0
    }
}

// RTS 10003060: 67 bytes.
__declspec(naked) void __cdecl rts_construct_cache_profile_10003060() {
    __asm {
        push 2h
        push 2h
        push offset rts_cache_description_1002b19c
        push offset rts_cache_key_1002b1cc
        push offset rts_cache_section_1002b1d8
        push 0h
        mov ecx, offset rts_archive_cache_profile_1002fdd8
        call rts_ProfileValue_construct
        mov eax, dword ptr [rts_archive_cache_limit_1002b198]
        mov dword ptr [rts_archive_cache_profile_1002fdd8 + 22h], offset rts_archive_cache_limit_1002b198
        mov dword ptr [rts_archive_cache_profile_1002fdd8 + 26h], eax
        mov dword ptr [rts_archive_cache_profile_1002fdd8 + 2ah], eax
        mov dword ptr [rts_archive_cache_profile_1002fdd8], offset rts_integer_profile_table_10025214
        _emit 0c3h
    }
}

// RTS 100030B0: 12 bytes.
__declspec(naked) void __cdecl rts_register_cache_exit_100030b0() {
    __asm {
        push offset rts_cache_profile_exit_100030c0
        call rts_register_exit_100167b9
        pop ecx
        _emit 0c3h
    }
}

// RTS 100030C0: 10 bytes.
__declspec(naked) void __cdecl rts_cache_profile_exit_100030c0() {
    __asm {
        mov ecx, offset rts_archive_cache_profile_1002fdd8
        jmp SeriesProfileValue::destroy_rts_10012810
    }
}
}
