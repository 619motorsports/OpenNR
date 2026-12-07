#include "../platform/msvc_alias.h"
#include "game_server_frame_decode.h"
#include <cstring>

namespace nr2003::core {
// NR2003.exe 005A0390, 498 bytes. The frame has no synthetic initial state.
__declspec(noinline) std::uint32_t __thiscall ServerModelDecoder::decode_extended_005a0390(std::uint8_t* packet, std::uint32_t scale_bits) {
    volatile std::uint32_t frame[38];
    NR_ASSERT_LAYOUT_32((sizeof(frame) == 0x98), "");
    auto* const model = static_cast<void*>(this);
    decode_extended_frame_005a2d70(const_cast<std::uint32_t*>(frame), packet);
    track_reset_field<std::uint32_t>(model, 0xC4) = 0;
    track_reset_field<std::uint32_t>(model, 0xC8) = 0;
    track_reset_field<std::uint32_t>(model, 0xB4) = 0;
    track_reset_field<std::uint32_t>(model, 0xB8) = 0;
    track_reset_field<std::uint32_t>(model, 0xBC) = 0;
    const auto encoded = track_reset_field<std::uint32_t>(packet, 0x3C);
    const auto previous_sign = track_reset_field<std::uint32_t>(model, 0x328);
    if (previous_sign != static_cast<std::uint32_t>(static_cast<std::int32_t>(encoded) >> 31)) {
        const auto index = encoded & 0x7Fu;
        auto* const vtable = *reinterpret_cast<void* const* const*>(model);
        using OnSignChange = void (__thiscall*)(void*, std::uint32_t);
        reinterpret_cast<OnSignChange>(vtable[1])(model, index);
        nr::physics::initialize_model_aux_0059fa90(model);
    }
    std::uint32_t result = 0;
    if (track_reset_field<std::uint8_t>(model, 0x324) & 1u) {
        const auto tick = track_reset_field<std::uint16_t>(packet, 2) & 0x3FFu;
        const auto previous = track_reset_field<std::uint32_t>(model, 0x314);
        const auto difference = network::difference10_005ceb90(tick, previous);
        result = static_cast<std::uint32_t>(difference);
        track_reset_field<std::uint32_t>(model, 0x320) = result;
        if (difference > 0 && difference <= 36) {
            if (track_reset_field<std::uint8_t>(model, 0x324) & 2u) {
                float fx = 0.0f, fy = 0.0f, fz = 0.0f, scale = 0.0f;
                const auto f3 = frame[3], f4 = frame[4], f5 = frame[5];
                std::memcpy(&fx, &f3, sizeof(fx));
                std::memcpy(&fy, &f4, sizeof(fy));
                std::memcpy(&fz, &f5, sizeof(fz));
                std::memcpy(&scale, &scale_bits, sizeof(scale));
                const float dx = fx - track_reset_field<float>(model, 0x9C);
                const float dy = fy - track_reset_field<float>(model, 0xA0);
                const float dz = fz - track_reset_field<float>(model, 0xA4);
                const double inv = static_cast<double>(scale) / static_cast<double>(track_reset_field<std::int32_t>(model, 0x320));
                track_reset_field<float>(model, 0xB4) = static_cast<float>(inv * dx);
                track_reset_field<float>(model, 0xB8) = static_cast<float>(inv * dy);
                track_reset_field<float>(model, 0xBC) = static_cast<float>(inv * dz);
            }
        } else if (difference < -36) {
            nr::physics::initialize_model_aux_0059fa90(model);
        } else if (difference <= 0) {
            return result;
        }
    }
    const auto z = frame[5];
    const auto x = frame[3];
    const auto y = frame[4];
    track_reset_field<std::uint32_t>(model, 0xA4) = z;
    const auto angular_z = frame[37];
    track_reset_field<std::uint32_t>(model, 0x9C) = x;
    const auto angular_x = frame[35];
    track_reset_field<std::uint32_t>(model, 0xA0) = y;
    const auto angular_y = frame[36];
    track_reset_field<std::uint32_t>(model, 0xB0) = angular_z;
    track_reset_field<std::uint32_t>(model, 0xA8) = angular_x;
    track_reset_field<std::uint32_t>(model, 0xAC) = angular_y;
    for (std::uint32_t index = 0; index != 38; ++index)
        track_reset_field<std::uint32_t>(model, 4 + index * 4) = frame[index];
    const std::uint8_t flags = track_reset_field<std::uint8_t>(model, 0x324);
    track_reset_field<float>(model, 0xC0) =
        (track_reset_field<float>(model, 0x0C) - track_reset_field<float>(model, 0x24))
        * track_reset_field<float>(model, 0x30);
    result = track_reset_field<std::uint16_t>(packet, 2) & 0x3FFu;
    track_reset_field<std::uint32_t>(model, 0x314) = result;
    bool retain = false;
    if (flags & 0x10u) {
        const auto previous = track_reset_field<std::uint32_t>(model, 0x318);
        const auto difference = network::difference10_005ceb90(result, previous);
        result = static_cast<std::uint32_t>(difference);
        retain = difference <= 36;
    }
    if (!retain) {
        result = network::count10_005cebb0(track_reset_field<std::uint32_t>(model, 0x314) - 36u);
        track_reset_field<std::uint32_t>(model, 0x318) = result;
    }
    const auto state = track_reset_field<std::uint32_t>(model, 0x324);
    track_reset_field<std::uint32_t>(model, 0x324) = state | 7u;
    const auto sign = track_reset_field<std::int32_t>(packet, 0x3C) >> 31;
    track_reset_field<std::uint32_t>(model, 0x328) = static_cast<std::uint32_t>(sign);
    return result;
}
}
