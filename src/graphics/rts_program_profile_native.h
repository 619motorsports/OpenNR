#pragma once

#include <cstdint>

namespace nr2003::network {

extern const std::uint32_t rts_program_profile_table_100253b0[1];
extern char rts_program_profile_number_format_1002b9f8[3];
extern char rts_program_profile_section_format_1002ba00[5];

std::uint8_t* __fastcall rts_program_profile_construct_1000d880(std::uint8_t*, void*);
std::uint8_t* __fastcall rts_program_profile_open_1000d8a0(std::uint8_t*, void*, const char*);
void __fastcall rts_program_profile_destroy_1000d8e0(std::uint8_t*, void*);
std::uint8_t* __fastcall rts_program_profile_delete_1000fd30(std::uint8_t*, void*, std::uint32_t);
std::uint32_t __fastcall rts_program_profile_get_text_1000dcb0(std::uint8_t*, void*, const char*, const char*, char*, const char*, std::uint32_t);
std::uint32_t __fastcall rts_program_profile_get_integer_1000dd80(std::uint8_t*, void*, const char*, const char*, std::int32_t*, std::int32_t);
std::uint8_t* __fastcall rts_program_profile_find_section_1000e000(std::uint8_t*, void*, const char*);
std::uint8_t* __fastcall rts_program_profile_find_entry_1000e090(std::uint8_t*, void*, const char*, const char*);

}
