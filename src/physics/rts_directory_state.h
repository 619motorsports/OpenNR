#pragma once

#include "rts_profile_file_open.h"

namespace nr::physics {

extern volatile std::int32_t rts_directory_depth_1002b3c4;
extern char rts_directory_stack_1003ced8[];

std::uint32_t __cdecl rts_file_get_directory_direct_10005880(char*);
std::uint32_t __cdecl rts_file_get_drive_direct_10005a40(std::uint32_t*);
std::uint32_t __cdecl rts_file_set_drive_direct_10005b00(std::uint32_t);
std::uint32_t __cdecl rts_file_push_directory_direct_10007e60();
std::uint32_t __cdecl rts_file_pop_directory_direct_10007ea0();

// Genuine CRT providers. No host directory implementation supplies them.
std::uint32_t __cdecl rts_get_drive_10017128();
std::int32_t __cdecl rts_set_drive_1001716b(std::uint32_t);

}
