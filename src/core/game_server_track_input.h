#pragma once
#include "../platform/msvc_alias.h"
#include "game_server_track_updates.h"
#include <cstddef>

namespace nr2003::core {
char* __cdecl session_input_token_005cff54(const char*, char*, char**);
void __cdecl append_session_input_error_005aef10(const char*);

struct SessionInputCommand {
    const char* name;
    void (__cdecl* callback)();
};
NR_ASSERT_LAYOUT_32((sizeof(SessionInputCommand) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(SessionInputCommand, callback) == 4), "");
extern volatile SessionInputCommand session_input_commands_00751e9c[6];

// Native storage extents remain unresolved.
extern std::uint8_t session_input_values_00d35b18[];
extern char session_input_text_00e7d100[];
extern char session_input_strings_00e7d1a0[];
extern char session_input_strings_end_00e7d240[];
extern std::uint8_t session_input_floats_00e7d0dc[];
extern std::uint8_t session_input_string_count_00e7d0d0[];
extern std::uint8_t session_input_float_count_00e7d198[];
extern std::uint8_t session_input_failure_suffix_007520a0[];
extern std::uint8_t session_input_success_suffix_007520a8[];
extern char session_input_stop_token_006f71ec[];
extern char session_input_delimiters_006f71f0[];
extern char session_input_float_format_007521ac[];
extern char session_input_float_error_007521b0[];
extern char session_input_string_error_007521c8[];
extern char session_input_length_error_007521e0[];
extern char session_input_missing_format_00751fe8[];
extern char session_input_substitute_format_00751ffc[];
}
