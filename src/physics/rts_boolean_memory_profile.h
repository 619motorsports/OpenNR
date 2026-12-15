#pragma once
#include "../platform/msvc_alias.h"

#include "rts_profile_construction.h"
#include "rts_custom_memory.h"

namespace nr::physics {
#pragma pack(push, 1)
struct RtsBooleanProfile {
    nr2003::core::SeriesProfileValue value;
    nr2003::core::ProfileFieldPtr<std::uint8_t*> destination;
    std::uint8_t default_value;
    std::uint8_t current_value;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(RtsBooleanProfile) == 40), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsBooleanProfile, destination) == 0x22), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsBooleanProfile, default_value) == 0x26), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsBooleanProfile, current_value) == 0x27), "");
extern RtsBooleanProfile rts_statistics_profile_1003df30;
extern std::uint8_t rts_memory_report_peak_10045120[1];
extern char rts_statistics_description_1002b54c[32];
extern char rts_statistics_key_1002b56c[13];
extern char rts_statistics_section_1002b57c[7];
using RtsBooleanProfileTable = RtsScalarProfileTable<RtsBooleanProfile, std::uint8_t>;
extern "C" const RtsBooleanProfileTable rts_boolean_profile_table_10025354;
void __cdecl rts_initializer_1000b0f0();
void __cdecl rts_construct_statistics_profile_1000b100();
void __cdecl rts_register_statistics_exit_1000b150();
void __cdecl rts_statistics_exit_1000b160();
void __fastcall rts_boolean_set_10002f80(RtsBooleanProfile*, void*, char*, bool);
void __fastcall rts_boolean_initialize_10003cc0(RtsBooleanProfile*, void*, std::int32_t, const char*, const char*, const char*, std::uint8_t*, std::int32_t, std::int32_t);
void* __fastcall rts_boolean_reset_default_10003d00(RtsBooleanProfile*, void*);
void* __fastcall rts_boolean_restore_10003d10(RtsBooleanProfile*, void*);
std::uint32_t __fastcall rts_boolean_equals_default_10003d20(RtsBooleanProfile*, void*);
const char* __fastcall rts_boolean_value_string_10003d40(RtsBooleanProfile*, void*, char*, std::uint32_t);
const char* __fastcall rts_boolean_default_string_10003d70(RtsBooleanProfile*, void*, char*, std::uint32_t);
const char* __fastcall rts_boolean_parsed_string_10003da0(RtsBooleanProfile*, void*, char*, std::uint32_t);
RtsBooleanProfile* __fastcall rts_boolean_delete_1000cd10(RtsBooleanProfile*, void*, std::uint8_t);
}
