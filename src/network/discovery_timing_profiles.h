#pragma once
#include "../platform/msvc_alias.h"

#include "discovery_configuration.h"
#include "physics/coefficient_loader.h"

namespace nr2003::network {

alignas(4) extern std::uint8_t discovery_send_profile_storage_00f5a22c[46];
alignas(4) extern std::uint8_t discovery_request_profile_storage_00f5a3b4[46];
extern const char discovery_send_description_00753c64[30];
extern const char discovery_send_key_00753c84[16];
extern const char discovery_send_section_00753c94[15];
extern const char discovery_request_description_00753ca4[28];
extern const char discovery_request_key_00753cc0[24];
extern const char discovery_request_section_00753cd8[15];
NR_ASSERT_LAYOUT_32((sizeof(nr::physics::PhysicsFloatProfile) == sizeof(discovery_send_profile_storage_00f5a22c)), "");
NR_ASSERT_LAYOUT_32((sizeof(nr::physics::PhysicsFloatProfile) == sizeof(discovery_request_profile_storage_00f5a3b4)), "");

void __cdecl initialize_discovery_send_profile_005cc540();
void __cdecl destroy_discovery_send_profile_005cc5a0();
std::int32_t __cdecl register_discovery_send_profile_exit_005cc590();
std::int32_t __cdecl start_discovery_send_profile_005cc530();
void __cdecl initialize_discovery_request_profile_005cc5c0();
void __cdecl destroy_discovery_request_profile_005cc620();
std::int32_t __cdecl register_discovery_request_profile_exit_005cc610();
std::int32_t __cdecl start_discovery_request_profile_005cc5b0();

}
