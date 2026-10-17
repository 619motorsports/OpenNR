#include "game_server_view_queries.h"

#pragma runtime_checks("", off)
#pragma optimize("gt", on)
namespace nr2003::core {
// NR2003.exe 0061D940..0061D945.
std::uint8_t __cdecl game_server_view_guard_0061d940() {
    return *static_cast<const volatile std::uint8_t*>(&game_server_view_guard_00f9cd51);
}

// NR2003.exe 0061D950..0061D955.
std::uint8_t __cdecl game_server_view_ready_0061d950() {
    return *static_cast<const volatile std::uint8_t*>(&game_server_view_ready_00f9cd52);
}

// NR2003.exe 00625DB0..00625DB5.
std::uint8_t __cdecl game_server_messages_enabled_00625db0() {
    return *static_cast<const volatile std::uint8_t*>(server_messages_enabled_00f9cd85);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
