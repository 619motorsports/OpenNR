#if !defined(NR2003_EXTENDED_X87)
#error This unit requires the extended x87 compiler rule.
#endif
#include "short_model_decode.h"
#include "x87_trig.h"
#include <atomic>

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);
static_assert(sizeof(void*) == 4);

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];

namespace {
using Word = std::uint32_t;
using SelectModel = void (__thiscall*)(void*, Word);

constexpr float grouped_pose_height_006f6ea8 = 0x1.d3d136p-2f;

// Main 005A2C50..005A2C73 and 005A2C80..005A2CB3 scale signed packet coordinates.
template<Word Address>
void unpack_grouped_coordinate(Word& output, Word code) {
    const auto& scale = track_reset_field<float>(main_zero_state_00761000, Address - 0x00761000u);
    __asm__ volatile("fildl %1; fmuls %2; fstps %0"
                     : "=m"(output) : "m"(code), "m"(scale) : "st", "memory");
}

template<bool Three>
Word accept_grouped_frame(ShortModelAuxiliary* receiver, const volatile Word* homes) {
    constexpr unsigned tick_home = Three ? 4 : 3;
    constexpr unsigned mode_home = tick_home + 2;
    Word frame[38];
    Word coordinates[Three ? 3 : 2];
    Word heading;
    Word lateral;
    Word along;
    if constexpr (Three) {
        heading = homes[3];
        along = homes[1];
        lateral = homes[2];
    } else {
        lateral = homes[2];
        along = homes[1];
    }
    binding_store_float(&coordinates[0], unpack_track_position_00516e0a(static_cast<std::int32_t>(along)));
    unpack_grouped_coordinate<0x00e0b63c>(coordinates[1], lateral);
    if constexpr (Three) unpack_grouped_coordinate<0x00e0b684>(coordinates[2], heading);

    const auto background = in_background_005f8870();
    const Word index = homes[0];
    auto* record = background ? server_model_interface_00562f70(index)
                              : nr::physics::get_model_record_004f5970(index);
    const auto state = track_reset_field<void*>(record, 0x5ae);
    const volatile float* elevation;
    if (state) {
        static_cast<volatile Word&>(frame[21]) = track_reset_field<Word>(state, 0x54);
        elevation = &track_reset_field<float>(track_reset_field<void*>(record, 0x5ae), 0x2c);
    } else {
        static_cast<volatile Word&>(frame[21]) = 0;
        elevation = &nr::physics::track_one_006e97d8;
    }
    Word height;
    __asm__ volatile("flds %1; flds %2; fdiv %%st(1), %%st; fstps %0; fstp %%st(0)"
                     : "=m"(height) : "m"(*elevation), "m"(grouped_pose_height_006f6ea8)
                     : "st", "st(1)", "memory");
    set_track_pose_005f5a40(reinterpret_cast<Word>(frame), coordinates[0], coordinates[1], height);

    if constexpr (Three) {
        Word direction[3];
        __asm__ volatile("flds %2; fsincos; fstps %0; fstps %1"
                         : "=m"(direction[0]), "=m"(direction[1]) : "m"(coordinates[2])
                         : "st", "st(1)", "memory");
        Word angles[3];
        track_direction_angles_005f5d60(&angles[0], &angles[1], &angles[2], direction, frame + 9);
        write_track_angles_005f5a90(frame, angles[0], angles[1], angles[2]);
    }

    const Word mode = homes[mode_home];
    if (track_reset_field<Word>(receiver, 0x328) != mode) {
        const auto table = track_reset_field<void*>(receiver, 0);
        const auto select = track_reset_field<SelectModel>(table, 4);
        select(receiver, index);
        nr::physics::initialize_model_aux_0059fa90(receiver);
    }
    const auto flags = track_reset_field<std::uint8_t>(receiver, 0x324);
    const Word tick = homes[tick_home];
    if (flags & 1u) {
        const Word previous = track_reset_field<Word>(receiver, 0x314);
        const auto difference = network::difference10_005ceb90(tick, previous);
        track_reset_field<Word>(receiver, 0x320) = static_cast<Word>(difference);
        if (difference > 0 && difference <= 36) {
            const Word rate = homes[tick_home + 1];
            reinterpret_cast<ShortModelPrediction*>(receiver)->predict_0059fad0(difference, frame, rate, Three ? 0u : 1u);
        } else if (difference < -36) {
            nr::physics::initialize_model_aux_0059fa90(receiver);
        } else if (difference <= 0) {
            return static_cast<Word>(difference);
        }
    }

    // Copy the whole native scratch frame without reading indeterminate words in C++.
    auto* target = reinterpret_cast<std::uint8_t*>(receiver) + 4;
    auto* input = frame;
    Word count = sizeof(frame) / sizeof(frame[0]);
    __asm__ volatile("rep movsl" : "+D"(target), "+S"(input), "+c"(count) : : "memory");
    Word previous_flags;
    __asm__ volatile("flds 0xc(%1); fsubs 0x24(%1); movzbl 0x324(%1), %0; "
                     "movl %2, 0x314(%1); fmuls 0x30(%1); fstps 0xc0(%1)"
                     : "=&r"(previous_flags) : "r"(receiver), "r"(tick) : "st", "memory");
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
    track_reset_field<Word>(receiver, 0x328) = homes[mode_home];
    track_reset_field<Word>(receiver, 0x324) = final_flags;
    return final_flags;
}
}

