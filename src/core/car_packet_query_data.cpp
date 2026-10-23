#include "car_packet_queries.h"
#include "game_server_track_reset_providers.h"
#include "graphics/main_model_render_update.h"

namespace nr2003::network {
// Main 006ECFF8, 4 readonly bytes.
alignas(4) const std::uint8_t model_render_constant_006ecff8[4]={0x00,0x00,0x96,0x43};
// Main 006F51F4, 4 readonly bytes.
alignas(4) const std::uint8_t model_render_constant_006f51f4[4]={0x00,0x00,0xfa,0x46};
}
namespace nr2003::core {
// Main 006EF6C8, 8 readonly bytes.
alignas(8) const std::uint32_t car_query_tenth_006ef6c8[2]={0x9999999au,0x3fb99999u};
// Main 006EF7F8, 8 readonly bytes.
alignas(8) const std::uint32_t car_query_angle_006ef7f8[2]={0x66666666u,0x3fd66666u};
// Main 006F5A54, 4 readonly bytes.
alignas(4) const std::uint32_t car_query_rate_scale_006f5a54={0x4118c9ebu};
// Main 006F6F10, 4 readonly bytes.
alignas(4) const std::uint32_t car_query_ratio_scale_006f6f10={0x3dd67344u};
// Main 006F49DC, 4 readonly bytes.
alignas(4) const std::uint8_t track_reset_literal_006f49dc[4]={0x9a,0x99,0x59,0x3f};
// Main 006F6F0C, 4 readonly bytes.
alignas(4) const std::uint8_t track_reset_literal_006f6f0c[4]={0x8f,0xc2,0x95,0x3f};
}
