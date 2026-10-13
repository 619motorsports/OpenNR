#pragma once

#include <cstdint>

namespace nr::physics {

extern std::uint8_t track_refresh_flag_00bcf730;
extern float track_length_value_00bad918;
std::uint8_t __cdecl track_refresh_enabled_0050f7e0();
float __cdecl track_length_00516e1a();
void __cdecl calculate_track_frame_005f5960(void* frame, float distance, float offset, float height);
std::uint32_t __cdecl calculate_track_coordinates_005150fa(
    float*, float*, float*, float*, float*, float*, float*, float*, float*, float*, float*,
    float, float, std::uint32_t);
void check_track_frame_data();

}
