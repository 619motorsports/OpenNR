#include "track_material_profile_lifetime.h"
#include "core/crt_startup.h"

namespace nr::physics {

// Main 0050F840..0050F849, 10 bytes. Use the genuine Main profile destruction thunk.
__declspec(noinline) void __cdecl destroy_track_wear_profile_0050f840() {
    reinterpret_cast<nr2003::core::SeriesProfileValue*>(track_wear_profile_00ba72b8)->destroy_005cfcd2();
}

// Main 0050F8A0..0050F8A9, 10 bytes. Use the genuine Main profile destruction thunk.
__declspec(noinline) void __cdecl destroy_track_loss_profile_0050f8a0() {
    reinterpret_cast<nr2003::core::SeriesProfileValue*>(track_loss_profile_00bcf6fc)->destroy_005cfcd2();
}

// Main 0050F900..0050F909, 10 bytes. Use the genuine Main profile destruction thunk.
__declspec(noinline) void __cdecl destroy_track_exponent_profile_0050f900() {
    reinterpret_cast<nr2003::core::SeriesProfileValue*>(track_exponent_profile_00bc0bc8)->destroy_005cfcd2();
}

// Main 0050F960..0050F969, 10 bytes. Use the genuine Main profile destruction thunk.
__declspec(noinline) void __cdecl destroy_track_heat_profile_0050f960() {
    reinterpret_cast<nr2003::core::SeriesProfileValue*>(track_heat_profile_00ba7288)->destroy_005cfcd2();
}

// Main 0050F9C0..0050F9DB, 28 bytes. Destroy the original twenty strided profiles in reverse order.
__declspec(noinline) void __cdecl destroy_track_materials_profile_0050f9c0() {
    using Word = std::uint32_t;
    Word cursor = reinterpret_cast<Word>(track_material_profiles_00b9cbc0) + 0x398u;
    for (Word remaining = 20; remaining != 0; --remaining) {
        cursor -= 0x2Eu;
        reinterpret_cast<nr2003::core::SeriesProfileValue*>(cursor)->destroy_005cfcd2();
    }
}

// Main 0050FA30..0050FA39, 10 bytes. Use the genuine Main profile destruction thunk.
__declspec(noinline) void __cdecl destroy_track_wear_override_profile_0050fa30() {
    reinterpret_cast<nr2003::core::SeriesProfileValue*>(track_wear_override_profile_00bb3f60)->destroy_005cfcd2();
}

// Main 0050FA90..0050FA99, 10 bytes. Use the genuine Main profile destruction thunk.
__declspec(noinline) void __cdecl destroy_track_loss_override_profile_0050fa90() {
    reinterpret_cast<nr2003::core::SeriesProfileValue*>(track_loss_override_profile_00ba7250)->destroy_005cfcd2();
}

// Main 0050FAF0..0050FAF9, 10 bytes. Use the genuine Main profile destruction thunk.
__declspec(noinline) void __cdecl destroy_track_exponent_override_profile_0050faf0() {
    reinterpret_cast<nr2003::core::SeriesProfileValue*>(track_exponent_override_profile_00bcf6c0)->destroy_005cfcd2();
}

// Main 0050FB50..0050FB59, 10 bytes. Use the genuine Main profile destruction thunk.
__declspec(noinline) void __cdecl destroy_track_heat_override_profile_0050fb50() {
    reinterpret_cast<nr2003::core::SeriesProfileValue*>(track_heat_override_profile_00ba721c)->destroy_005cfcd2();
}

// Main 0050FBB0..0050FBCB, 28 bytes. Destroy the original twenty strided profiles in reverse order.
__declspec(noinline) void __cdecl destroy_track_material_overrides_profile_0050fbb0() {
    using Word = std::uint32_t;
    Word cursor = reinterpret_cast<Word>(track_material_override_profiles_00bc0bf8) + 0x398u;
    for (Word remaining = 20; remaining != 0; --remaining) {
        cursor -= 0x2Eu;
        reinterpret_cast<nr2003::core::SeriesProfileValue*>(cursor)->destroy_005cfcd2();
    }
}

}
