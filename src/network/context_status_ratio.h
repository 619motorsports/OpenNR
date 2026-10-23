#pragma once
#include <cstdint>

namespace nr2003::network {
// Main005C3320/129B. Returns an extended value in x87ST(0).
void __cdecl context_status_ratio_005c3320(std::uint8_t*);
}
