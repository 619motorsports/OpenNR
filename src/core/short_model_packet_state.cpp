#if !defined(NR2003_EXTENDED_X87)
#error This unit requires the extended x87 compiler rule.
#endif
#include "short_model_decode.h"
#include "game_server_session_control.h"
#include "x87_trig.h"

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);
static_assert(sizeof(void*) == 4);

namespace nr2003::core {
namespace {
using Word = std::uint32_t;
}

// Main 005A2DB0..005A2F28. The packet home is reused after saving the packet pointer.
__declspec(noinline) Word __cdecl decode_extended_model_state_005a2db0(void*, const void*) {
    auto* homes = reinterpret_cast<volatile Word*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto* packet = reinterpret_cast<const void*>(homes[1]);
    const Word encoded = (track_reset_field<Word>(packet, 0x3c) >> 19u) & 0x3ffu;
    const auto first_value = unpack_track_descriptor_005beaf0(
        track_reset_descriptor_00e0b6c0, static_cast<std::int32_t>(encoded));
    Word header;
    __asm__ volatile("movzwl 2(%2), %0; fstps %1"
                     : "=&r"(header), "=m"(homes[1]) : "r"(packet), "t"(first_value) : "st", "memory");
    const auto second_value = unpack_track_descriptor_005beaf0(
        track_reset_descriptor_00e0b704, static_cast<std::int32_t>((header >> 10u) & 0x1fu));
    auto* model = reinterpret_cast<std::uint8_t*>(homes[0]);
    volatile Word scratch;
    binding_store_float(const_cast<Word*>(&scratch), second_value);

    auto* clock = reinterpret_cast<ServerSessionControlModel*>(model);
    bool interpolate = false;
    if (clock->active_005a1980() != 0) {
        const Word previous = clock->tick_005a19a0();
        const Word tick = track_reset_field<std::uint16_t>(packet, 2) & 0x3ffu;
        const auto difference = network::difference10_005ceb90(tick, previous);
        homes[0] = static_cast<Word>(difference);
        interpolate = difference > 0;
    }
    if (interpolate) {
        __asm__ volatile("fildl %0; fdivrs %1; flds %2; fsubs 0x1508(%4); "
                         "fmul %%st(1), %%st; fstps 0x150c(%4); flds %3; fsubs 0x1510(%4); "
                         "fmul %%st(1), %%st; fstps 0x1514(%4); fstp %%st(0)"
                         : : "m"(homes[0]), "m"(nr::physics::track_one_006e97d8),
                             "m"(homes[1]), "m"(scratch), "r"(model) : "st", "st(1)", "memory");
    } else {
        const Word first = homes[1];
        const Word second = scratch;
        track_reset_field<Word>(model, 0x1508) = first;
        track_reset_field<Word>(model, 0x150c) = 0;
        track_reset_field<Word>(model, 0x1510) = second;
        track_reset_field<Word>(model, 0x1514) = 0;
    }

    const Word packed_flags = track_reset_field<Word>(packet, 0x3c);
    const Word old_flags = track_reset_field<Word>(model, 0x14fc);
    const Word flags = (old_flags & ~7u) | ((packed_flags >> 14u) & 7u);
    track_reset_field<Word>(model, 0x14fc) = flags;
    const Word extra_flag = (track_reset_field<std::uint16_t>(packet, 2) >> 12u) & 8u;
    track_reset_field<Word>(model, 0x14fc) = (flags & ~0x18u) | extra_flag;

    const auto signed_channel = static_cast<std::int32_t>(track_reset_field<Word>(packet, 0x3c) << 18u) >> 25;
    const auto blend = unpack_track_descriptor_005beaf0(track_reset_descriptor_00e0b6dc, signed_channel);
    binding_store_float(model + 0x1554, blend);
    const Word mode = (track_reset_field<Word>(packet, 0x3c) >> 17u) & 3u;
    decode_short_packet_flags_005a2f30(&homes[1], &homes[0], &scratch, mode);

    const Word first = homes[1];
    const Word current_flags = track_reset_field<Word>(model, 0x14fc);
    const Word first_flags = (current_flags & ~0x20u) | ((first << 5u) & 0x20u);
    const Word third = scratch;
    const Word second = homes[0];
    track_reset_field<std::uint8_t>(model, 0x14fb) = 1;
    const Word rest = ((second << 6u) & 0x40u) | ((third << 7u) & 0x80u);
    track_reset_field<Word>(model, 0x14fc) = (first_flags & ~0xc0u) | rest;
    return first_flags;
}

// Main 005A2FD0..005A313D. The incoming homes become float words, then decoded flags.
__declspec(noinline) Word __cdecl decode_short_model_state_005a2fd0(void*, const void*) {
    auto* homes = reinterpret_cast<volatile Word*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto* packet = reinterpret_cast<const void*>(homes[1]);
    const Word encoded = (track_reset_field<Word>(packet, 8) >> 10u) & 0x3ffu;
    binding_store_float(const_cast<Word*>(&homes[1]), unpack_track_descriptor_005beaf0(
        track_reset_descriptor_00e0b6c0, static_cast<std::int32_t>(encoded)));
    const Word header_channel = track_reset_field<std::uint16_t>(packet, 0) >> 11u;
    const long double second_channel = unpack_track_descriptor_005beaf0(
        track_reset_descriptor_00e0b704, static_cast<std::int32_t>(header_channel));
    auto* const model = reinterpret_cast<std::uint8_t*>(homes[0]);
    volatile Word scratch;
    binding_store_float(const_cast<Word*>(&scratch), second_channel);

    auto* const clock = reinterpret_cast<ServerSessionControlModel*>(model);
    bool interpolate = false;
    if (clock->active_005a1980() != 0) {
        const Word previous_tick = clock->tick_005a19a0();
        const Word tick = (track_reset_field<std::uint16_t>(packet, 0) >> 1u) & 0x3ffu;
        const auto difference = network::difference10_005ceb90(tick, previous_tick);
        homes[0] = static_cast<Word>(difference);
        interpolate = difference > 0;
    }
    if (interpolate) {
        __asm__ volatile("fildl %0; fdivrs %1; flds %2; fsubs 0x1508(%4); "
                         "fmul %%st(1), %%st; fstps 0x150c(%4); flds %3; fsubs 0x1510(%4); "
                         "fmul %%st(1), %%st; fstps 0x1514(%4); fstp %%st(0)"
                         : : "m"(homes[0]), "m"(nr::physics::track_one_006e97d8),
                             "m"(homes[1]), "m"(scratch), "r"(model) : "st", "st(1)", "memory");
    } else {
        const Word first = homes[1];
        const Word second = scratch;
        track_reset_field<Word>(model, 0x1508) = first;
        track_reset_field<Word>(model, 0x150c) = 0;
        track_reset_field<Word>(model, 0x1510) = second;
        track_reset_field<Word>(model, 0x1514) = 0;
    }

    const Word packed_flags = track_reset_field<Word>(packet, 12);
    const Word old_flags = track_reset_field<Word>(model, 0x14fc);
    Word flags = (((packed_flags >> 29u) ^ old_flags) & 7u) ^ old_flags;
    track_reset_field<Word>(model, 0x14fc) = flags;
    const Word extra_flag = (track_reset_field<Word>(packet, 4) >> 28u) & 8u;
    flags = (flags & 0xffffffe7u) | extra_flag;
    track_reset_field<Word>(model, 0x14fc) = flags;

    const auto signed_channel = static_cast<std::int32_t>(
        static_cast<std::int16_t>(track_reset_field<std::uint16_t>(packet, 2))) >> 10;
    binding_store_float(model + 0x1554, unpack_track_descriptor_005beaf0(
        track_reset_descriptor_00e0b6dc, signed_channel));
    const Word mode = track_reset_field<Word>(packet, 8) >> 30u;
    decode_short_packet_flags_005a2f30(&homes[1], &homes[0], &scratch, mode);

    const Word first = homes[1];
    const Word current_flags = track_reset_field<Word>(model, 0x14fc);
    const Word first_flags = (((first << 5u) ^ current_flags) & 0x20u) ^ current_flags;
    const Word third = scratch;
    const Word second = homes[0];
    const Word second_change = ((second << 6u) ^ first_flags) & 0x40u;
    track_reset_field<std::uint8_t>(model, 0x14fb) = 1;
    const Word second_flags = second_change ^ first_flags;
    track_reset_field<Word>(model, 0x14fc) =
        (((third << 7u) ^ second_flags) & 0x80u) ^ second_flags;
    return first_flags;
}
}
