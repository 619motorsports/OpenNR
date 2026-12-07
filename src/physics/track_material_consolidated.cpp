#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "track_material_profile.h"
#include "core/series_flag.h"
#include "track_material_profile_lifetime.h"
#include "core/crt_startup.h"
#include <cstring>

// === src/physics/track_material_record.cpp ===
namespace nr::physics {

// Main 00510040, 61 bytes. Preserve raw bits and ordered overlapping copies.
void __cdecl write_track_material_record_00510040(const void* record) {
    const auto* words=static_cast<const volatile std::uint32_t*>(record);
    *reinterpret_cast<volatile std::uint32_t*>(&track_tire_wear_0074b9d8)=words[20];
    *reinterpret_cast<volatile std::uint32_t*>(&track_tire_heat_0074b9dc)=words[21];
    *reinterpret_cast<volatile std::uint32_t*>(&track_tire_wear_loss)=words[22];
    *reinterpret_cast<volatile std::uint32_t*>(&track_tire_wear_exp)=words[23];
    for (std::uint32_t index=0;index!=20;++index) {
        static_cast<volatile std::uint32_t*>(track_material_grips_0074fb30)[index]=words[index];
    }
}

}

// === src/physics/track_material_auxiliary.cpp ===
// NR2003.exe 0x005100E0: returns track_material_auxiliary_006f65c0[index] for
// index <= 19, or 0.0f otherwise. Returns float in x87 ST(0) and aliases the
// legacy void-declared C++ symbol for callers.
extern "C" float __cdecl track_material_auxiliary_005100e0_impl(std::uint32_t index) {
    float value = 0.0f;
    if (index <= 0x13u) {
        std::memcpy(&value, &nr::physics::track_material_auxiliary_006f65c0[index], sizeof(value));
    } else {
        std::memcpy(&value, &nr::physics::track_zero_006ea454, sizeof(value));
    }
    return value;
}

#if defined(_MSC_VER)
#pragma comment(linker, "/alternatename:?track_material_auxiliary_005100e0@physics@nr@@YAXI@Z=_track_material_auxiliary_005100e0_impl")
#endif

// === src/physics/track_material_data.cpp ===
namespace nr::physics {

float track_tire_heat_0074b9dc = 1.0F;
std::uint32_t track_material_grips_0074fb30[20] = {
    0x3F800000U, 0x3F800000U, 0x3F75C28FU, 0x3F75C28FU, 0x3F666666U, 0x3F147AE1U, 0x3F266666U, 0x3F4CCCCDU, 0x3F4CCCCDU, 0x3DCCCCCDU, 0x3F666666U, 0x3F800000U, 0x3EE66666U, 0x3F333333U, 0x3ECCCCCDU, 0x3ECCCCCDU, 0x3F4CCCCDU, 0x3F666666U, 0x3F800000U, 0x3F800000U
};
const std::uint32_t track_material_scales_006f6570[20] = {
    0x3F4CCCCDU, 0x3F4CCCCDU, 0x3F449BA6U, 0x3F449BA6U, 0x3F3851EBU, 0x3EED9168U, 0x3F051EB8U, 0x3F23D70BU, 0x3F23D70BU, 0x3DA3D70BU, 0x3F3851EBU, 0x3F4CCCCDU, 0x3EB851EBU, 0x3F0F5C29U, 0x3EA3D70BU, 0x3EA3D70BU, 0x3F23D70BU, 0x3F3851EBU, 0x3F4CCCCDU, 0x3F4CCCCDU
};
const std::uint32_t track_material_auxiliary_006f65c0[20] = {
    0x00000000U, 0x3F800000U, 0x3F666666U, 0x3F666666U, 0x3F19999AU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3F333333U, 0x00000000U, 0x00000000U, 0x3DCCCCCDU, 0x00000000U, 0x00000000U, 0x00000000U, 0x3F000000U, 0x00000000U, 0x00000000U
};
const std::uint32_t track_profile_sentinel_006f4610 = 0xCCEB79A3U;

}

// === src/physics/track_material_profile_initialize.cpp ===
namespace nr::physics {

// Main 0050F800..0050F82A, 43 bytes. Publish the table before the sparse field clears.
__declspec(noinline) void __cdecl initialize_track_wear_profile_0050f800() {
    auto* record = static_cast<volatile std::uint8_t*>(track_wear_profile_00ba72b8);
    *reinterpret_cast<void** volatile*>(record) = float_profile_table_006ed6e8;
    *reinterpret_cast<volatile std::uint32_t*>(record + 8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 12) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 16) = 0;
    record[28] = 0;
    record[29] = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 30) = 0;
}

