#include "game_server_track_reactions.h"
#include "game_server_model_prepare.h"
#include "../physics/track_links.h"
#include <cstring>

namespace nr2003::core {
using nr::physics::surface_eighth_006f4614;
using nr::physics::track_link_constant_006efad8;
using menus::audio_direction_power_006f1624;

namespace {
inline float read_f32(const void* ptr) {
    float value;
    std::memcpy(&value, ptr, sizeof(value));
    return value;
}

inline float read_f32(float value) { return value; }

inline float read_f32(std::uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

inline std::uint32_t f32_to_u32(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}
}

// NR2003.exe 0052AC80, 68 bytes. Arguments are the native raw DWORD values.
void __cdecl track_pair_response_0052ac80(void* model, void* other, std::uint32_t value) {
    const auto grip = server_packet_field<std::uint32_t>(static_cast<std::uint8_t*>(other), 0x1876);
    track_pair_curve_0052acd0(model, other, value, grip, 0xBB77CAA7u, 0x42480000u,
        0x3DCCCCCDu, 0x3E800000u, 0x3F800000u, 0x3E924925u, 0x3F800000u, 0);
}

// NR2003.exe 0052B3D0, 77 bytes. The FLOAT store precedes the extended result from the real curve.
void __cdecl track_pair_scaled_response_0052b3d0(void* model, void* other, std::uint32_t value) {
    const float grip = static_cast<float>(
        static_cast<double>(server_packet_field<float>(static_cast<std::uint8_t*>(other), 0x19CE)) *
        read_f32(track_pair_grip_006f4164));
    track_pair_curve_0052acd0(model, other, value, f32_to_u32(grip), 0xBB77CAA7u, 0x42C80000u,
        0x3E4CCCCDu, 0x3F000000u, 0x3E4CCCCDu, 0x3ECCCCCDu, 0x3F800000u, 0);
}

// NR2003.exe 0052B290, 309 bytes. Keep the live mode-five values across the original comparisons.
void __cdecl track_pair_mode_limit_0052b290(void* model, void* other, std::uint32_t value) {
    auto* model_bytes = static_cast<std::uint8_t*>(model);
    auto* other_bytes = static_cast<std::uint8_t*>(other);

    if (*reinterpret_cast<volatile std::uint32_t*>(model_weight_selection_00bdbd00) == 5) {
        const double weight = static_cast<double>(server_packet_field<std::int32_t>(model_bytes, 0x16B3)) *
            read_f32(surface_eighth_006f4614);
        const float ceiling = static_cast<float>(
            static_cast<double>(read_f32(audio_direction_power_006f1624)) * weight +
            read_f32(track_pair_mode_base_006ee370));
        const double base_grip = static_cast<double>(server_packet_field<float>(other_bytes, 0x19CE)) *
            read_f32(track_link_constant_006efad8);
        const double grip_diff = static_cast<double>(server_packet_field<float>(other_bytes, 0x1876)) - base_grip;
        double adj = weight * read_f32(track_pair_cap_006ea49c) - read_f32(track_pair_mode_offset_006f51c4);
        std::uint32_t adjustment = f32_to_u32(static_cast<float>(adj));

        const float mode_cap = read_f32(track_pair_mode_cap_006f51c0);
        if (base_grip < mode_cap) {
            if (base_grip < read_f32(track_pair_small_006e9814)) {
                adj += read_f32(track_pair_mode_bias_006f51bc);
            } else {
                adj += (static_cast<double>(mode_cap) - base_grip) * read_f32(track_pair_mode_scale_006f51b8);
            }
            adjustment = f32_to_u32(static_cast<float>(adj));
        }
        if (adj > mode_cap) {
            adjustment = 0xBAF7CAA7u;
        }

        const float grip = static_cast<float>(grip_diff * weight + base_grip);
        track_pair_curve_0052acd0(model, other, value, f32_to_u32(grip), adjustment, f32_to_u32(ceiling),
            0x3DCCCCCDu, 0x3E800000u, 0x3E124925u, 0x3EAAAAABu, 0x3F800000u, 0);
        return;
    }

    const float grip = static_cast<float>(
        static_cast<double>(server_packet_field<float>(other_bytes, 0x19CE)) *
        read_f32(track_pair_grip_006f4164));
    track_pair_curve_0052acd0(model, other, value, f32_to_u32(grip), 0xBBAD7442u, 0x41F00000u,
        0x3E124925u, 0x3EAAAAABu, 0x3DCCCCCDu, 0x3E800000u, 0x3F800000u, 0);
}
}
