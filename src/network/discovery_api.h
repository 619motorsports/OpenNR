#pragma once

#include <cstdint>

namespace nr2003::network {

std::uint32_t __cdecl set_discovery_payload_005cd240(const void*, std::uint32_t);
std::uint32_t __cdecl queue_discovery_request_005cd2c0(const void*, const void*, std::uint32_t);
std::uint8_t __cdecl read_discovery_response_005cd370(void*, std::int32_t*, void*, void*, std::int32_t);

}
