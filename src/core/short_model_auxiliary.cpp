#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#if defined(_WIN32) && (!defined(NR2003_EXTENDED_X87))
#error This unit requires the extended x87 compiler rule.
#endif
#include "short_model_decode.h"
#include "x87_trig.h"
#include <atomic>
#include <cstring>

#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];

namespace {
using Word = std::uint32_t;
using SelectModel = void (__thiscall*)(void*, Word);

constexpr float grouped_pose_height_006f6ea8 = 0x1.d3d136p-2f;

// Main 005A2C50..005A2C73 and 005A2C80..005A2CB3 scale signed packet coordinates.
template<Word Address>
Word unpack_grouped_coordinate(Word code) {
    const auto& scale = track_reset_field<float>(main_zero_state_00761000, Address - 0x00761000u);
    const long double scaled =
        static_cast<long double>(static_cast<std::int32_t>(code)) * static_cast<long double>(scale);
    return __builtin_bit_cast(Word, static_cast<float>(scaled));
}

template<bool Three>
Word accept_grouped_frame(
    ShortModelAuxiliary* receiver, Word index, Word along, Word lateral,
    Word heading, Word tick, Word rate, Word mode) {
    Word frame[38]{};
    Word coordinates[Three ? 3 : 2];
    binding_store_float(&coordinates[0], unpack_track_position_00516e0a(static_cast<std::int32_t>(along)));
    coordinates[1] = unpack_grouped_coordinate<0x00e0b63c>(lateral);
    if constexpr (Three) {
        coordinates[2] = unpack_grouped_coordinate<0x00e0b684>(heading);
    }

    const auto background = in_background_005f8870();
    auto* record = background ? server_model_interface_00562f70(index)
                              : nr::physics::get_model_record_004f5970(index);
    const auto state = track_reset_field<void*>(record, 0x5ae);
    const volatile float* elevation;
    if (state) {
        frame[21] = track_reset_field<Word>(state, 0x54);
        elevation = &track_reset_field<float>(track_reset_field<void*>(record, 0x5ae), 0x2c);
    } else {
        frame[21] = 0;
        elevation = &nr::physics::track_one_006e97d8;
    }
    const Word height = __builtin_bit_cast(
        Word, static_cast<float>(static_cast<long double>(grouped_pose_height_006f6ea8) /
                                 static_cast<long double>(*elevation)));
    set_track_pose_005f5a40(nr::platform::ptr_to_u32(frame), coordinates[0], coordinates[1], height);

    if constexpr (Three) {
        float direction[3]{};
        binding_sincos(__builtin_bit_cast(float, coordinates[2]), direction[0], direction[1]);
        Word angles[3];
        track_direction_angles_005f5d60(&angles[0], &angles[1], &angles[2], direction, frame + 9);
        write_track_angles_005f5a90(frame, angles[0], angles[1], angles[2]);
    }

    if (track_reset_field<Word>(receiver, 0x328) != mode) {
        const auto table = track_reset_field<void*>(receiver, 0);
        const auto select = track_reset_field<SelectModel>(table, 4);
        select(receiver, index);
        nr::physics::initialize_model_aux_0059fa90(receiver);
    }
    const auto flags = track_reset_field<std::uint8_t>(receiver, 0x324);
    if (flags & 1u) {
        const Word previous = track_reset_field<Word>(receiver, 0x314);
        const auto difference = network::difference10_005ceb90(tick, previous);
        track_reset_field<Word>(receiver, 0x320) = static_cast<Word>(difference);
        if (difference > 0 && difference <= 36) {
            reinterpret_cast<ShortModelPrediction*>(receiver)->predict_0059fad0(
                difference, frame, rate, Three ? 0u : 1u);
        } else if (difference < -36) {
            nr::physics::initialize_model_aux_0059fa90(receiver);
        } else if (difference <= 0) {
            return static_cast<Word>(difference);
        }
    }

    std::memcpy(reinterpret_cast<std::uint8_t*>(receiver) + 4, frame, sizeof(frame));
    const Word previous_flags = track_reset_field<std::uint8_t>(receiver, 0x324);
    track_reset_field<Word>(receiver, 0x314) = tick;
    long double offset = track_reset_field<float>(receiver, 0x0c);
    offset = offset - track_reset_field<float>(receiver, 0x24);
    offset = offset * track_reset_field<float>(receiver, 0x30);
    track_reset_field<Word>(receiver, 0xc0) = __builtin_bit_cast(Word, static_cast<float>(offset));

    bool update_oldest = (previous_flags & 0x10u) == 0;
    if (!update_oldest) {
        const Word oldest = track_reset_field<Word>(receiver, 0x318);
        update_oldest = network::difference10_005ceb90(tick, oldest) > 36;
    }
    if (update_oldest) {
        const Word current = track_reset_field<Word>(receiver, 0x314);
        track_reset_field<Word>(receiver, 0x318) = network::count10_005cebb0(current - 36u);
    }
    const Word final_flags = track_reset_field<Word>(receiver, 0x324) | 1u;
    track_reset_field<Word>(receiver, 0x328) = mode;
    track_reset_field<Word>(receiver, 0x324) = final_flags;
    return final_flags;
}
}

// Main 005A0760..005A0967 and 005A0970..005A0B07, thiscall with seven and six stack words.
Word __thiscall ShortModelAuxiliary::accept_grouped_three_005a0760(
    Word index, Word along, Word lateral, Word heading, Word tick, Word rate, Word mode) {
    return accept_grouped_frame<true>(this, index, along, lateral, heading, tick, rate, mode);
}

Word __thiscall ShortModelAuxiliary::accept_grouped_two_005a0970(
    Word index, Word along, Word lateral, Word tick, Word rate, Word mode) {
    return accept_grouped_frame<false>(this, index, along, lateral, 0u, tick, rate, mode);
}

