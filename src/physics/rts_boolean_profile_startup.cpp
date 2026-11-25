#include "rts_boolean_memory_profile.h"
#include "rts_cache_profile.h"
#include "rts_profile_native_error.h"
#include "rts_native_scan.h"
#include "network/rts_message_format.h"

namespace nr::physics {
using namespace nr2003::core;
using nr2003::network::rts_format_buffer_100166e0;

// RTS 10025354. The thirteen slots are read-only pointers.
static_assert(sizeof(RtsBooleanProfileTable) == 13 * sizeof(void*));
extern "C" const RtsBooleanProfileTable rts_boolean_profile_table_10025354{
    &rts_boolean_delete_1000cd10,
    &SeriesProfileValue::initialize_rts_100127b0,
    &SeriesProfileValue::uninitialize_rts_10012800,
    &rts_boolean_set_10002f80,
    &rts_boolean_restore_10003d10,
    &rts_boolean_equals_default_10003d20,
    &rts_boolean_value_string_10003d40,
    &rts_boolean_default_string_10003d70,
    &rts_boolean_parsed_string_10003da0,
    &SeriesProfileValue::set_found_in_file_rts_10002ea0,
    &SeriesProfileValue::set_found_on_command_line_rts_10002eb0,
    &rts_boolean_initialize_10003cc0,
    &rts_boolean_reset_default_10003d00,
};

// RTS 1000B0F0: 10 bytes.
__declspec(naked) void __cdecl rts_initializer_1000b0f0() {
    __asm {
        call rts_construct_statistics_profile_1000b100
        jmp rts_register_statistics_exit_1000b150
    }
}

// RTS 1000B100: 67 bytes.
__declspec(naked) void __cdecl rts_construct_statistics_profile_1000b100() {
    __asm {
        push 02h
        push 02h
        push offset rts_statistics_description_1002b54c
        push offset rts_statistics_key_1002b56c
        push offset rts_statistics_section_1002b57c
        push 00h
        mov ecx, offset rts_statistics_profile_1003df30
        call rts_ProfileValue_construct
        mov al, byte ptr [rts_memory_report_peak_10045120]
        mov dword ptr [rts_statistics_profile_1003df30 + 22h], offset rts_memory_report_peak_10045120
        mov byte ptr [rts_statistics_profile_1003df30 + 26h], al
        mov byte ptr [rts_statistics_profile_1003df30 + 27h], al
        mov dword ptr [rts_statistics_profile_1003df30], offset rts_boolean_profile_table_10025354
        ret
    }
}

// RTS 1000B150: 12 bytes.
__declspec(naked) void __cdecl rts_register_statistics_exit_1000b150() {
    __asm {
        push offset rts_statistics_exit_1000b160
        call rts_register_exit_100167b9
        pop ecx
        ret
    }
}

// RTS 1000B160: 10 bytes.
__declspec(naked) void __cdecl rts_statistics_exit_1000b160() {
    __asm {
        mov ecx, offset rts_statistics_profile_1003df30
        jmp SeriesProfileValue::destroy_rts_10012810
    }
}
}
