#include "tapi_devices.h"

namespace nr2003::network {

std::uint8_t tapi_devices_ready_00f57598{};
std::uint32_t tapi_accepted_devices_00f575a4{};
std::uintptr_t tapi_negotiate_api_00f9dbc0{};
std::uintptr_t tapi_device_caps_api_00f9db18{};
const char tapi_negotiate_name_006ff02c[24] = "lineNegotiateAPIVersion";
const char tapi_device_caps_name_006fed30[15] = "lineGetDevCaps";
const char tapi_comm_class_007539d4[15] = "comm/datamodem";

}