// Main 005A0030..005A01D1.
Word __thiscall ShortModelAuxiliary::decode_packet_005a0030(const void* packet, Word rate) {
    Word channels[6];
    Word frame[38]{};
    unpack_short_frame_005a2cc0(
        &channels[3], &channels[5], &channels[1], &channels[4], &channels[2], &channels[0], packet);

    const auto index = track_reset_field<std::uint8_t>(packet, 7) & 0x7fu;
    void* record = in_background_005f8870()
        ? server_model_interface_00562f70(index)
        : nr::physics::get_model_record_004f5970(index);
    const auto state = track_reset_field<void*>(record, 0x5ae);
    frame[21] = state ? track_reset_field<Word>(state, 0x54) : 0u;

    set_track_pose_005f5a40(nr::platform::ptr_to_u32(frame), channels[3], channels[5], channels[1]);
    write_track_angles_005f5a90(frame, channels[4], channels[2], channels[0]);

    const Word encoded = track_reset_field<Word>(packet, 8);
    const Word old_mode = track_reset_field<Word>(this, 0x328);
    const Word mode = 0u - ((encoded >> 20u) & 1u);
    if (old_mode != mode) {
        const Word slot = track_reset_field<std::uint8_t>(packet, 7) & 0x7fu;
        const Word table = track_reset_field<Word>(this, 0);
        const Word callback = track_reset_field<Word>(reinterpret_cast<void*>(table), 4);
        reinterpret_cast<SelectModel>(callback)(this, slot);
        nr::physics::initialize_model_aux_0059fa90(this);
    }
    if (track_reset_field<std::uint8_t>(this, 0x324) & 1u) {
        const Word tick = (track_reset_field<std::uint16_t>(packet, 0) >> 1u) & 0x3ffu;
        const Word previous = track_reset_field<Word>(this, 0x314);
        const auto difference = network::difference10_005ceb90(tick, previous);
        track_reset_field<Word>(this, 0x320) = static_cast<Word>(difference);
        if ((difference > 0 && difference <= 36) || (difference >= -36 && difference < 0)) {
            reinterpret_cast<ShortModelPrediction*>(this)->predict_0059fad0(difference, frame, rate, 0);
        } else if (difference != 0) {
            nr::physics::initialize_model_aux_0059fa90(this);
        }
    }
    for (Word i = 0; i != 38; ++i) {
        track_reset_field<Word>(this, 4u + i * 4u) = frame[i];
    }
    long double offset = track_reset_field<float>(this, 0x0c);
    offset = offset - track_reset_field<float>(this, 0x24);
    offset = offset * track_reset_field<float>(this, 0x30);
    track_reset_field<Word>(this, 0xc0) = __builtin_bit_cast(Word, static_cast<float>(offset));
    const Word tick = (track_reset_field<std::uint16_t>(packet, 0) >> 1u) & 0x3ffu;
    track_reset_field<Word>(this, 0x314) = tick;
    const Word oldest = network::count10_005cebb0(tick - 36u);
    const Word flags = track_reset_field<Word>(this, 0x324);
    track_reset_field<Word>(this, 0x318) = oldest;
    track_reset_field<Word>(this, 0x324) = flags | 1u;
    const Word final_encoded = track_reset_field<Word>(packet, 8);
    const Word final_mode = 0u - ((final_encoded >> 20u) & 1u);
    track_reset_field<Word>(this, 0x328) = final_mode;
    return final_mode;
}

// Main 005A01E0..005A02AC.
Word __thiscall ShortModelAuxiliary::accept_frame_005a01e0(
    Word index, const void* frame_in, Word tick, Word rate, Word mode) {
    if (track_reset_field<Word>(this, 0x328) != mode) {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        const Word table = track_reset_field<Word>(this, 0);
        const Word callback = track_reset_field<Word>(reinterpret_cast<void*>(table), 4);
        reinterpret_cast<SelectModel>(callback)(this, index);
        nr::physics::initialize_model_aux_0059fa90(this);
    }
    const auto flags = track_reset_field<std::uint8_t>(this, 0x324);
    auto* frame = const_cast<void*>(frame_in);
    if (flags & 1u) {
        const Word previous = track_reset_field<Word>(this, 0x314);
        const auto difference = network::difference10_005ceb90(tick, previous);
        track_reset_field<Word>(this, 0x320) = static_cast<Word>(difference);
        if ((difference > 0 && difference <= 36) || (difference >= -36 && difference < 0)) {
            reinterpret_cast<ShortModelPrediction*>(this)->predict_0059fad0(difference, frame, rate, 0);
        } else if (difference != 0) {
            nr::physics::initialize_model_aux_0059fa90(this);
        }
    }
    for (Word i = 0; i != 38; ++i) {
        const Word value = track_reset_field<Word>(frame, i * 4u);
        track_reset_field<Word>(this, 4u + i * 4u) = value;
    }
    long double offset = track_reset_field<float>(this, 0x0c);
    offset = offset - track_reset_field<float>(this, 0x24);
    offset = offset * track_reset_field<float>(this, 0x30);
    track_reset_field<Word>(this, 0x314) = tick;
    track_reset_field<Word>(this, 0xc0) = __builtin_bit_cast(Word, static_cast<float>(offset));
    const Word oldest = network::count10_005cebb0(tick - 36u);
    track_reset_field<Word>(this, 0x318) = oldest;
    const Word final_flags = track_reset_field<Word>(this, 0x324);
    track_reset_field<Word>(this, 0x324) = final_flags | 1u;
    track_reset_field<Word>(this, 0x328) = mode;
    return mode;
}
}
