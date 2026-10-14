#pragma once

#include "tapi_setup_apis.h"

namespace nr2003::network {

extern std::uint8_t tapi_devices_ready_00f57598;
extern std::uint32_t tapi_accepted_devices_00f575a4;
extern std::uintptr_t tapi_negotiate_api_00f9dbc0;
extern std::uintptr_t tapi_device_caps_api_00f9db18;
extern const char tapi_negotiate_name_006ff02c[24];
extern const char tapi_device_caps_name_006fed30[15];
extern const char tapi_comm_class_007539d4[15];
std::int32_t __stdcall tapi_negotiate_version_006c127f(std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, void*, void*);
std::int32_t __stdcall tapi_get_device_caps_006c0694(std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, void*);
std::int32_t __cdecl enumerate_tapi_devices_005c87d0();
void __cdecl reset_tapi_devices_005c8850();
std::uint32_t __cdecl tapi_available_devices_005ca230();
std::int32_t __cdecl tapi_device_name_005ca250(std::uint32_t, void*);
std::int32_t __cdecl tapi_device_configuration_005ca290(std::uint32_t, void*);
std::int32_t __cdecl query_tapi_device_005c9340(std::uint32_t, std::uint8_t*);
void __cdecl tapi_supported_rates_005ca2d0(std::uint32_t*, const std::uint8_t*, const std::uint8_t*);
void __cdecl tapi_supported_flow_005ca380(std::uint32_t*, const std::uint8_t*, const std::uint8_t*);
void __cdecl tapi_supported_parity_005ca3e0(std::uint32_t*, const std::uint8_t*, const std::uint8_t*);
void __cdecl tapi_supported_stop_bits_005ca470(std::uint32_t*, const std::uint8_t*, const std::uint8_t*);
void __cdecl tapi_supported_flags_005ca4e0(std::uint32_t*, const std::uint8_t*);
void check_tapi_device_parameters();

}
