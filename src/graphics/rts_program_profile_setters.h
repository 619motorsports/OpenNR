#pragma once

#include "rts_program_profile_native.h"

namespace nr2003::network {

extern char rts_program_profile_assignment_format_1002b9e4[6];
extern char rts_program_profile_new_section_format_1002b9ec[5];
extern char rts_program_profile_set_number_format_1002b9f4[3];

std::uint32_t __fastcall rts_program_profile_set_text_1000da20(std::uint8_t*, void*, const char*, const char*, const char*, std::uint32_t);
std::uint32_t __fastcall rts_program_profile_set_integer_1000dc70(std::uint8_t*, void*, const char*, const char*, std::int32_t, std::uint32_t);

}
