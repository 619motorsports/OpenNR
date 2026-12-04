#pragma once
#include "rts_profile_construction.h"

namespace nr::physics {
using nr2003::core::SeriesIntegerProfile;
extern SeriesIntegerProfile rts_archive_cache_profile_1002fdd8;
extern std::uint8_t rts_archive_cache_limit_1002b198[4];
extern char rts_cache_description_1002b19c[45];
extern char rts_cache_key_1002b1cc[10];
extern char rts_cache_section_1002b1d8[13];
extern char rts_integer_format_1002b1e8[3];
struct IntegerProfileTable;
extern "C" const IntegerProfileTable rts_integer_profile_table_10025214;
void __cdecl rts_initializer_10003050();
void __cdecl rts_construct_cache_profile_10003060();
void __cdecl rts_register_cache_exit_100030b0();
void __cdecl rts_cache_profile_exit_100030c0();
void __fastcall rts_integer_set_10003e70(SeriesIntegerProfile*, void*, char*, bool);
void* __fastcall rts_integer_restore_10003eb0(SeriesIntegerProfile*, void*);
std::uint32_t __fastcall rts_integer_equals_default_10003ec0(SeriesIntegerProfile*, void*);
const char* __fastcall rts_integer_value_string_10003ee0(SeriesIntegerProfile*, void*, char*, std::uint32_t);
const char* __fastcall rts_integer_default_string_10003f10(SeriesIntegerProfile*, void*, char*, std::uint32_t);
const char* __fastcall rts_integer_parsed_string_10003f40(SeriesIntegerProfile*, void*, char*, std::uint32_t);
SeriesIntegerProfile* __fastcall rts_integer_delete_10004190(SeriesIntegerProfile*, void*, std::uint8_t);
void __fastcall rts_integer_initialize_10003e20(SeriesIntegerProfile*, void*, std::int32_t,
    const char*, const char*, const char*, std::uint32_t*, std::int32_t, std::int32_t);
void* __fastcall rts_integer_reset_default_10003e60(SeriesIntegerProfile*, void*);
}
