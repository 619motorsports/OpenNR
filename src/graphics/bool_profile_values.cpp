#include "startup_graphics_options.h"

namespace nr2003::graphics {

// NR2003.exe 00402030..00402038; recovered ResetDefaultValue.
void __fastcall bool_profile_ResetDefaultValue_00402030(ProfileSingleValueBool* profile, void*) {
    profile->default_value = *profile->destination;
}

// NR2003.exe 00402040..00402048; recovered RestoreDefault.
void __fastcall bool_profile_RestoreDefault_00402040(ProfileSingleValueBool* profile, void*) {
    *profile->destination = profile->default_value;
}

// NR2003.exe 00402050..00402061; recovered ValueEqualsDefault.
bool __fastcall bool_profile_ValueEqualsDefault_00402050(ProfileSingleValueBool* profile, void*) {
    return *profile->destination == profile->default_value;
}

// NR2003.exe 00402070..0040209C; recovered ValueStringRep.
const char* __fastcall bool_profile_ValueStringRep_00402070(ProfileSingleValueBool* profile, void*, char* output, std::uint32_t capacity) {
    if (capacity < 20) return nullptr;
    core::format_006c4f81(output, bool_format_0071e860, *profile->destination);
    return output;
}

// NR2003.exe 004020A0..004020CA; recovered DefaultStringRep.
const char* __fastcall bool_profile_DefaultStringRep_004020a0(ProfileSingleValueBool* profile, void*, char* output, std::uint32_t capacity) {
    if (capacity < 20) return nullptr;
    core::format_006c4f81(output, bool_format_0071e860, profile->default_value);
    return output;
}

// NR2003.exe 004020D0..004020FA; recovered ParsedStringRep.
const char* __fastcall bool_profile_ParsedStringRep_004020d0(ProfileSingleValueBool* profile, void*, char* output, std::uint32_t capacity) {
    if (capacity < 20) return nullptr;
    core::format_006c4f81(output, bool_format_0071e860, profile->parsed_value);
    return output;
}

}
