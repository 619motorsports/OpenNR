#include "../platform/msvc_alias.h"
#include "track_graphics_profile.h"
#include "series_profiles.h"
#include "runtime/rts.h"

namespace {
using Base = nr2003::core::SeriesProfileValue;
using Word = std::uint32_t;

#pragma pack(push, 1)
struct FloatProfileBits {
    Base base;
    Word* destination;
    Word default_value;
    Word current_value;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(FloatProfileBits) == 0x2e), "");
}

#if defined(NR2003_SERVER_FOREGROUND)
extern "C" void __fastcall server_season_initialize_005cf7d6(Base*, void*, std::int32_t,
    const char*, const char*, const char*, std::int32_t, std::int32_t);
extern "C" void __fastcall server_season_uninitialize_005cf7d0(Base*, void*);

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
Word __cdecl set_renderer_shadow_distance_005d4e10(Word);
Word __cdecl set_renderer_light_distance_005d4e40(Word);

namespace {
template<class T> T& at(unsigned address) {
    return *reinterpret_cast<T*>(server_zero_state_00760000 + (address - 0x760000));
}
char shadow_key[] = "shadow_volume_dist";
char shadow_section[] = "Graphics";
char light_key[] = "dynlight_dist";
char light_section[] = "Graphics";
char filename[] = "track.ini";

void register_value(Base& profile, const char* section, const char* key, const char* description) {
    server_season_initialize_005cf7d6(&profile, nullptr, 0x28, section, key, description, 2, 2);
}
void unregister_value(Base& profile) { server_season_uninitialize_005cf7d0(&profile, nullptr); }
void load_values() { ::ProfileManager::Load(0x28, filename); } // Server 005CF836
constexpr auto apply_shadow = set_renderer_shadow_distance_005d4e10;
constexpr auto apply_light = set_renderer_light_distance_005d4e40;
}

// Server 00573600.
void __cdecl load_track_graphics_profile_00573600() {
    auto& shadow = at<FloatProfileBits>(0xc70fc8);
    auto& light = at<FloatProfileBits>(0xc71008);
    auto& shadow_distance = at<volatile Word>(0xc71048);
    auto& light_distance = at<volatile Word>(0xc70ff8);
    auto& shadow_description = at<char>(0xc71248);
    auto& light_description = at<char>(0xc71249);
#else
namespace nr::physics {
namespace {
using namespace nr2003::core;
auto& shadow_key = track_shadow_key_0074f5cc;
auto& shadow_section = track_shadow_section_0074f5e0;
auto& light_key = track_light_key_0074f5ec;
auto& light_section = track_light_section_0074f5fc;

void register_value(Base& profile, const char* section, const char* key, const char* description) {
    profile.initialize_005cfcc6(0x28, section, key, description, 2, 2);
}
void unregister_value(Base& profile) { profile.uninitialize_005cfcc0(); }
void load_values() { load_profile_005cfd26(0x28, track_graphics_filename_0074f608); }
constexpr auto apply_shadow = set_renderer_shadow_distance_005d5300;
constexpr auto apply_light = set_renderer_light_distance_005d5330;
}

// Main 00573AF0.
void __cdecl load_track_graphics_profile_00573af0() {
    using namespace nr2003::core;
    auto& shadow = *reinterpret_cast<FloatProfileBits*>(track_shadow_profile_00c71f58);
    auto& light = *reinterpret_cast<FloatProfileBits*>(track_light_profile_00c71f98);
    volatile Word& shadow_distance = track_shadow_distance_00c71fd8;
    volatile Word& light_distance = track_light_distance_00c71f88;
    auto& shadow_description = track_shadow_description_00c721d8;
    auto& light_description = track_light_description_00c721d9;
#endif
    shadow_distance = 0x41f00000u;
    light_distance = 0x447a0000u;
    register_value(shadow.base, shadow_section, shadow_key, &shadow_description);
    const auto shadow_default = shadow_distance;
    auto& published_shadow = static_cast<volatile FloatProfileBits&>(shadow);
    published_shadow.current_value = shadow_default;
    published_shadow.default_value = shadow_default;
    published_shadow.destination = const_cast<Word*>(&shadow_distance);
    register_value(light.base, light_section, light_key, &light_description);
    const auto light_default = light_distance;
    auto& published_light = static_cast<volatile FloatProfileBits&>(light);
    published_light.default_value = light_default;
    published_light.destination = const_cast<Word*>(&light_distance);
    published_light.current_value = light_default;

    load_values();
    unregister_value(shadow.base);
    unregister_value(light.base);
    apply_shadow(shadow_distance);
    apply_light(light_distance);
}
}
