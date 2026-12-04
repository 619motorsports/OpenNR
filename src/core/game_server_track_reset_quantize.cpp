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

// Main 00516DFA / Server 0051690A.
#if defined(NR2003_SERVER_TRACK_RESET)
__declspec(noinline) std::uint32_t __cdecl quantize_track_reset_position_0051690a(float value_arg) {
#else
__declspec(noinline) std::uint32_t __cdecl quantize_track_reset_position_00516dfa(float value_arg) {
#endif
    const auto scale = binding_load_float(position_scale());
    const auto scaled = binding_multiply_float(scale, value_arg);
    return static_cast<std::uint32_t>(binding_truncate_integer(scaled));
}

// Main 005BEAC0 / Server 005BE5D0.
#if defined(NR2003_SERVER_TRACK_RESET)
__declspec(noinline) std::int32_t __cdecl pack_track_reset_value_005be5d0(const void* descriptor, float value_arg) {
#else
__declspec(noinline) std::int32_t __cdecl pack_track_reset_value_005beac0(const void* descriptor, float value_arg) {
#endif
    const auto value = binding_load_float(value_arg);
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
