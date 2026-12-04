#pragma once
#include <cstdint>

namespace nr::physics {
void __cdecl load_track_graphics_profile_00573af0();
}

namespace nr2003::core {
extern std::uint8_t track_shadow_profile_00c71f58[];
extern std::uint8_t track_light_profile_00c71f98[];
extern std::uint32_t track_shadow_distance_00c71fd8;
extern std::uint32_t track_light_distance_00c71f88;
extern char track_shadow_description_00c721d8;
extern char track_light_description_00c721d9;
extern char track_shadow_key_0074f5cc[];
extern char track_shadow_section_0074f5e0[];
extern char track_light_key_0074f5ec[];
extern char track_light_section_0074f5fc[];
extern char track_graphics_filename_0074f608[];
std::int32_t __cdecl load_profile_005cfd26(std::int32_t, const char*);
std::uint8_t __cdecl renderer_uses_pace_shadow_005d5270();
void __cdecl set_renderer_pace_lights_005d52d0(std::uint32_t);
std::uint32_t __cdecl set_renderer_shadow_distance_005d5300(std::uint32_t);
std::uint32_t __cdecl set_renderer_light_distance_005d5330(std::uint32_t);
}

namespace nr2003::server {
std::uint8_t __cdecl renderer_uses_pace_shadow_005d4d80();
void __cdecl set_renderer_pace_lights_005d4de0(std::uint32_t);
}
