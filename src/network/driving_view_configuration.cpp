#include "driving_view_configuration.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {

volatile std::uint32_t replay_driving_view_0072ce1c = 1;
volatile std::uint8_t show_gear_and_speed_0072ce20 = 1;
volatile std::uint8_t show_external_gauges_0072ce21 = 1;
volatile std::uint8_t show_cockpit_in_mirror_0072ce22 = 1;

#define REPLAY_DRIVING_VIEW replay_driving_view_0072ce1c
#define SHOW_GEAR_AND_SPEED show_gear_and_speed_0072ce20
#define SHOW_EXTERNAL_GAUGES show_external_gauges_0072ce21
#define SHOW_COCKPIT_IN_MIRROR show_cockpit_in_mirror_0072ce22
#else
namespace nr2003::network {

// Main 0072DE1C. Profile methods reach the same word through their destination.
std::uint32_t replay_driving_view_0072de1c = 1;
volatile std::uint8_t show_gear_and_speed_0072de20 = 1;
volatile std::uint8_t show_external_gauges_0072de21 = 1;
volatile std::uint8_t show_cockpit_in_mirror_0072de22 = 1;

#define REPLAY_DRIVING_VIEW replay_driving_view_0072de1c
#define SHOW_GEAR_AND_SPEED show_gear_and_speed_0072de20
#define SHOW_EXTERNAL_GAUGES show_external_gauges_0072de21
#define SHOW_COCKPIT_IN_MIRROR show_cockpit_in_mirror_0072de22
#endif

// Main and Server 00445710..00445715.
std::uint32_t __cdecl replay_driving_view_00445710() {
    return static_cast<const volatile std::uint32_t&>(REPLAY_DRIVING_VIEW);
}

// Main and Server 00411520..00411524.
__declspec(naked) std::uint32_t __cdecl replay_driving_view_00411520() {
    __asm { jmp replay_driving_view_00445710 }
}

// Main and Server 00445720..0044573C. Positive values above 21 are stored before the reset.
void __cdecl set_replay_driving_view_00445720(std::int32_t view) {
    auto& live = static_cast<volatile std::uint32_t&>(REPLAY_DRIVING_VIEW);
    if (view > 0) {
        live = static_cast<std::uint32_t>(view);
        if (view <= 21) return;
    }
    live = 1;
}

// Main and Server 00445760..004457B0 pass raw bytes, not bools.
std::uint8_t __cdecl show_gear_and_speed_00445760() {
    return SHOW_GEAR_AND_SPEED;
}

void __cdecl set_show_gear_and_speed_00445770(std::uint8_t value) {
    SHOW_GEAR_AND_SPEED = value;
}

std::uint8_t __cdecl show_external_gauges_00445780() {
    return SHOW_EXTERNAL_GAUGES;
}

void __cdecl set_show_external_gauges_00445790(std::uint8_t value) {
    SHOW_EXTERNAL_GAUGES = value;
}

std::uint8_t __cdecl show_cockpit_in_mirror_004457a0() {
    return SHOW_COCKPIT_IN_MIRROR;
}

void __cdecl set_show_cockpit_in_mirror_004457b0(std::uint8_t value) {
    SHOW_COCKPIT_IN_MIRROR = value;
}

#undef REPLAY_DRIVING_VIEW
#undef SHOW_GEAR_AND_SPEED
#undef SHOW_EXTERNAL_GAUGES
#undef SHOW_COCKPIT_IN_MIRROR

}