// Main 0050F860..0050F88A, 43 bytes. Publish the table before the sparse field clears.
__declspec(noinline) void __cdecl initialize_track_loss_profile_0050f860() {
    auto* record = static_cast<volatile std::uint8_t*>(track_loss_profile_00bcf6fc);
    *reinterpret_cast<void** volatile*>(record) = float_profile_table_006ed6e8;
    *reinterpret_cast<volatile std::uint32_t*>(record + 8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 12) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 16) = 0;
    record[28] = 0;
    record[29] = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 30) = 0;
}

// Main 0050F8C0..0050F8EA, 43 bytes. Publish the table before the sparse field clears.
__declspec(noinline) void __cdecl initialize_track_exponent_profile_0050f8c0() {
    auto* record = static_cast<volatile std::uint8_t*>(track_exponent_profile_00bc0bc8);
    *reinterpret_cast<void** volatile*>(record) = float_profile_table_006ed6e8;
    *reinterpret_cast<volatile std::uint32_t*>(record + 8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 12) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 16) = 0;
    record[28] = 0;
    record[29] = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 30) = 0;
}

// Main 0050F920..0050F94A, 43 bytes. Publish the table before the sparse field clears.
__declspec(noinline) void __cdecl initialize_track_heat_profile_0050f920() {
    auto* record = static_cast<volatile std::uint8_t*>(track_heat_profile_00ba7288);
    *reinterpret_cast<void** volatile*>(record) = float_profile_table_006ed6e8;
    *reinterpret_cast<volatile std::uint32_t*>(record + 8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 12) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 16) = 0;
    record[28] = 0;
    record[29] = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 30) = 0;
}

// Main 0050F9F0..0050FA1A, 43 bytes. Publish the table before the sparse field clears.
__declspec(noinline) void __cdecl initialize_track_wear_override_profile_0050f9f0() {
    auto* record = static_cast<volatile std::uint8_t*>(track_wear_override_profile_00bb3f60);
    *reinterpret_cast<void** volatile*>(record) = float_profile_table_006ed6e8;
    *reinterpret_cast<volatile std::uint32_t*>(record + 8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 12) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 16) = 0;
    record[28] = 0;
    record[29] = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 30) = 0;
}

// Main 0050FA50..0050FA7A, 43 bytes. Publish the table before the sparse field clears.
__declspec(noinline) void __cdecl initialize_track_loss_override_profile_0050fa50() {
    auto* record = static_cast<volatile std::uint8_t*>(track_loss_override_profile_00ba7250);
    *reinterpret_cast<void** volatile*>(record) = float_profile_table_006ed6e8;
    *reinterpret_cast<volatile std::uint32_t*>(record + 8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 12) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 16) = 0;
    record[28] = 0;
    record[29] = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 30) = 0;
}

// Main 0050FAB0..0050FADA, 43 bytes. Publish the table before the sparse field clears.
__declspec(noinline) void __cdecl initialize_track_exponent_override_profile_0050fab0() {
    auto* record = static_cast<volatile std::uint8_t*>(track_exponent_override_profile_00bcf6c0);
    *reinterpret_cast<void** volatile*>(record) = float_profile_table_006ed6e8;
    *reinterpret_cast<volatile std::uint32_t*>(record + 8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 12) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 16) = 0;
    record[28] = 0;
    record[29] = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 30) = 0;
}

// Main 0050FB10..0050FB3A, 43 bytes. Publish the table before the sparse field clears.
__declspec(noinline) void __cdecl initialize_track_heat_override_profile_0050fb10() {
    auto* record = static_cast<volatile std::uint8_t*>(track_heat_override_profile_00ba721c);
    *reinterpret_cast<void** volatile*>(record) = float_profile_table_006ed6e8;
    *reinterpret_cast<volatile std::uint32_t*>(record + 8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 12) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 16) = 0;
    record[28] = 0;
    record[29] = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 30) = 0;
}

}

// === src/physics/track_material_profile_startup.cpp ===
namespace nr::physics {

// Main 0050F7F0..0050F7F9, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_wear_profile_0050f7f0() {
    initialize_track_wear_profile_0050f800();
    register_track_wear_profile_0050f830();
}

// Main 0050F850..0050F859, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_loss_profile_0050f850() {
    initialize_track_loss_profile_0050f860();
    register_track_loss_profile_0050f890();
}

// Main 0050F8B0..0050F8B9, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_exponent_profile_0050f8b0() {
    initialize_track_exponent_profile_0050f8c0();
    register_track_exponent_profile_0050f8f0();
}

// Main 0050F910..0050F919, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_heat_profile_0050f910() {
    initialize_track_heat_profile_0050f920();
    register_track_heat_profile_0050f950();
}

// Main 0050F970..0050F979, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_materials_profile_0050f970() {
    initialize_track_material_profiles_0050f980();
    register_track_materials_profile_0050f9b0();
}

// Main 0050F9E0..0050F9E9, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_wear_override_profile_0050f9e0() {
    initialize_track_wear_override_profile_0050f9f0();
    register_track_wear_override_profile_0050fa20();
}

