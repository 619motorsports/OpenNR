#pragma once

#include <cstdint>

namespace nr2003::menus::pcm {

// Main 006F3968 and Server 006F2968 hold the same binary32 value.
inline const float gain_scale = 32767.0f;

// Main 006C5018 and Server 006C4B28 truncate the x87 product to a signed qword.
inline std::uint64_t fixed_gain(const float* gain) {
    std::uint16_t saved_control;
    std::uint16_t chop_control;
    std::uint64_t bits;
    __asm {
        mov eax, gain
        fld dword ptr [eax]
        fmul dword ptr [gain_scale]
        fstcw word ptr [saved_control]
        fwait
        mov ax, saved_control
        or ah, 0ch
        mov chop_control, ax
        fldcw word ptr [chop_control]
        fistp qword ptr [bits]
        fldcw word ptr [saved_control]
    }
    return bits;
}

inline std::uint64_t packed_gain(std::uint64_t bits) {
    // Stock shifts and ORs the entire signed result, not just its low word.
    const auto two = bits | (bits << 16);
    return two | (two << 32);
}

#pragma pack(push, 1)
struct Word {
    std::uint16_t bits;
};
#pragma pack(pop)
static_assert(sizeof(Word) == 2 && alignof(Word) == 1);

using Destination = volatile Word*;
using Source = const volatile Word*;

using MmxProbe = std::uint8_t (__cdecl*)();

template<unsigned Shift>
inline std::uint16_t scale_sample(std::uint16_t bits, std::uint32_t gain) {
    const auto sample = static_cast<std::int16_t>(bits);
    const auto product = static_cast<std::uint32_t>(sample) * gain;
    // Only the low word survives. SAR and SHR have the same low word at 15 or 16.
    return static_cast<std::uint16_t>(product >> Shift);
}

inline std::uint16_t downmix_sample(Source source, std::uint32_t gain) {
    const auto left = scale_sample<16>(source[0].bits, gain);
    const auto right = scale_sample<16>(source[1].bits, gain);
    return static_cast<std::uint16_t>(left + right);
}

} // namespace nr2003::menus::pcm
