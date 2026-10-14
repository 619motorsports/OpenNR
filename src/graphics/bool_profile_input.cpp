#include "startup_graphics_options.h"

namespace nr2003::graphics {

// NR2003.exe 00401250..00401294; recovered SetValue.
void __fastcall bool_profile_SetValue_00401250(ProfileSingleValueBool* profile, void*, char* input, std::uint8_t parsed) {
    std::int32_t number;
    if (core::scan_006c4ac9(input, bool_format_0071e860, &number) == 1)
        *profile->destination = number != 0;
    else
        *profile->destination = profile->default_value;
    if (parsed) profile->parsed_value = *profile->destination;
}

// NR2003.exe 00401FF0..0040202A; recovered Initialize.
void __fastcall bool_profile_Initialize_00401ff0(ProfileSingleValueBool* profile, void*, std::int32_t file,
    const char* section, const char* key, const char* description, std::uint8_t* destination,
    std::int32_t save_file, std::int32_t save_command) {
    profile->value.initialize_005cfcc6(file, section, key, description, save_file, save_command);
    profile->destination = destination;
    profile->default_value = *destination;
    profile->parsed_value = *destination;
}

// NR2003.exe 00422FC0..00422FE1.
ProfileSingleValueBool* __fastcall bool_profile_delete_00422fc0(ProfileSingleValueBool* profile, void*, std::uint8_t flags) {
    profile->value.destroy_005cfcd2();
    if ((flags & 1) && profile) core::memory_free_005cfccc(profile);
    return profile;
}

}
