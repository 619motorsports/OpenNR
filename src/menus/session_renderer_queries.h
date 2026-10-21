#pragma once

#include <cstdint>

namespace nr2003::menus {
std::int32_t __cdecl query_renderer_c8_005d3510();
std::int32_t __cdecl query_renderer_cc_005d3520();
std::int32_t __cdecl query_renderer_d0_005d3530();
std::uint8_t __cdecl query_renderer_d4_005d3540();
std::uint8_t __cdecl query_renderer_d8_005d3550();
std::int32_t __cdecl query_renderer_dc_005d3560();
// The emitted body preserves the provider's unrounded x87 ST0 without a spill.
double __cdecl query_renderer_190_005d4fa0();
}
