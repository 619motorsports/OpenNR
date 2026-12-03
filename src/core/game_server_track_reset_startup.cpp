#include "game_server_track_reset_startup.h"

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];

// Main 005A1D30. Read the fourth range after the first three calls.
void __cdecl initialize_track_reset_descriptors_005a1d30() {
    initialize_track_reset_descriptor_005bea40(track_reset_descriptor_00e0b65c, 16.0f, 0x1.921fb6p+0f, 10, 1);
    initialize_track_reset_descriptor_005bea40(track_reset_descriptor_00e0b6a4, 16.0f, 0x1.921fb6p+1f, 10, 1);
    initialize_track_reset_descriptor_005bea40(track_reset_descriptor_00e0b640, 1024.0f, 25.0f, 9, 0);
    const auto range = *reinterpret_cast<const volatile float*>(track_reset_range_006f6edc);
    initialize_track_reset_descriptor_005bea40(track_reset_descriptor_00e0b68c, 128.0f, range, 17, 1);
    initialize_track_reset_descriptor_005bea40(track_reset_descriptor_00e0b6c0, 16.0f, 32000.0f, 10, 0);
    initialize_track_reset_descriptor_005bea40(track_reset_descriptor_00e0b6dc, 128.0f, 0x1.0c1524p-1f, 6, 1);
    initialize_track_reset_descriptor_005bea40(track_reset_descriptor_00e0b704, 12.0f, 1.0f, 5, 0);

    // Stock CRT initializers 005A1A60/005A1A70, 005A1A90/005A1AA0,
    // 005A1AC0/005A1AD0, and 005A1AF0/005A1B00 populate the grouped-packet
    // lateral and heading pack/unpack scales (00E0B6F4, 00E0B63C, 00E0B6BC,
    // 00E0B684). Ensure all four are initialized before any race begins.
    initialize_track_reset_linear_scale_005a1a70();
    *reinterpret_cast<float*>(main_zero_state_00761000 + (0x00e0b63cu - 0x00761000u)) =
        1.0f / *reinterpret_cast<const float*>(track_reset_scale_00e0b6f4);
    initialize_track_reset_angular_scale_005a1ad0();
    *reinterpret_cast<float*>(main_zero_state_00761000 + (0x00e0b684u - 0x00761000u)) =
        1.0f / *reinterpret_cast<const float*>(track_reset_scale_00e0b6bc);
}

// NR2003.exe 005A1A70, 19 bytes.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
#pragma float_control(except, off)
#pragma fenv_access(off)
#pragma float_control(precise, off)
__declspec(noinline)
void __cdecl initialize_track_reset_linear_scale_005a1a70() {
    const auto numerator = network::tapi_phase_numerator_006e97d4;
    *reinterpret_cast<float*>(track_reset_scale_00e0b6f4) =
        numerator / *reinterpret_cast<const float*>(track_reset_range_006f6edc);
}

// NR2003.exe 005A1AD0, 19 bytes.
__declspec(noinline) void __cdecl initialize_track_reset_angular_scale_005a1ad0() {
    const auto numerator = network::tapi_frame_numerator_006e97dc;
    *reinterpret_cast<float*>(track_reset_scale_00e0b6bc) =
        numerator / *reinterpret_cast<const float*>(track_reset_range_006f6ee0);
}

// Original five-byte startup glue, not another recovered body.
__declspec(noinline) void __cdecl start_track_reset_linear_scale_005a1a60() {
    initialize_track_reset_linear_scale_005a1a70();
}
__declspec(noinline) void __cdecl start_track_reset_angular_scale_005a1ac0() {
    initialize_track_reset_angular_scale_005a1ad0();
}
}
