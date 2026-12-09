#pragma once
#include "../platform/msvc_alias.h"

#include "discovery_startup.h"
#include "tapi_static_startup.h"

namespace nr2003::network {

extern char discovery_target_text_00f5bb58[128];
extern std::uint32_t discovery_port_override_00f5bbd8;
extern std::uint16_t discovery_target_port_00f5bbe0;
extern float discovery_request_frequency_00f5bb50;
extern float discovery_send_frequency_00753b5c;
extern float discovery_request_interval_00753b58;
extern const float discovery_minimum_interval_006e9804;
NR_ALIGNAS_32(4) extern nr2003::core::SeriesIntegerProfile discovery_port_profile_00f5a384;
extern const char discovery_port_description_00753c20[31];
extern const char discovery_port_key_00753c40[20];
extern const char discovery_port_section_00753c54[15];

std::int32_t __cdecl resolve_discovery_host_005c8120(std::uint32_t*, const char*);
void __cdecl initialize_discovery_port_profile_005cc4c0();
void __cdecl destroy_discovery_port_profile_005cc520();
std::int32_t __cdecl register_discovery_port_profile_exit_005cc510();
std::int32_t __cdecl start_discovery_port_profile_005cc4b0();
bool check_discovery_configuration();

}
