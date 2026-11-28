#include "game_server_track_reset_providers.h"

#include "x87_integer.h"
#include "x87_trig.h"

#if defined(NR2003_SERVER_TRACK_RESET)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
#else
namespace nr2003::core {
#endif
namespace {
using nr2003::core::binding_atan;
using nr2003::core::binding_load_float;
using nr2003::core::binding_multiply_float;
using nr2003::core::binding_truncate_integer;
using nr2003::core::track_reset_field;

const volatile float& position_scale() {
#if defined(NR2003_SERVER_TRACK_RESET)
    return track_reset_field<float>(server_zero_state_00760000, 0x00bac980 - 0x00760000);
#else
    return nr::physics::track_float_00bad910;
#endif
}
}

// The native tail call to _ftol returns the wide conversion in EDX:EAX.
#if defined(NR2003_SERVER_TRACK_RESET)
__declspec(noinline) std::uint32_t __cdecl quantize_track_reset_position_0051690a(float value_arg) {
#else
__declspec(noinline) std::uint32_t __cdecl quantize_track_reset_position_00516dfa(float value_arg) {
#endif
    __asm__ volatile("" : : "m"(value_arg));
    const auto* const home = static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 8;
    const auto scale = binding_load_float(position_scale());
    const auto scaled = binding_multiply_float(scale, track_reset_field<float>(home, 0));
    const auto wide = static_cast<std::uint64_t>(binding_truncate_integer(scaled));
    auto low = static_cast<std::uint32_t>(wide);
    __asm__ volatile("" : "+a"(low) : "d"(static_cast<std::uint32_t>(wide >> 32)));
    return low;
}

#if defined(NR2003_SERVER_TRACK_RESET)
__declspec(noinline) std::int32_t __cdecl pack_track_reset_value_005be5d0(const void* descriptor, float value_arg) {
#else
__declspec(noinline) std::int32_t __cdecl pack_track_reset_value_005beac0(const void* descriptor, float value_arg) {
#endif
    __asm__ volatile("" : : "m"(value_arg));
    const auto* const home = static_cast<const std::uint8_t*>(__builtin_frame_address(0)) + 12;
    const auto value = binding_load_float(track_reset_field<float>(home, 0));
    const auto argument = binding_multiply_float(value, track_reset_field<float>(descriptor, 0));
    const auto angle = binding_atan(argument, 1.0L);
    const auto scaled = binding_multiply_float(angle, track_reset_field<float>(descriptor, 4));
    const auto low = static_cast<std::uint32_t>(binding_truncate_integer(scaled));
    const auto code = __builtin_bit_cast(std::int32_t, low);

    // These are ordered signed gates; the upper bound is not read below the lower one.
    const auto minimum = track_reset_field<std::int32_t>(descriptor, 0x10);
    if (code < minimum)
        return minimum;
    const auto maximum = track_reset_field<std::int32_t>(descriptor, 0x14);
    return code <= maximum ? code : maximum;
}
}
