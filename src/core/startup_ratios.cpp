#include "startup_ratios.h"
#include "network/tapi_static_startup.h"
#include "physics/track_coordinates.h"
#include "physics/track_initialization.h"
#include "physics/pit_lane_query.h"
#include "network/discovery_configuration.h"
#include <cmath>
#include <intrin.h>

#pragma intrinsic(sqrt)

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
#pragma float_control(except, off)
#pragma fenv_access(off)
#pragma float_control(precise, off)
namespace nr2003::core {

// Main 004013B0, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_004013b0() {
    const auto numerator = network::tapi_phase_numerator_006e97d4;
    startup_ratio_00760d0c =
        numerator / startup_ratio_006e976c;
}
__declspec(noinline) void __cdecl start_startup_ratio_004013a0() {
    initialize_startup_ratio_004013b0();
}

// Main 004013E0, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_004013e0() {
    const auto numerator = nr::physics::track_one_006e97d8;
    startup_ratio_00760b34 =
        numerator / startup_ratio_00760d0c;
}
__declspec(noinline) void __cdecl start_startup_ratio_004013d0() {
    initialize_startup_ratio_004013e0();
}

// Main 00401410, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00401410() {
    const auto numerator = network::tapi_frame_numerator_006e97dc;
    startup_ratio_00760d04 =
        numerator / startup_ratio_006e9770;
}
__declspec(noinline) void __cdecl start_startup_ratio_00401400() {
    initialize_startup_ratio_00401410();
}

// Main 00401440, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00401440() {
    const auto numerator = nr::physics::track_one_006e97d8;
    startup_ratio_00760cfc =
        numerator / startup_ratio_00760d04;
}
__declspec(noinline) void __cdecl start_startup_ratio_00401430() {
    initialize_startup_ratio_00401440();
}

// Main 00401470, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00401470() {
    const auto numerator = startup_ratio_006e97e0;
    startup_ratio_00760b40 =
        numerator / startup_ratio_006e9774;
}
__declspec(noinline) void __cdecl start_startup_ratio_00401460() {
    initialize_startup_ratio_00401470();
}

// Main 004014A0, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_004014a0() {
    const auto numerator = nr::physics::track_one_006e97d8;
    startup_ratio_00760b4c =
        numerator / startup_ratio_006e9778;
}
__declspec(noinline) void __cdecl start_startup_ratio_00401490() {
    initialize_startup_ratio_004014a0();
}

// Main 004014D0, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_004014d0() {
    const auto numerator = nr::physics::track_one_006e97d8;
    startup_ratio_00760d08 =
        numerator / startup_ratio_006e977c;
}
__declspec(noinline) void __cdecl start_startup_ratio_004014c0() {
    initialize_startup_ratio_004014d0();
}

// Main 00401500, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00401500() {
    const auto numerator = nr::physics::track_one_006e97d8;
    startup_ratio_00760b3c =
        numerator / startup_ratio_006e9780;
}
__declspec(noinline) void __cdecl start_startup_ratio_004014f0() {
    initialize_startup_ratio_00401500();
}

// Main 00401530, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00401530() {
    startup_ratio_00760d14 =
        nr::physics::track_one_006e97d8 / startup_ratio_006e9784;
}
__declspec(noinline) void __cdecl start_startup_ratio_00401520() {
    initialize_startup_ratio_00401530();
}

// Main 00401560, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00401560() {
    startup_ratio_00760b48 =
        nr::physics::track_one_006e97d8 / startup_ratio_006e978c;
}
__declspec(noinline) void __cdecl start_startup_ratio_00401550() {
    initialize_startup_ratio_00401560();
}

// Main 00401590, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00401590() {
    const auto numerator = *static_cast<const volatile float*>(&startup_ratio_006e9790);
    startup_ratio_00760d20 = numerator * startup_ratio_006e97f0;
}
__declspec(noinline) void __cdecl start_startup_ratio_00401580() {
    initialize_startup_ratio_00401590();
}

// Main 004015C0, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_004015c0() {
    const auto numerator = *static_cast<const volatile float*>(&startup_ratio_006e9794);
    startup_ratio_00760b30 = numerator * startup_ratio_006e97f0;
}
__declspec(noinline) void __cdecl start_startup_ratio_004015b0() {
    initialize_startup_ratio_004015c0();
}

// Main 004015F0, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_004015f0() {
    const auto* value = static_cast<const volatile float*>(&startup_ratio_006e9798);
    startup_ratio_00760d00 = *value * *value;
}
__declspec(noinline) void __cdecl start_startup_ratio_004015e0() {
    initialize_startup_ratio_004015f0();
}

// Main 00401620 through 0040166A.
__declspec(noinline) void __cdecl initialize_startup_geometry_00401620() {
    const auto& one = *reinterpret_cast<const double*>(nr::physics::track_constant_006e9808);
    startup_ratio_00760b44 = static_cast<float>(::sqrt(one - startup_ratio_00760d00));
    _ReadWriteBarrier();
    startup_ratio_00760d1c = startup_ratio_006e9800 /
        ((nr::physics::track_one_006e97d8 - startup_ratio_00760d00) *
         network::discovery_minimum_interval_006e9804);
    _ReadWriteBarrier();
    const auto& pi = *reinterpret_cast<const double*>(nr::physics::track_constant_006e97f8);
    startup_ratio_00760d18 = static_cast<float>(
        (startup_ratio_006e9798 * pi) / startup_ratio_00760b44);
}
__declspec(noinline) void __cdecl start_startup_geometry_00401610() {
    initialize_startup_geometry_00401620();
}

