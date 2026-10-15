#include "discovery_timing_profiles.h"

namespace nr2003::network {

alignas(4) std::uint8_t discovery_send_profile_storage_00f5a22c[46]{};
alignas(4) std::uint8_t discovery_request_profile_storage_00f5a3b4[46]{};
const char discovery_send_description_00753c64[30] = "Broadcast frequency (seconds)";
const char discovery_send_key_00753c84[16] = "bcast_send_freq";
const char discovery_send_section_00753c94[15] = "Communications";
const char discovery_request_description_00753ca4[28] = "Request race list frequency";
const char discovery_request_key_00753cc0[24] = "bcast_listserv_req_freq";
const char discovery_request_section_00753cd8[15] = "Communications";

}
