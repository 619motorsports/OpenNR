#include "audio_buffer_layout.h"
#include "../physics/track_initialization.h"

#include <cfloat>
#include <cstring>

namespace nr2003::menus {

namespace {

std::uint16_t compare_x87(std::uint32_t input, const std::uint32_t (&limit)[2]) {
    std::uint16_t status;
    __asm__ volatile("flds %1; fcompl %2; fnstsw %0"
        : "=a"(status) : "m"(input), "m"(limit) : "st");
    return status;
}

std::uint32_t scale_and_truncate(std::uint32_t input, const std::uint32_t& scale) {
    std::uint16_t previous, towardZero;
    std::uint64_t integer;
    // Keep the x87 multiply and the private CRT's signed qword conversion.
    __asm__ volatile(
        "flds %[input]; fmuls %[scale]; fstcw %[previous]; fwait;"
        "movw %[previous], %%ax; orw $0x0c00, %%ax; movw %%ax, %[chop];"
        "fldcw %[chop]; fistpll %[integer]; fldcw %[previous]"
        : [previous] "=m"(previous), [chop] "=m"(towardZero), [integer] "=m"(integer)
        : [input] "m"(input), [scale] "m"(scale)
        : "ax", "cc", "st");
    return static_cast<std::uint32_t>(integer);
}

std::uint32_t bits(float value) {
    std::uint32_t raw;
    std::memcpy(&raw, &value, sizeof raw);
    return raw;
}

std::uint32_t buffer_rate_bits(const AudioBuffer* buffer) {
    std::uint32_t raw;
    std::memcpy(&raw, &buffer->rate, sizeof raw);
    return raw;
}

bool odd_condition(std::uint16_t status, std::uint16_t first, std::uint16_t second) {
    return ((status & first) != 0) != ((status & second) != 0);
}

} // namespace

namespace detail {

std::uint32_t convert_audio_rate(std::uint32_t input, const volatile std::uint32_t& minimum,
    const volatile std::uint32_t& maximum) {
    if (odd_condition(compare_x87(input, nr::physics::track_constant_006e9808), 0x0400, 0x4000))
        return 0;
    const auto rate = scale_and_truncate(input, audio_rate_scale_006ff9c8);
    const auto lo = minimum;
    if (rate < lo) return lo;
    const auto hi = maximum;
    return rate > hi ? hi : rate;
}

} // namespace detail

// 006C3B30 and 006C3640 share the scale but read different rate limits.
std::uint32_t __cdecl convert_audio_rate_006c3b30(float input) {
    return detail::convert_audio_rate(bits(input), audio_min_rate_0075ca34, audio_max_rate_0075ca38);
}

std::int32_t __cdecl convert_audio_pan_006c3bb0(float input) {
    const auto raw = bits(input);
    const auto& zero = nr::physics::track_constant_006ea4b0;
    if (!odd_condition(compare_x87(raw, zero), 0x0100, 0x0400) &&
        (compare_x87(raw, zero) & 0x4100) != 0) return 0;
    const auto pan = static_cast<std::int32_t>(scale_and_truncate(raw, audio_pan_scale_006f5214));
    return pan < -10000 ? -10000 : pan > 10000 ? 10000 : pan;
}

// 004F4330 and 004F3E40 return the unrounded product in ST0.
long double __fastcall audio_buffer_relative_rate_004f4330(void* storage) {
    static_assert(LDBL_MANT_DIG == 64);
    const auto rate = detail::convert_audio_rate(buffer_rate_bits(static_cast<const AudioBuffer*>(storage)),
        audio_min_rate_0075ca34, audio_max_rate_0075ca38);
    return rate ? static_cast<long double>(static_cast<std::int32_t>(rate)) * 0x1.7c6f8cp-15f : 1.0L;
}

}

namespace nr2003::server {

extern std::uint32_t audio_min_rate_0075ba9c;
extern std::uint32_t audio_max_rate_0075baa0;

long double __fastcall audio_buffer_relative_rate_004f3e40(menus::AudioBuffer* buffer) {
    const auto rate = menus::detail::convert_audio_rate(menus::buffer_rate_bits(buffer),
        audio_min_rate_0075ba9c, audio_max_rate_0075baa0);
    return rate ? static_cast<long double>(static_cast<std::int32_t>(rate)) * 0x1.7c6f8cp-15f : 1.0L;
}

}
