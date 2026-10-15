#include "discovery_configuration.h"

namespace nr2003::network {

char discovery_target_text_00f5bb58[128]{};
std::uint32_t discovery_port_override_00f5bbd8{};
std::uint16_t discovery_target_port_00f5bbe0{};
float discovery_request_frequency_00f5bb50{};
float discovery_send_frequency_00753b5c = 4.0f;
float discovery_request_interval_00753b58 = 10.0f;
const float discovery_minimum_interval_006e9804 = 4.0f;
alignas(4) nr2003::core::SeriesIntegerProfile discovery_port_profile_00f5a384{};
const char discovery_port_description_00753c20[31] = "list server port (0 = default)";
const char discovery_port_key_00753c40[20] = "bcast_listserv_port";
const char discovery_port_section_00753c54[15] = "Communications";

}
