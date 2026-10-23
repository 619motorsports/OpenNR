#include "model_frame_lookups.h"

namespace nr2003::core {
// Main 00579E80, 23 bytes. Address arithmetic wraps at 32 bits.
float __cdecl model_frame_channel_00579e80(std::uint32_t channel, std::uint32_t kind) {
    const auto index = kind + (channel * 5u - 0x55u) * 4u;
    return *reinterpret_cast<volatile float*>(
        reinterpret_cast<std::uintptr_t>(model_frame_channels_00d35a18) + index * 4u);
}

// Main 00579EA0, 23 bytes.
float __cdecl model_frame_channel_00579ea0(std::uint32_t channel, std::uint32_t kind) {
    const auto index = kind + (channel * 5u - 0x55u) * 4u;
    return *reinterpret_cast<volatile float*>(
        reinterpret_cast<std::uintptr_t>(model_frame_channels_00d35928) + index * 4u);
}

// Main 00579EC0, 23 bytes.
float __cdecl model_frame_channel_00579ec0(std::uint32_t channel, std::uint32_t kind) {
    const auto index = kind + (channel * 5u - 0x55u) * 4u;
    return *reinterpret_cast<volatile float*>(
        reinterpret_cast<std::uintptr_t>(model_frame_channels_006f62d8) + index * 4u);
}

// Main 00579EE0, 12 bytes.
float __cdecl model_frame_offset_00579ee0(std::uint32_t kind) {
    return *reinterpret_cast<volatile float*>(
        reinterpret_cast<std::uintptr_t>(model_frame_offsets_006f63c8) + kind * 4u);
}

// Main 00579EF0, 12 bytes.
float __cdecl model_frame_scale_00579ef0(std::uint32_t kind) {
    return *reinterpret_cast<volatile float*>(
        reinterpret_cast<std::uintptr_t>(model_frame_scales_006f6418) + kind * 4u);
}

// Main 00579E50, 12 bytes.
float __cdecl model_material_response_00579e50(std::uint32_t kind) {
    return *reinterpret_cast<volatile float*>(
        reinterpret_cast<std::uintptr_t>(model_material_response_006f6468) + kind * 4u);
}

// Main 00579E60, 23 bytes.
float __cdecl model_frame_channel_00579e60(std::uint32_t channel, std::uint32_t kind) {
    const auto index = kind + (channel * 5u - 0x55u) * 4u;
    return *reinterpret_cast<volatile float*>(
        reinterpret_cast<std::uintptr_t>(model_frame_channels_006f61e8) + index * 4u);
}
}
