#pragma once
#include "../platform/msvc_alias.h"

#include "network/socket_startup.h"
#include <cstddef>
#include <cstdint>

namespace nr2003::server {

struct ServerSocketDefaults {
    network::NetworkPacketConfig packets[4];
    std::uint8_t force_modem;
    std::int32_t hostname_timeout;
    std::uint8_t ignore_receive;
    std::uint8_t ignore_send;
    std::uint8_t disable_icmp;
};
NR_ASSERT_LAYOUT_32((sizeof(ServerSocketDefaults) == 44), "");
NR_ASSERT_LAYOUT_32((offsetof(ServerSocketDefaults, force_modem) == 0x20 &&
              offsetof(ServerSocketDefaults, hostname_timeout) == 0x24 &&
              offsetof(ServerSocketDefaults, disable_icmp) == 0x2a), "");

struct ServerLaunchDefaults {
    std::uint32_t limits[6];
    std::uint8_t flags[4];
};
NR_ASSERT_LAYOUT_32((sizeof(ServerLaunchDefaults) == 28), "");

extern float discovery_send_frequency_00752bc4;
extern volatile std::uint32_t loopback_defaults_00752ef4[4];
extern std::uint32_t telemetry_masks_0074cb54[3];
extern volatile float tire_sound_state_0074ba6c[33];
extern ServerSocketDefaults socket_defaults_007521d4;
extern ServerLaunchDefaults server_launch_defaults_0074def0;

}
