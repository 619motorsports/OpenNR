#include "short_model_decode.h"
#include <cmath>

#if defined(_WIN32) && (!defined(NR2003_SHORT_MODEL_INTRINSICS) || !defined(_MSC_VER) || !defined(_M_IX86))
#error Unpack math requires its MSVC x87 intrinsic profile.
#endif
#pragma intrinsic(tan)

namespace nr2003::core {
// Main 00516E0A..00516E14. Return the live extended value in ST0.
long double __cdecl unpack_track_position_00516e0a(std::int32_t value) {
    return static_cast<long double>(value) *
        *static_cast<const volatile float*>(&nr::physics::track_float_00bcf6f0);
}

// Main 005BEAF0..005BEB02. Keep the angle and result unspilled.
long double __cdecl unpack_track_descriptor_005beaf0(const void* descriptor, std::int32_t value) {
    const double angle = static_cast<double>(value) * track_reset_field<float>(descriptor, 8);
    return tan(angle) * track_reset_field<float>(descriptor, 12);
}
}
