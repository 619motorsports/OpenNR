#pragma once
#include <cstdint>

namespace nr2003::core {
extern char player_first_name_00897f3c[];
extern char player_last_name_00897f4c[];
extern char player_directory_seed_00898783;
extern char player_first_seed_0089878a;
extern char player_last_seed_0089878b;
extern char player_root_0072e1a0[];
extern char player_filename_0072e1a8[];
extern std::uint16_t player_separator_0072e1dc;
extern char player_separator_end_0072e1de;

void __cdecl build_player_directory_00445080(char*, std::uint32_t);
void __cdecl format_player_directory_00445a80(char*, std::uint32_t, const char*, const char*);
void __cdecl trim_player_name_00425ee0(char*, std::uint32_t);
std::uint32_t __cdecl is_alnum_006c4d21(std::int32_t);
}