// Main 0050FA40..0050FA49, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_loss_override_profile_0050fa40() {
    initialize_track_loss_override_profile_0050fa50();
    register_track_loss_override_profile_0050fa80();
}

// Main 0050FAA0..0050FAA9, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_exponent_override_profile_0050faa0() {
    initialize_track_exponent_override_profile_0050fab0();
    register_track_exponent_override_profile_0050fae0();
}

// Main 0050FB00..0050FB09, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_heat_override_profile_0050fb00() {
    initialize_track_heat_override_profile_0050fb10();
    register_track_heat_override_profile_0050fb40();
}

// Main 0050FB60..0050FB69, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_material_overrides_profile_0050fb60() {
    initialize_track_material_override_profiles_0050fb70();
    register_track_material_overrides_profile_0050fba0();
}

}

// === src/physics/track_material_profile_register.cpp ===
namespace nr::physics {

// Main 0050F830..0050F83B, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_wear_profile_0050f830() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_wear_profile_0050f840);
}

// Main 0050F890..0050F89B, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_loss_profile_0050f890() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_loss_profile_0050f8a0);
}

// Main 0050F8F0..0050F8FB, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_exponent_profile_0050f8f0() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_exponent_profile_0050f900);
}

// Main 0050F950..0050F95B, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_heat_profile_0050f950() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_heat_profile_0050f960);
}

// Main 0050F9B0..0050F9BB, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_materials_profile_0050f9b0() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_materials_profile_0050f9c0);
}

// Main 0050FA20..0050FA2B, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_wear_override_profile_0050fa20() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_wear_override_profile_0050fa30);
}

// Main 0050FA80..0050FA8B, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_loss_override_profile_0050fa80() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_loss_override_profile_0050fa90);
}

// Main 0050FAE0..0050FAEB, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_exponent_override_profile_0050fae0() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_exponent_override_profile_0050faf0);
}

// Main 0050FB40..0050FB4B, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_heat_override_profile_0050fb40() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_heat_override_profile_0050fb50);
}

// Main 0050FBA0..0050FBAB, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_material_overrides_profile_0050fba0() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_material_overrides_profile_0050fbb0);
}

}

// === src/physics/track_material_profile_destroy.cpp ===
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
    Word cursor = nr::platform::ptr_to_u32(track_material_profiles_00b9cbc0) + 0x398u;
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
    Word cursor = nr::platform::ptr_to_u32(track_material_override_profiles_00bc0bf8) + 0x398u;
    for (Word remaining = 20; remaining != 0; --remaining) {
        cursor -= 0x2Eu;
        reinterpret_cast<nr2003::core::SeriesProfileValue*>(cursor)->destroy_005cfcd2();
    }
}

}

// === src/physics/track_material_arrays_initialize.cpp ===
namespace nr::physics {

NR_ASSERT_LAYOUT_32((sizeof(track_material_profiles_00b9cbc0) == 20 * sizeof(PhysicsFloatProfile)), "");
NR_ASSERT_LAYOUT_32((sizeof(track_material_override_profiles_00bc0bf8) == sizeof(track_material_profiles_00b9cbc0)), "");

// Main 0050F980, 43 bytes. Leave the other packed fields untouched.
void __cdecl initialize_track_material_profiles_0050f980() {
    for (std::uint32_t index=0;index!=20;++index) {
        auto* record=static_cast<volatile std::uint8_t*>(track_material_profiles_00b9cbc0)+index*sizeof(PhysicsFloatProfile);
        *reinterpret_cast<volatile std::uint32_t*>(record+8)=0;
        *reinterpret_cast<volatile std::uint32_t*>(record+12)=0;
        *reinterpret_cast<volatile std::uint32_t*>(record+16)=0;
        record[28]=0;
        record[29]=0;
        *reinterpret_cast<volatile std::uint32_t*>(record+30)=0;
        *reinterpret_cast<void** volatile*>(record)=float_profile_table_006ed6e8;
    }
}

// Main 0050FB70, 43 bytes. Publish the table after the sparse field stores.
void __cdecl initialize_track_material_override_profiles_0050fb70() {
    for (std::uint32_t index=0;index!=20;++index) {
        auto* record=static_cast<volatile std::uint8_t*>(track_material_override_profiles_00bc0bf8)+index*sizeof(PhysicsFloatProfile);
        *reinterpret_cast<volatile std::uint32_t*>(record+8)=0;
        *reinterpret_cast<volatile std::uint32_t*>(record+12)=0;
        *reinterpret_cast<volatile std::uint32_t*>(record+16)=0;
        record[28]=0;
        record[29]=0;
        *reinterpret_cast<volatile std::uint32_t*>(record+30)=0;
        *reinterpret_cast<void** volatile*>(record)=float_profile_table_006ed6e8;
    }
}

}

