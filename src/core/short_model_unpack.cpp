#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "short_model_decode.h"

#if defined(_WIN32) && (!defined(NR2003_EXTENDED_X87) || !defined(__clang__) || !defined(__i386__))
#error Frame unpacking requires its Clang i386 strict80 profile.
#endif
#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

namespace nr2003::core {
// Main 006F6F20: the short and full packets share this scale.
alignas(float) const std::uint8_t short_model_literal_006f6f20[] = {0x00, 0x29, 0xc9, 0x3a};

// Main 005A2CC0..005A2D6A. The packet home becomes signed scratch after the third output.
__declspec(noinline) std::uint32_t __cdecl unpack_short_frame_005a2cc0(
    void*, void*, void*, void*, void*, void*, const void*) {
    using Word = std::uint32_t;
    auto* homes = reinterpret_cast<volatile Word*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto* packet = reinterpret_cast<const void*>(homes[6]);
    auto code = track_reset_field<Word>(packet, 4) & 0xffffffu;
    long double value = unpack_track_position_00516e0a(static_cast<std::int32_t>(code));
    auto* output = reinterpret_cast<volatile Word*>(homes[0]);
    *output = __builtin_bit_cast(Word, static_cast<float>(value));

    auto signed_code = static_cast<std::int32_t>(track_reset_field<Word>(packet, 12) << 3u) >> 15;
    value = unpack_track_descriptor_005beaf0(track_reset_descriptor_00e0b68c, signed_code);
    output = reinterpret_cast<volatile Word*>(homes[1]);
    *output = __builtin_bit_cast(Word, static_cast<float>(value));

    code = (track_reset_field<Word>(packet, 8) >> 21u) & 0x1ffu;
    value = unpack_track_descriptor_005beaf0(track_reset_descriptor_00e0b640, static_cast<std::int32_t>(code));
    output = reinterpret_cast<volatile Word*>(homes[2]);
    auto* const fourth = reinterpret_cast<volatile Word*>(homes[3]);
    *output = __builtin_bit_cast(Word, static_cast<float>(value));

    signed_code = static_cast<std::int32_t>(track_reset_field<Word>(packet, 12) << 20u) >> 20;
    homes[6] = static_cast<Word>(signed_code);
    value = static_cast<std::int32_t>(homes[6]);
    value = value * *reinterpret_cast<const volatile float*>(short_model_literal_006f6f20);
    *fourth = __builtin_bit_cast(Word, static_cast<float>(value));

    signed_code = static_cast<std::int16_t>(
        track_reset_field<std::uint16_t>(packet, 2) << 6u) >> 6;
    value = unpack_track_descriptor_005beaf0(track_reset_descriptor_00e0b65c, signed_code);
    output = reinterpret_cast<volatile Word*>(homes[4]);
    *output = __builtin_bit_cast(Word, static_cast<float>(value));

    signed_code = static_cast<std::int32_t>(track_reset_field<Word>(packet, 8) << 22u) >> 22;
    value = unpack_track_descriptor_005beaf0(track_reset_descriptor_00e0b6a4, signed_code);
    output = reinterpret_cast<volatile Word*>(homes[5]);
    *output = __builtin_bit_cast(Word, static_cast<float>(value));
    return nr::platform::ptr_to_u32(output);
}
}