// Main 005A0760..005A0967 and 005A0970..005A0B07, thiscall with seven and six stack words.
__declspec(noinline) Word __thiscall ShortModelAuxiliary::accept_grouped_three_005a0760(
    Word, Word, Word, Word, Word, Word, Word) {
    const auto* homes = reinterpret_cast<const volatile Word*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    return accept_grouped_frame<true>(this, homes);
}

__declspec(noinline) Word __thiscall ShortModelAuxiliary::accept_grouped_two_005a0970(
    Word, Word, Word, Word, Word, Word) {
    const auto* homes = reinterpret_cast<const volatile Word*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    return accept_grouped_frame<false>(this, homes);
}

// Main 005A0030..005A01D1. Packet reads remain live across the native calls.
__declspec(noinline) Word __thiscall ShortModelAuxiliary::decode_packet_005a0030(
    const void*, Word) {
    auto* homes = reinterpret_cast<volatile Word*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto* packet = reinterpret_cast<const void*>(homes[0]);
    struct Scratch { Word channels[6]; Word frame[38]; };
    volatile Scratch scratch;
    static_assert(sizeof(Scratch) == 0xb0);
    unpack_short_frame_005a2cc0(
        const_cast<Word*>(&scratch.channels[3]), const_cast<Word*>(&scratch.channels[5]),
        const_cast<Word*>(&scratch.channels[1]), const_cast<Word*>(&scratch.channels[4]),
        const_cast<Word*>(&scratch.channels[2]), const_cast<Word*>(&scratch.channels[0]), packet);

    void* record;
    if (in_background_005f8870()) {
        const auto index = track_reset_field<std::uint8_t>(packet, 7) & 0x7fu;
        record = server_model_interface_00562f70(index);
    } else {
        const auto index = track_reset_field<std::uint8_t>(packet, 7) & 0x7fu;
        record = nr::physics::get_model_record_004f5970(index);
    }
    const auto state = track_reset_field<void*>(record, 0x5ae);
    if (state) scratch.frame[21] = track_reset_field<Word>(state, 0x54);
    else scratch.frame[21] = 0;

    const Word z = scratch.channels[1];
    const Word y = scratch.channels[5];
    const Word x = scratch.channels[3];
    set_track_pose_005f5a40(reinterpret_cast<Word>(const_cast<Word*>(scratch.frame)), x, y, z);
    const Word roll = scratch.channels[0];
    const Word pitch = scratch.channels[2];
    const Word yaw = scratch.channels[4];
    write_track_angles_005f5a90(const_cast<Word*>(scratch.frame), yaw, pitch, roll);

    const Word encoded = track_reset_field<Word>(packet, 8);
    const Word old_mode = track_reset_field<Word>(this, 0x328);
    const Word mode = 0u - ((encoded >> 20u) & 1u);
    if (old_mode != mode) {
        const Word index = track_reset_field<std::uint8_t>(packet, 7) & 0x7fu;
        const Word table = track_reset_field<Word>(this, 0);
        const Word callback = track_reset_field<Word>(reinterpret_cast<void*>(table), 4);
        reinterpret_cast<SelectModel>(callback)(this, index);
        nr::physics::initialize_model_aux_0059fa90(this);
    }
    if (track_reset_field<std::uint8_t>(this, 0x324) & 1u) {
        const Word tick = (track_reset_field<std::uint16_t>(packet, 0) >> 1u) & 0x3ffu;
        const Word previous = track_reset_field<Word>(this, 0x314);
        const auto difference = network::difference10_005ceb90(tick, previous);
        track_reset_field<Word>(this, 0x320) = static_cast<Word>(difference);
        if ((difference > 0 && difference <= 36) || (difference >= -36 && difference < 0)) {
            const Word rate = homes[1];
            reinterpret_cast<ShortModelPrediction*>(this)->predict_0059fad0(
                difference, const_cast<Word*>(scratch.frame), rate, 0);
        } else if (difference != 0) {
            nr::physics::initialize_model_aux_0059fa90(this);
        }
    }
    for (Word index = 0; index != 38; ++index) {
        const Word value = scratch.frame[index];
        track_reset_field<Word>(this, 4u + index * 4u) = value;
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

// Main 005A01E0..005A02AC. Frame and tick are captured after the mode callbacks.
__declspec(noinline) Word __thiscall ShortModelAuxiliary::accept_frame_005a01e0(
    Word, const void*, Word, Word, Word) {
    auto* homes = reinterpret_cast<volatile Word*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const Word mode = homes[4];
    if (track_reset_field<Word>(this, 0x328) != mode) {
        const Word index = homes[0];
        // Keep the live argument read ahead of the virtual lookup.
        std::atomic_signal_fence(std::memory_order_seq_cst);
        const Word table = track_reset_field<Word>(this, 0);
        const Word callback = track_reset_field<Word>(reinterpret_cast<void*>(table), 4);
        reinterpret_cast<SelectModel>(callback)(this, index);
        nr::physics::initialize_model_aux_0059fa90(this);
    }
    const auto flags = track_reset_field<std::uint8_t>(this, 0x324);
    auto* frame = reinterpret_cast<void*>(homes[1]);
    const Word tick = homes[2];
    if (flags & 1u) {
        const Word previous = track_reset_field<Word>(this, 0x314);
        const auto difference = network::difference10_005ceb90(tick, previous);
        track_reset_field<Word>(this, 0x320) = static_cast<Word>(difference);
        if ((difference > 0 && difference <= 36) || (difference >= -36 && difference < 0)) {
            const Word rate = homes[3];
            reinterpret_cast<ShortModelPrediction*>(this)->predict_0059fad0(difference, frame, rate, 0);
        } else if (difference != 0) {
            nr::physics::initialize_model_aux_0059fa90(this);
        }
    }
    // Forward word copies preserve overlapping input and output.
    for (Word index = 0; index != 38; ++index) {
        const Word value = track_reset_field<Word>(frame, index * 4u);
        track_reset_field<Word>(this, 4u + index * 4u) = value;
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
    const Word final_mode = homes[4];
    track_reset_field<Word>(this, 0x328) = final_mode;
    return final_mode;
}
}
