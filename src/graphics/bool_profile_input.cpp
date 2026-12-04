#include "startup_graphics_options.h"

namespace nr2003::graphics {

// NR2003.exe 00422FC0..00422FE1.
ProfileSingleValueBool* __fastcall bool_profile_delete_00422fc0(ProfileSingleValueBool* profile, void*, std::uint8_t flags) {
    profile->value.destroy_005cfcd2();
    if ((flags & 1) && profile) core::memory_free_005cfccc(profile);
    return profile;
}

}
