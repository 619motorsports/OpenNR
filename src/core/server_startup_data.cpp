#include "server_startup_data.h"
#include "game_server_track_initialize.h"

namespace nr2003::server {

float discovery_send_frequency_00752bc4 = 4.0f;
volatile std::uint32_t loopback_defaults_00752ef4[4]{1, 0x404, 1, 0x214};
std::uint32_t telemetry_masks_0074cb54[3]{1, 8, 0};
volatile float tire_sound_state_0074ba6c[33]{
    1.0f, 1.2f, 1.0f, 1.0f, 1.2f, 1.3f, 1.66f,
    50000.0f, 3.0f, 3.0f, 3.0f,
    20000.0f, 500000.0f, 500000.0f, 20000.0f,
    0.7f, 0.7f, 0.7f, 0.0f,
    4.0f, 2.0f, 2.0f, 1.0f,
    1.0f, 22.0f, 22.0f, 22.0f,
    1.0f, 0.1f, 0.1f, 0.5f, 6000.0f, 30000.0f
};
ServerSocketDefaults socket_defaults_007521d4{
    {{2, 0x304}, {2, 0x104}, {3, 0x74}, {3, 0x74}}, 1, 8, 1, 1, 1
};
ServerLaunchDefaults server_launch_defaults_0074def0{{4, 10, 40, 50, 10, 1}, {1, 1, 1, 1}};

std::uint8_t* __cdecl socket_profile_storage_007521d4() {
    return reinterpret_cast<std::uint8_t*>(&socket_defaults_007521d4);
}

std::uint32_t* __cdecl server_launch_limits_0074def0() {
    return server_launch_defaults_0074def0.limits;
}

extern std::uint8_t server_zero_state_00760000[0x84f000];
using TrackBankOrder = core::track_initial_detail::TrackBankOrder<server_zero_state_00760000, 0x008afcb0 - 0x00760000>;

// Server 00733368 selects from the 26 pointers at 00733300.
core::TrackInitialBankDirectory track_initial_banks_00733368{TrackBankOrder::records, TrackBankOrder::count, 0xffff};

// Fallback for setup_angle_word offsets past server.exe 006EC7E0..006ECD27 (setup_ratios).
// Valid angle and gear indices stay within setup_ratios; out-of-range offsets return 0 safely.
std::int32_t __cdecl read_setup_angle_image_word(std::uint32_t) {
    return 0;
}

}
