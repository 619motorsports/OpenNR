#pragma once

#include "../core/season_lifetime.h"

namespace nr2003::graphics {

// Recovered ProfileSingleValue<bool, ProfileValue::BOOL_FORMAT> storage.
#pragma pack(push, 1)
struct ProfileSingleValueBool {
    core::SeriesProfileValue value;
    std::uint8_t* destination;
    std::uint8_t default_value;
    std::uint8_t parsed_value;
};
#pragma pack(pop)
static_assert(sizeof(ProfileSingleValueBool) == 0x28);
static_assert(offsetof(ProfileSingleValueBool, destination) == 0x22);
static_assert(offsetof(ProfileSingleValueBool, default_value) == 0x26);
static_assert(offsetof(ProfileSingleValueBool, parsed_value) == 0x27);

extern char renderer_filename_0072c6f8[256];
extern std::uint8_t sequences_enabled_0072d590;
extern std::uint8_t menu_animations_enabled_0072d591;
extern core::SeasonNameProfile renderer_profile_00894ef0;
extern ProfileSingleValueBool sequences_profile_00895a60;
extern ProfileSingleValueBool menu_animations_profile_00895b90;
extern void* bool_profile_table_006ed680[13];
extern core::ExitFunction renderer_startup_entry_0071b950;
extern core::ExitFunction sequences_startup_entries_0071ba74[2];

extern char renderer_description_0072c888[27];
extern char renderer_key_0072c8a4[16];
extern char renderer_section_0072c8b4[9];
extern char sequences_description_0072d700[29];
extern char sequences_key_0072d720[10];
extern char sequences_section_0072d72c[17];
extern char menu_animations_description_0072d740[38];
extern char menu_animations_key_0072d768[25];
extern char menu_animations_section_0072d784[17];
extern char bool_format_0071e860[3];

void __cdecl renderer_profile_startup_0043fa90();
void __cdecl renderer_profile_construct_0043faa0();
void __cdecl renderer_profile_register_0043fb00();
void __cdecl renderer_profile_destroy_0043fb10();
void __cdecl sequences_profile_startup_00442d30();
void __cdecl sequences_profile_construct_00442d40();
void __cdecl sequences_profile_register_00442d90();
void __cdecl sequences_profile_destroy_00442da0();
void __cdecl menu_animations_profile_startup_00442db0();
void __cdecl menu_animations_profile_construct_00442dc0();
void __cdecl menu_animations_profile_register_00442e10();
void __cdecl menu_animations_profile_destroy_00442e20();

ProfileSingleValueBool* __fastcall bool_profile_delete_00422fc0(ProfileSingleValueBool*, void*, std::uint8_t);
void __fastcall bool_profile_SetValue_00401250(ProfileSingleValueBool*, void*, char*, std::uint8_t);
void __fastcall bool_profile_Initialize_00401ff0(ProfileSingleValueBool*, void*, std::int32_t,
    const char*, const char*, const char*, std::uint8_t*, std::int32_t, std::int32_t);
void __fastcall bool_profile_ResetDefaultValue_00402030(ProfileSingleValueBool*, void*);
void __fastcall bool_profile_RestoreDefault_00402040(ProfileSingleValueBool*, void*);
bool __fastcall bool_profile_ValueEqualsDefault_00402050(ProfileSingleValueBool*, void*);
const char* __fastcall bool_profile_ValueStringRep_00402070(ProfileSingleValueBool*, void*, char*, std::uint32_t);
const char* __fastcall bool_profile_DefaultStringRep_004020a0(ProfileSingleValueBool*, void*, char*, std::uint32_t);
const char* __fastcall bool_profile_ParsedStringRep_004020d0(ProfileSingleValueBool*, void*, char*, std::uint32_t);
void check_startup_graphics_options();

}

namespace nr2003::core {
void __cdecl set_sequences_enabled_00443080(std::uint8_t);
void __cdecl set_menu_animations_enabled_004430a0(std::uint8_t);
}
