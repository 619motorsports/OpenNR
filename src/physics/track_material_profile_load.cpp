#include "../platform/msvc_alias.h"
#include "track_material_profile.h"
#include "core/series_flag.h"
#include "core/x87_trig.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "core/server_material_state.h"
#include "runtime/rts.h"

extern "C" void __fastcall server_season_initialize_005cf7d6(
    nr2003::core::SeriesProfileValue*, void*, std::int32_t, const char*, const char*, const char*,
    std::int32_t, std::int32_t);
extern "C" void __fastcall server_season_uninitialize_005cf7d0(nr2003::core::SeriesProfileValue*, void*);

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
#else
namespace nr::physics {
#endif

namespace {
using nr::physics::PhysicsFloatProfile;
using nr2003::core::X87Order;
using nr2003::core::binding_compare_float;
using nr2003::core::binding_copy_float;
using nr2003::core::binding_load_float;
using nr2003::core::binding_multiply_float;
using nr2003::core::binding_store_float;

constexpr unsigned material_count = 20;
constexpr std::int32_t profile_file = 0x28;
constexpr std::uint32_t missing_override = 0xcceb79a3u;
constexpr auto missing_float = __builtin_bit_cast(float, missing_override);
constexpr std::uint32_t unit_grip = 0x3f800000u;

struct RawWord { std::uint32_t value; } __attribute__((packed, may_alias));

auto& word(volatile void* value) { return *static_cast<volatile RawWord*>(value); }
auto& profile(std::uint8_t* data) { return *reinterpret_cast<PhysicsFloatProfile*>(data); }
auto& scalar(volatile void* data) { return *static_cast<volatile float*>(data); }
void* output(volatile float& value) { return const_cast<float*>(&value); }

struct ScalarBinding {
    std::uint8_t* base;
    std::uint8_t* category;
    volatile float* live;
    volatile void* replacement;
    const char* section;
};
struct ProfileText {
    const char* key;
    const char* description;
};

#if defined(NR2003_SERVER_FOREGROUND)
template<std::uint32_t Address>
constexpr auto* cell() {
    NR_ASSERT_LAYOUT_32((Address >= 0x760000 && Address - 0x760000 < sizeof server_zero_state_00760000), "");
    return server_zero_state_00760000 + (Address - 0x760000);
}

// Server 0074AA50..0074AA68 hold separate base section strings.
constexpr char base_sections[][6]{"track", "track", "track", "track", "track"};
constexpr char prefix[] = "track_";
constexpr ScalarBinding scalars[]{
    {cell<0xba6328>(), cell<0xbb2fd0>(), &track_tire_wear_0074aa40, cell<0xbac984>(), base_sections[0]},
    {cell<0xba62f8>(), cell<0xba628c>(), &track_tire_heat_0074aa44, cell<0xbac994>(), base_sections[1]},
    {cell<0xbce76c>(), cell<0xba62c0>(), &track_tire_wear_loss_0074aa48, cell<0xba6358>(), base_sections[2]},
    {cell<0xbbfc38>(), cell<0xbce730>(), &track_tire_wear_exponent_0074aa4c, cell<0xbac98c>(), base_sections[3]},
};
constexpr auto* section_bytes = cell<0xba6248>();
constexpr auto* replacement_bytes = cell<0xba61e0>();
constexpr auto* base_profiles = cell<0xb9bc30>();
constexpr auto* category_profiles = cell<0xbbfc68>();
constexpr auto* base_grips = track_material_grips_0074eb98;
constexpr auto* material_section = base_sections[4];
constexpr auto category_name = series_category_name_0056bc00;

// Server 0074E840, 0074EB48. The descriptions follow the stock table order.
constexpr ProfileText scalar_texts[]{
    {"track_tire_wear", "relative tire wear (>1.0 -> more wear)"},
    {"track_tire_heat", "relative tire heating (>1.0 -> more heat)"},
    {"track_tire_wear_loss", "% grip lost for fully worn tire (0.2 -> 20% of grip lost)"},
    {"track_tire_wear_exp", "controls grip/wear curve (<1.0 -> more wear at beginning, >1.0 more at end)"},
};
constexpr ProfileText material_texts[material_count]{
    {"track_undefined_grip", "relative grip for undefined material"},
    {"track_asphalt_grip", "relative grip for asphalt material"},
    {"track_concrete_grip", "relative grip for concrete material"},
    {"track_rumble_grip", "relative grip for rumble strip"},
    {"track_paint_grip", "relative grip for paint material"},
    {"track_grass_grip", "relative grip for grass material"},
    {"track_dirt_grip", "relative grip for sand material"},
    {"track_sand_grip", "relative grip for gravel material"},
    {"track_gravel_grip", "relative grip for water material"},
    {"track_water_grip", "relative grip for armco material"},
    {"track_armco_grip", "relative grip for tire wall material"},
    {"track_tire_wall_grip", "relative grip for hay bale material"},
    {"track_haybale_grip", "relative grip for chain fence material"},
    {"track_chain_fence_grip", "relative grip for shrub material"},
    {"track_shrub_grip", "relative grip for forest material"},
    {"track_forest_grip", "relative grip for wood fence material"},
    {"track_wood_fence_grip", "relative grip for chassis material"},
    {"track_chassis_grip", "relative grip for opp wheel material"},
    {"track_opp_wheel_grip", "relative grip for wheel material"},
    {"track_wheel_grip", nullptr},
};
constexpr std::uint32_t grip_scales_006f5570[material_count]{
    0x3f4ccccd, 0x3f4ccccd, 0x3f449ba6, 0x3f449ba6, 0x3f3851eb, 0x3eed9168, 0x3f051eb8,
    0x3f23d70b, 0x3f23d70b, 0x3da3d70b, 0x3f3851eb, 0x3f4ccccd, 0x3eb851eb, 0x3f0f5c29,
    0x3ea3d70b, 0x3ea3d70b, 0x3f23d70b, 0x3f3851eb, 0x3f4ccccd, 0x3f4ccccd,
};
constexpr auto* scales = grip_scales_006f5570;
auto scalar_text(unsigned i) { return scalar_texts[i]; }
auto material_text(unsigned i) { return material_texts[i]; }

void register_profile(PhysicsFloatProfile& target, const char* section, ProfileText text) {
    server_season_initialize_005cf7d6(&target.base, nullptr, profile_file, section, text.key, text.description, 2, 2);
}
void unregister_profile(PhysicsFloatProfile& target) { server_season_uninitialize_005cf7d0(&target.base, nullptr); }
void reload_profile(const char* filename) { ::ProfileManager::Load(profile_file, filename); }
#else
constexpr ScalarBinding scalars[]{
    {track_wear_profile_00ba72b8, track_wear_override_profile_00bb3f60, &track_tire_wear_0074b9d8,
        &track_wear_override_00bad914, track_profile_text_0074b9e8},
    {track_heat_profile_00ba7288, track_heat_override_profile_00ba721c, &track_tire_heat_0074b9dc,
        &track_heat_override_00bad924, track_profile_text_0074b9f0},
    {track_loss_profile_00bcf6fc, track_loss_override_profile_00ba7250, &track_tire_wear_loss,
        &track_loss_override_00ba72e8, track_profile_text_0074b9f8},
    {track_exponent_profile_00bc0bc8, track_exponent_override_profile_00bcf6c0, &track_tire_wear_exp,
        &track_exponent_override_00bad91c, track_profile_text_0074ba00},
};
constexpr auto* section_bytes = track_material_section_00ba71d8;
auto* const replacement_bytes = reinterpret_cast<std::uint8_t*>(track_material_overrides_00ba7170);
constexpr auto* base_profiles = track_material_profiles_00b9cbc0;
constexpr auto* category_profiles = track_material_override_profiles_00bc0bf8;
auto* const base_grips = reinterpret_cast<volatile float*>(track_material_grips_0074fb30);
constexpr auto* material_section = track_profile_text_0074ba10;
constexpr auto* prefix = track_profile_text_0074ba08;
constexpr auto* scales = track_material_scales_006f6570;
constexpr auto category_name = nr2003::core::series_category_name_0056c0f0;

ProfileText scalar_text(unsigned i) {
    static constexpr const char* const volatile* keys[]{
        &track_profile_pointer_0074b89c, &track_profile_pointer_0074b8b0,
        &track_profile_pointer_0074b8cc, &track_profile_pointer_0074b8e4,
    };
    static constexpr const char* const volatile* descriptions[]{
        &track_profile_pointer_0074b910, &track_profile_pointer_0074b940,
        &track_profile_pointer_0074b980, &track_profile_pointer_0074b9d4,
    };
    return {*keys[i], *descriptions[i]};
}

ProfileText material_text(unsigned i) {
    const auto* keys = static_cast<const char* const volatile*>(track_material_keys_0074f7d8);
    const auto* descriptions = static_cast<const char* const volatile*>(track_material_descriptions_0074fae0);
    return {keys[i], descriptions[i]};
}

void register_profile(PhysicsFloatProfile& target, const char* section, ProfileText text) {
    target.base.initialize_005cfcc6(profile_file, section, text.key, text.description, 2, 2);
}
void unregister_profile(PhysicsFloatProfile& target) { target.base.uninitialize_005cfcc0(); }
void reload_profile(const char* filename) { nr2003::core::load_profile_005cfd26(profile_file, filename); }
#endif

constexpr unsigned exponent = 3;
constexpr unsigned profile_stride = sizeof(PhysicsFloatProfile);
NR_ASSERT_LAYOUT_32(profile_stride == 0x2e, "32-bit profile stride");

void bind_scalar(PhysicsFloatProfile& target, volatile float& value) {
    const auto bits = word(&value).value;
    word(&target.default_value).value = bits;
    target.destination = const_cast<float*>(&value);
    word(&target.current_value).value = bits;
}

void bind_grip(PhysicsFloatProfile& target, volatile float& value) {
    const auto sample = binding_load_float(value);
    binding_copy_float(&target.default_value, sample);
    binding_store_float(&target.current_value, sample);
    target.destination = const_cast<float*>(&value);
}

} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
// Server 0056BC00 reads the live selection and checks only its upper bound.
char* __cdecl series_category_name_0056bc00(std::int32_t index) {
    if (index <= -1) index = *reinterpret_cast<const volatile std::int32_t*>(cell<0xc5b350>());
    if (index >= *reinterpret_cast<const volatile std::int32_t*>(cell<0xc5ba90>()))
        return reinterpret_cast<char*>(cell<0xc5bb67>());
    const auto first = reinterpret_cast<std::uintptr_t>(cell<0xc5b414>());
    return reinterpret_cast<char*>(first + static_cast<std::uint32_t>(index) * sizeof(core::SeriesRecord));
}
#define LOAD_MATERIAL_PROFILE load_track_material_profile_0050f6e0
#else
#define LOAD_MATERIAL_PROFILE load_track_material_profile_0050fbd0
#endif

// Main 0050FBD0 and Server 0050F6E0 apply overrides even when the profile load fails.
__declspec(noinline) std::uint32_t __cdecl LOAD_MATERIAL_PROFILE(const char*) {
    for (unsigned i = 0; i <= exponent; ++i) {
        const auto& row = scalars[i];
        auto& base = profile(row.base);
        register_profile(base, row.section, scalar_text(i));
        bind_scalar(base, *row.live);
    }

    auto* const section = reinterpret_cast<char*>(section_bytes);
    auto* end = section;
    for (const char* text = prefix; (*end = *text++) != '\0'; ++end) {}
    for (const char* text = category_name(-1); (*end++ = *text++) != '\0';) {}

    for (const auto& row : scalars) word(row.replacement).value = missing_override;
    for (unsigned i = 0; i < exponent; ++i) {
        const auto& row = scalars[i];
        auto& category = profile(row.category);
        register_profile(category, section, scalar_text(i));
        bind_scalar(category, scalar(row.replacement));
    }

    const auto& last = scalars[exponent];
    auto& last_profile = profile(last.category);
    register_profile(last_profile, section, scalar_text(exponent));
    const auto default_exponent = word(last.replacement).value;
    word(&last_profile.current_value).value = default_exponent;
    for (unsigned i = 0; i != material_count; ++i) word(replacement_bytes + 4 * i).value = missing_override;
    for (unsigned i = 0; i != material_count; ++i) word(base_grips + i).value = unit_grip;
    word(&last_profile.default_value).value = default_exponent;
    last_profile.destination = const_cast<float*>(&scalar(last.replacement));

    for (unsigned i = 0; i != material_count; ++i) {
        auto& base = profile(base_profiles + profile_stride * i);
        auto& category = profile(category_profiles + profile_stride * i);
        register_profile(base, material_section, material_text(i));
        bind_grip(base, base_grips[i]);
        register_profile(category, section, material_text(i));
        bind_grip(category, scalar(replacement_bytes + 4 * i));
    }

    const auto* const home = static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8;
    reload_profile(*reinterpret_cast<const char* const volatile*>(home));
    for (const auto& row : scalars) unregister_profile(profile(row.base));
    for (const auto& row : scalars) unregister_profile(profile(row.category));
    for (unsigned i = 0; i != material_count; ++i) {
        unregister_profile(profile(base_profiles + profile_stride * i));
        unregister_profile(profile(category_profiles + profile_stride * i));
    }

    for (const auto& row : scalars) {
        if (binding_compare_float(binding_load_float(scalar(row.replacement)), missing_float) != X87Order::equal)
            word(row.live).value = word(row.replacement).value;
    }
    for (unsigned i = 0; i != material_count; ++i) {
        const auto bits = word(replacement_bytes + 4 * i).value;
        if (bits != missing_override) word(base_grips + i).value = bits;
    }
    for (unsigned i = 0; i != material_count; ++i) {
        const auto& scale = reinterpret_cast<const volatile float&>(scales[i]);
        binding_store_float(output(base_grips[i]), binding_multiply_float(binding_load_float(scale), base_grips[i]));
    }
    return 1;
}

#undef LOAD_MATERIAL_PROFILE
}
