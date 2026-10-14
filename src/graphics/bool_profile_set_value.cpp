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

}
