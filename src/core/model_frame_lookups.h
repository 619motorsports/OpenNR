#pragma once
#include <cstdint>

namespace nr2003::core {
float __cdecl model_frame_channel_00579e80(std::uint32_t, std::uint32_t);
float __cdecl model_frame_channel_00579ea0(std::uint32_t, std::uint32_t);
float __cdecl model_frame_channel_00579ec0(std::uint32_t, std::uint32_t);
float __cdecl model_frame_offset_00579ee0(std::uint32_t);
float __cdecl model_frame_scale_00579ef0(std::uint32_t);
float __cdecl model_material_response_00579e50(std::uint32_t);
float __cdecl model_frame_channel_00579e60(std::uint32_t, std::uint32_t);
// The initializer writes 60 floats in each of the first two views.
extern std::uint8_t model_frame_channels_00d35a18[];
extern std::uint8_t model_frame_channels_00d35928[];
// These five native storage extents remain unresolved.
extern std::uint8_t model_material_response_006f6468[];
extern std::uint8_t model_frame_channels_006f61e8[];
extern std::uint8_t model_frame_channels_006f62d8[];
extern std::uint8_t model_frame_offsets_006f63c8[];
extern std::uint8_t model_frame_scales_006f6418[];
}
