#pragma once
#include "../platform/msvc_alias.h"

#include "rts_profile_construction.h"
#include "rts_custom_memory.h"

namespace nr::physics {
#pragma pack(push, 1)
struct RtsUnsignedProfile {
    nr2003::core::SeriesProfileValue value;
    nr2003::core::ProfileFieldPtr<std::uint32_t*> destination;
    std::uint32_t default_value;
    std::uint32_t current_value;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(RtsUnsignedProfile) == 46), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsUnsignedProfile, destination) == 0x22), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsUnsignedProfile, default_value) == 0x26), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsUnsignedProfile, current_value) == 0x2a), "");
using RtsUnsignedProfileTable = RtsScalarProfileTable<RtsUnsignedProfile, std::uint32_t>;
extern "C" const RtsUnsignedProfileTable rts_unsigned_profile_table_10025320;
extern char rts_unsigned_format_1002b60c[4];
extern RtsUnsignedProfile rts_pool_size_profile_1003efe0;
extern char rts_pool_size_description_1002b4a8[18];
extern char rts_pool_size_key_1002b4bc[9];
extern char rts_pool_size_section_1002b4c8[7];
void __cdecl rts_initializer_1000af70();
void __cdecl rts_construct_pool_size_profile_1000af80();
void __cdecl rts_register_pool_size_exit_1000afd0();
void __cdecl rts_pool_size_exit_1000afe0();
extern RtsUnsignedProfile rts_empty_pools_profile_1003ef80;
extern char rts_empty_pools_description_1002b4d0[30];
extern char rts_empty_pools_key_1002b4f0[14];
extern char rts_empty_pools_section_1002b500[7];
void __cdecl rts_initializer_1000aff0();
void __cdecl rts_construct_empty_pools_profile_1000b000();
void __cdecl rts_register_empty_pools_exit_1000b050();
void __cdecl rts_empty_pools_exit_1000b060();
extern RtsUnsignedProfile rts_block_size_profile_1003efb0;
extern char rts_block_size_description_1002b508[43];
extern char rts_block_size_key_1002b534[13];
extern char rts_block_size_section_1002b544[7];
void __cdecl rts_initializer_1000b070();
void __cdecl rts_construct_block_size_profile_1000b080();
void __cdecl rts_register_block_size_exit_1000b0d0();
void __cdecl rts_block_size_exit_1000b0e0();
extern RtsUnsignedProfile rts_reserved_memory_profile_1003df00;
extern char rts_reserved_memory_description_1002b584[51];
extern char rts_reserved_memory_key_1002b5b8[18];
extern char rts_reserved_memory_section_1002b5cc[7];
void __cdecl rts_initializer_1000b170();
void __cdecl rts_construct_reserved_memory_profile_1000b180();
void __cdecl rts_register_reserved_memory_exit_1000b1d0();
void __cdecl rts_reserved_memory_exit_1000b1e0();
void __fastcall rts_unsigned_set_1000cc10(RtsUnsignedProfile*, void*, char*, bool);
void* __fastcall rts_unsigned_restore_1000cc50(RtsUnsignedProfile*, void*);
std::uint32_t __fastcall rts_unsigned_equals_default_1000cc60(RtsUnsignedProfile*, void*);
const char* __fastcall rts_unsigned_value_string_1000cc80(RtsUnsignedProfile*, void*, char*, std::uint32_t);
const char* __fastcall rts_unsigned_default_string_1000ccb0(RtsUnsignedProfile*, void*, char*, std::uint32_t);
const char* __fastcall rts_unsigned_parsed_string_1000cce0(RtsUnsignedProfile*, void*, char*, std::uint32_t);
RtsUnsignedProfile* __fastcall rts_unsigned_delete_1000cd40(RtsUnsignedProfile*, void*, std::uint8_t);
void __fastcall rts_unsigned_initialize_1000cbc0(RtsUnsignedProfile*, void*, std::int32_t,
    const char*, const char*, const char*, std::uint32_t*, std::int32_t, std::int32_t);
void* __fastcall rts_unsigned_reset_default_1000cc00(RtsUnsignedProfile*, void*);
}
