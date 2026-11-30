#pragma once
#include <cstdint>

namespace nr2003::network {
std::uint32_t __cdecl recorded_tick_005aa6a0();
void __cdecl set_recorded_selection_005aa6f0(std::uint32_t);
void __cdecl set_recorded_row_005aa720(std::uint32_t);
void __cdecl set_recorded_time_005aa750(double);
void __cdecl set_recorded_session_005aa770(std::uint32_t);
void __cdecl set_recorded_class_005aa780(std::uint32_t);
}

namespace nr2003::server {
std::uint32_t __cdecl recorded_tick_005aa1b0();
}
