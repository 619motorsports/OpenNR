#pragma once
#include <cstdint>

namespace nr2003::core {
// Undefined byte views. No storage owner is defined here.
extern std::uint8_t game_server_view_guard_00f9cd51;
extern std::uint8_t game_server_view_ready_00f9cd52;
extern std::uint8_t server_messages_enabled_00f9cd85[];
std::uint8_t __cdecl game_server_view_guard_0061d940();
std::uint8_t __cdecl game_server_view_ready_0061d950();
std::uint8_t __cdecl game_server_messages_enabled_00625db0();
}
