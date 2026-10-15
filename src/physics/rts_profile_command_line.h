#pragma once

#include "rts_startup_providers.h"

namespace nr::physics {

extern char rts_command_first_marker_1002bab4[2];
extern char rts_command_option_prefix_1002bab8[4];
extern char rts_command_option_format_1002babc[18];
extern char rts_command_file_prefix_1002bad0[4];
extern char rts_command_file_format_1002bad4[18];
extern char rts_command_next_marker_1002bae6[2];
extern char rts_command_section_delimiter_1002bae8[2];
extern char rts_command_section_format_1002baec[6];
extern char rts_command_key_delimiter_1002baf2[2];
extern char rts_command_value_delimiter_1002baf4[2];
extern char rts_command_assignment_separator_1002baf6[2];

void __cdecl rts_profile_command_option_10011570(std::int32_t, char*);
char* __cdecl rts_profile_find_marker_100172d0(const char*, const char*);
std::int32_t __cdecl rts_profile_compare_prefix_10018240(const char*, const char*, std::uint32_t);

}
