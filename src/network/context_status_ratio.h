#pragma once
#include <cstdint>

namespace nr2003::network {
long double __cdecl context_status_ratio_005c3320(std::uint8_t*);
}

namespace nr2003::server {
long double __cdecl context_status_ratio_005c2e30(const std::uint8_t*);
long double __cdecl context_latency_005c2de0(const std::uint8_t*);
}
