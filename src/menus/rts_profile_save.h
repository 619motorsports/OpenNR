#pragma once

#include <cstdint>

namespace nr::physics {
extern char rts_profile_initial_section_1002bb14[];
extern char rts_profile_section_format_1002bb18[];
extern char rts_profile_key_format_1002bb24[];
extern char rts_profile_value_format_1002bb28[];
extern char rts_profile_padding_format_1002bb2c[];
extern char rts_profile_description_format_1002bb30[];
extern char rts_profile_newline_format_1002bb38[];

std::uint32_t __cdecl rts_save_profiles_10010e30(std::int32_t, const char*);
std::uint32_t __cdecl rts_serialize_profiles_10011af0(std::int32_t, void*);
std::uint32_t __cdecl rts_profile_printf_100065c0(void*, const char*, ...);
}
