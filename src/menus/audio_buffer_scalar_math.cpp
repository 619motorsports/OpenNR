#include "../platform/msvc_alias.h"
#include "audio_buffer_layout.h"
#if !defined(NR2003_SERVER_AUDIO)
#include "../physics/track_initialization.h"
#endif

#include <cfloat>
#include <cstring>

namespace nr2003::menus {

namespace {

NR_ASSERT_X87_80();

#if defined(NR2003_SERVER_AUDIO)
constexpr std::uint32_t rate_limit[2] = {0, 0x3ff00000}; // 006E8808
constexpr std::uint32_t pan_zero[2] = {0, 0}; // 006E94B0
constexpr std::uint32_t rate_scale = 0x46ac4400; // 006FE9C8
constexpr std::uint32_t pan_scale = 0x461c4000; // 006F4214
constexpr std::uint32_t relative_rate_scale = 0x383e37c6; // 006F29F0
#else
constexpr auto& rate_limit = nr::physics::track_constant_006e9808;
constexpr auto& pan_zero = nr::physics::track_constant_006ea4b0;
constexpr auto& rate_scale = audio_rate_scale_006ff9c8;
constexpr auto& pan_scale = audio_pan_scale_006f5214;
constexpr auto& relative_rate_scale = audio_relative_rate_scale_006f39f0;
#endif
constexpr std::uint32_t relative_rate_one = 0x3f800000; // Main 006E97D8 / Server 006E87D8

float float_from_bits(std::uint32_t raw) {
    float value;
    std::memcpy(&value, &raw, sizeof value);
    return value;
}

double double_from_words(const std::uint32_t (&words)[2]) {
    double value;
    std::memcpy(&value, words, sizeof value);
    return value;
}

std::uint32_t scale_and_truncate(std::uint32_t input, const std::uint32_t& scale) {
    const auto product = static_cast<long double>(float_from_bits(input)) *
        static_cast<long double>(float_from_bits(scale));
    return static_cast<std::uint32_t>(static_cast<std::int64_t>(product));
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

std::uint32_t convert_audio_rate(std::uint32_t input, const volatile std::uint32_t& minimum,
    const volatile std::uint32_t& maximum) {
    if (static_cast<double>(float_from_bits(input)) == double_from_words(rate_limit))
        return 0;
    const auto rate = scale_and_truncate(input, rate_scale);
    const auto lo = minimum;
    if (rate < lo) return lo;
    const auto hi = maximum;
    return rate > hi ? hi : rate;
}

std::int32_t convert_audio_pan(std::uint32_t raw) {
    const double value = static_cast<double>(float_from_bits(raw));
    const double zero = double_from_words(pan_zero);
    if (!(value < zero) && !(value > zero)) return 0;
    const auto pan = static_cast<std::int32_t>(scale_and_truncate(raw, pan_scale));
    return pan < -10000 ? -10000 : pan > 10000 ? 10000 : pan;
}

// 004F4330 and 004F3E40 return the unrounded product in ST0.
long double relative_audio_rate(std::uint32_t rate) {
    if (rate) {
        return static_cast<long double>(static_cast<std::int32_t>(rate)) *
            static_cast<long double>(float_from_bits(relative_rate_scale));
    }
    return static_cast<long double>(float_from_bits(relative_rate_one));
}

} // namespace

#if !defined(NR2003_SERVER_AUDIO)
std::uint32_t __cdecl convert_audio_rate_006c3b30(float input) {
    return convert_audio_rate(bits(input), audio_min_rate_0075ca34, audio_max_rate_0075ca38);
}

std::int32_t __cdecl convert_audio_pan_006c3bb0(float input) {
    return convert_audio_pan(bits(input));
}

long double __fastcall audio_buffer_relative_rate_004f4330(void* storage) {
    return relative_audio_rate(convert_audio_rate(buffer_rate_bits(static_cast<const AudioBuffer*>(storage)),
        audio_min_rate_0075ca34, audio_max_rate_0075ca38));
}
#endif

}

#if defined(NR2003_SERVER_AUDIO)
namespace nr2003::server {

extern std::uint32_t audio_min_rate_0075ba9c;
extern std::uint32_t audio_max_rate_0075baa0;

std::uint32_t __cdecl convert_audio_rate_006c3640(float input) {
    return menus::convert_audio_rate(menus::bits(input), audio_min_rate_0075ba9c, audio_max_rate_0075baa0);
}

std::int32_t __cdecl convert_audio_pan_006c36c0(float input) {
    return menus::convert_audio_pan(menus::bits(input));
}

long double __fastcall audio_buffer_relative_rate_004f3e40(menus::AudioBuffer* buffer) {
    return menus::relative_audio_rate(menus::convert_audio_rate(menus::buffer_rate_bits(buffer),
        audio_min_rate_0075ba9c, audio_max_rate_0075baa0));
}

}
#endif
