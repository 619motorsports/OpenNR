#include "../platform/ptr32.h"
#include "short_model_reset.h"
#include "short_model_decode.h"

namespace nr2003::core {
// NR2003.exe 005A0590, 458 bytes. Only the two audited callers discard EAX.
void __thiscall ServerModelDecoder::decode_short_005a0590(std::uint8_t* packet, std::uint32_t step) {
    std::uint32_t angles[6];
    std::uint32_t frame[38];
    auto* model = reinterpret_cast<void*>(this);

    unpack_short_frame_005a2cc0(
        &angles[3], &angles[5], &angles[1], &angles[4], &angles[2], &angles[0], packet);

    const auto slot = track_reset_field<std::uint8_t>(packet, 7) & 0x7Fu;
    void* record = in_background_005f8870()
        ? server_model_interface_00562f70(slot)
        : nr::physics::get_model_record_004f5970(slot);

    const auto state = track_reset_field<void*>(record, 0x5AE);
    frame[21] = state ? track_reset_field<std::uint32_t>(state, 0x54) : 0u;

    set_track_pose_005f5a40(nr::platform::ptr_to_u32(frame), angles[3], angles[5], angles[1]);
    write_track_angles_005f5a90(frame, angles[4], angles[2], angles[0]);

    const auto encoded = track_reset_field<std::uint32_t>(packet, 8);
    const auto old_sign = track_reset_field<std::uint32_t>(model, 0x328);
    if (old_sign != static_cast<std::uint32_t>(static_cast<std::int32_t>(encoded << 11) >> 31)) {
        const auto index = track_reset_field<std::uint8_t>(packet, 7) & 0x7Fu;
        const auto* vtable = *reinterpret_cast<void* const* const volatile*>(model);
        using OnSignChange = void (__thiscall*)(void*, std::uint32_t);
        reinterpret_cast<OnSignChange>(vtable[1])(model, index);
        nr::physics::initialize_model_aux_0059fa90(model);
    }

    if (track_reset_field<std::uint8_t>(model, 0x324) & 1u) {
        const auto tick = (track_reset_field<std::uint16_t>(packet, 0) >> 1) & 0x3FFu;
        const auto previous = track_reset_field<std::uint32_t>(model, 0x314);
        const auto difference = network::difference10_005ceb90(tick, previous);
        track_reset_field<std::uint32_t>(model, 0x320) = static_cast<std::uint32_t>(difference);
        if (difference > 0 && difference <= 36) {
            reinterpret_cast<ShortModelPrediction*>(model)->predict_0059fad0(difference, frame, step, 0);
        } else if (difference < -36) {
            nr::physics::initialize_model_aux_0059fa90(model);
        } else if (difference <= 0) {
            return;
        }
    }

    for (std::uint32_t index = 0; index != 38; ++index)
        track_reset_field<std::uint32_t>(model, 4 + index * 4) = frame[index];

    const float delta =
        (track_reset_field<float>(model, 0x0c) - track_reset_field<float>(model, 0x24)) *
        track_reset_field<float>(model, 0x30);
    track_reset_field<float>(model, 0xc0) = delta;
    const auto flags = track_reset_field<std::uint8_t>(model, 0x324);

    const auto current_tick = (track_reset_field<std::uint16_t>(packet, 0) >> 1) & 0x3FFu;
    track_reset_field<std::uint32_t>(model, 0x314) = current_tick;
    bool retain = false;
    if (flags & 0x10u) {
        const auto previous = track_reset_field<std::uint32_t>(model, 0x318);
        const auto difference = network::difference10_005ceb90(current_tick, previous);
        retain = difference <= 36;
    }
    if (!retain) {
        const auto base_tick = network::count10_005cebb0(track_reset_field<std::uint32_t>(model, 0x314) - 36u);
        track_reset_field<std::uint32_t>(model, 0x318) = base_tick;
    }
    track_reset_field<std::uint32_t>(model, 0x324) |= 1u;
    track_reset_field<std::uint32_t>(model, 0x328) =
        static_cast<std::uint32_t>(static_cast<std::int32_t>(track_reset_field<std::uint32_t>(packet, 8) << 11) >> 31);
}
}
