#include "track_frame.h"

namespace nr::physics {

std::uint8_t track_refresh_flag_00bcf730{};
float track_length_value_00bad918{};
// Main 0050F7E0.
std::uint8_t __cdecl track_refresh_enabled_0050f7e0() {
    return static_cast<const volatile std::uint8_t&>(track_refresh_flag_00bcf730);
}

// Main 00516E1A.
float __cdecl track_length_00516e1a() {
    return static_cast<const volatile float&>(track_length_value_00bad918);
}

}