// Main 00401680, eleven bytes.
__declspec(noinline) void __cdecl initialize_selected_model_00401680() {
    nr::physics::selected_model_00760b38 = nullptr;
}
__declspec(noinline) void __cdecl start_selected_model_00401670() {
    initialize_selected_model_00401680();
}

// Main 00402C80, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00402c80() {
    startup_ratio_00760ef0 = network::tapi_phase_numerator_006e97d4 / startup_ratio_006e9840;
}
__declspec(noinline) void __cdecl start_startup_ratio_00402c70() {
    initialize_startup_ratio_00402c80();
}

// Main 00402CB0, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00402cb0() {
    startup_ratio_00760d28 = nr::physics::track_one_006e97d8 / startup_ratio_00760ef0;
}
__declspec(noinline) void __cdecl start_startup_ratio_00402ca0() {
    initialize_startup_ratio_00402cb0();
}

// Main 00402CE0, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00402ce0() {
    startup_ratio_00760eac = network::tapi_frame_numerator_006e97dc / startup_ratio_006e9844;
}
__declspec(noinline) void __cdecl start_startup_ratio_00402cd0() {
    initialize_startup_ratio_00402ce0();
}

// Main 00402D10, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00402d10() {
    startup_ratio_00760e68 = nr::physics::track_one_006e97d8 / startup_ratio_00760eac;
}
__declspec(noinline) void __cdecl start_startup_ratio_00402d00() {
    initialize_startup_ratio_00402d10();
}

// Main 00402D40, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00402d40() {
    startup_ratio_00760dc8 = startup_ratio_006e97e0 / startup_ratio_006e9848;
}
__declspec(noinline) void __cdecl start_startup_ratio_00402d30() {
    initialize_startup_ratio_00402d40();
}

// Main 00402D70, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00402d70() {
    startup_ratio_00760e4c = nr::physics::track_one_006e97d8 / startup_ratio_006e984c;
}
__declspec(noinline) void __cdecl start_startup_ratio_00402d60() {
    initialize_startup_ratio_00402d70();
}

// Main 00402DA0, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00402da0() {
    startup_ratio_00760ec8 = nr::physics::track_one_006e97d8 / startup_ratio_006e9850;
}
__declspec(noinline) void __cdecl start_startup_ratio_00402d90() {
    initialize_startup_ratio_00402da0();
}

// Main 00402DD0, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00402dd0() {
    startup_ratio_00760d90 = nr::physics::track_one_006e97d8 / startup_ratio_006e9854;
}
__declspec(noinline) void __cdecl start_startup_ratio_00402dc0() {
    initialize_startup_ratio_00402dd0();
}

// Main 00402E00, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00402e00() {
    startup_ratio_00760ef4 = nr::physics::track_one_006e97d8 / startup_ratio_006e9858;
}
__declspec(noinline) void __cdecl start_startup_ratio_00402df0() {
    initialize_startup_ratio_00402e00();
}

// Main 00402E30, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00402e30() {
    startup_ratio_00760e48 = nr::physics::track_one_006e97d8 / startup_ratio_006e9860;
}
__declspec(noinline) void __cdecl start_startup_ratio_00402e20() {
    initialize_startup_ratio_00402e30();
}

// Main 00402E60, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00402e60() {
    const auto numerator = *static_cast<const volatile float*>(&startup_ratio_006e9864);
    startup_ratio_00760fa8 = numerator * startup_ratio_006e97f0;
}
__declspec(noinline) void __cdecl start_startup_ratio_00402e50() {
    initialize_startup_ratio_00402e60();
}

// Main 00402E90, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00402e90() {
    const auto numerator = *static_cast<const volatile float*>(&startup_ratio_006e9868);
    startup_ratio_00760d24 = numerator * startup_ratio_006e97f0;
}
__declspec(noinline) void __cdecl start_startup_ratio_00402e80() {
    initialize_startup_ratio_00402e90();
}

// Main 00402EC0, nineteen bytes.
__declspec(noinline) void __cdecl initialize_startup_ratio_00402ec0() {
    const auto numerator = *static_cast<const volatile float*>(&startup_ratio_006e986c);
    startup_ratio_00760e6c = numerator * *static_cast<const volatile float*>(&startup_ratio_006e986c);
}
__declspec(noinline) void __cdecl start_startup_ratio_00402eb0() {
    initialize_startup_ratio_00402ec0();
}

// Main 00402EF0 through 00402F3A.
__declspec(noinline) void __cdecl initialize_startup_geometry_00402ef0() {
    const auto& one = *reinterpret_cast<const double*>(nr::physics::track_constant_006e9808);
    startup_ratio_00760e14 = static_cast<float>(::sqrt(one - startup_ratio_00760e6c));
    _ReadWriteBarrier();
    startup_ratio_00760f38 = startup_ratio_006e9800 /
        ((nr::physics::track_one_006e97d8 - startup_ratio_00760e6c) *
         network::discovery_minimum_interval_006e9804);
    _ReadWriteBarrier();
    const auto& pi = *reinterpret_cast<const double*>(nr::physics::track_constant_006e97f8);
    startup_ratio_00760ef8 = static_cast<float>(
        (startup_ratio_006e986c * pi) / startup_ratio_00760e14);
}
__declspec(noinline) void __cdecl start_startup_geometry_00402ee0() {
    initialize_startup_geometry_00402ef0();
}

}