// === src/physics/track_material_profile_metadata.cpp ===
namespace nr::physics {
namespace {
char text_0074b88c[] = "track_tire_wear";
char text_0074b8a0[] = "track_tire_heat";
char text_0074b8b4[] = "track_tire_wear_loss";
char text_0074b8d0[] = "track_tire_wear_exp";
char text_0074b8e8[] = "relative tire wear (>1.0 -> more wear)";
char text_0074b914[] = "relative tire heating (>1.0 -> more heat)";
char text_0074b944[] = "% grip lost for fully worn tire (0.2 -> 20% of grip lost)";
char text_0074b988[] = "controls grip/wear curve (<1.0 -> more wear at beginning, >1.0 more at end)";
char text_0074f638[] = "track_undefined_grip";
char text_0074f650[] = "track_asphalt_grip";
char text_0074f664[] = "track_concrete_grip";
char text_0074f678[] = "track_rumble_grip";
char text_0074f68c[] = "track_paint_grip";
char text_0074f6a0[] = "track_grass_grip";
char text_0074f6b4[] = "track_dirt_grip";
char text_0074f6c4[] = "track_sand_grip";
char text_0074f6d4[] = "track_gravel_grip";
char text_0074f6e8[] = "track_water_grip";
char text_0074f6fc[] = "track_armco_grip";
char text_0074f710[] = "track_tire_wall_grip";
char text_0074f728[] = "track_haybale_grip";
char text_0074f73c[] = "track_chain_fence_grip";
char text_0074f754[] = "track_shrub_grip";
char text_0074f768[] = "track_forest_grip";
char text_0074f77c[] = "track_wood_fence_grip";
char text_0074f794[] = "track_chassis_grip";
char text_0074f7a8[] = "track_opp_wheel_grip";
char text_0074f7c0[] = "track_wheel_grip";
char text_0074f828[] = "relative grip for undefined material";
char text_0074f850[] = "relative grip for asphalt material";
char text_0074f874[] = "relative grip for concrete material";
char text_0074f898[] = "relative grip for rumble strip";
char text_0074f8b8[] = "relative grip for paint material";
char text_0074f8dc[] = "relative grip for grass material";
char text_0074f900[] = "relative grip for sand material";
char text_0074f920[] = "relative grip for gravel material";
char text_0074f944[] = "relative grip for water material";
char text_0074f968[] = "relative grip for armco material";
char text_0074f98c[] = "relative grip for tire wall material";
char text_0074f9b4[] = "relative grip for hay bale material";
char text_0074f9d8[] = "relative grip for chain fence material";
char text_0074fa00[] = "relative grip for shrub material";
char text_0074fa24[] = "relative grip for forest material";
char text_0074fa48[] = "relative grip for wood fence material";
char text_0074fa70[] = "relative grip for chassis material";
char text_0074fa94[] = "relative grip for opp wheel material";
char text_0074fabc[] = "relative grip for wheel material";
}

const char* track_profile_pointer_0074b89c = text_0074b88c;
const char* track_profile_pointer_0074b8b0 = text_0074b8a0;
const char* track_profile_pointer_0074b8cc = text_0074b8b4;
const char* track_profile_pointer_0074b8e4 = text_0074b8d0;
const char* track_profile_pointer_0074b910 = text_0074b8e8;
const char* track_profile_pointer_0074b940 = text_0074b914;
const char* track_profile_pointer_0074b980 = text_0074b944;
const char* track_profile_pointer_0074b9d4 = text_0074b988;
const char* track_material_keys_0074f7d8[20] = {
    text_0074f638, text_0074f650, text_0074f664, text_0074f678, text_0074f68c, text_0074f6a0, text_0074f6b4, text_0074f6c4, text_0074f6d4, text_0074f6e8, text_0074f6fc, text_0074f710, text_0074f728, text_0074f73c, text_0074f754, text_0074f768, text_0074f77c, text_0074f794, text_0074f7a8, text_0074f7c0
};
const char* track_material_descriptions_0074fae0[20] = {
    text_0074f828, text_0074f850, text_0074f874, text_0074f898, text_0074f8b8, text_0074f8dc, text_0074f900, text_0074f920, text_0074f944, text_0074f968, text_0074f98c, text_0074f9b4, text_0074f9d8, text_0074fa00, text_0074fa24, text_0074fa48, text_0074fa70, text_0074fa94, text_0074fabc, nullptr
};
char track_profile_text_0074b9e8[6] = "track";
char track_profile_text_0074b9f0[6] = "track";
char track_profile_text_0074b9f8[6] = "track";
char track_profile_text_0074ba00[6] = "track";
char track_profile_text_0074ba08[7] = "track_";
char track_profile_text_0074ba10[6] = "track";

}
