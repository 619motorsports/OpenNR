#include "game_server_track_reset_startup.h"

namespace nr2003::core {
// Main 006F6EDC, 4 readonly bytes.
alignas(4) const std::uint8_t track_reset_range_006f6edc[4]={0x00,0x00,0x96,0x43};
// Main 006F6EE0, 4 readonly bytes.
alignas(4) const std::uint8_t track_reset_range_006f6ee0[4]={0xdb,0x0f,0x49,0x40};
}
