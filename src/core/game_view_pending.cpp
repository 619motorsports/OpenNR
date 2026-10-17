#include "game_view_pending.h"

#pragma runtime_checks("", off)
#pragma optimize("gt", on)
namespace nr2003::core {
// NR2003.exe 00624770..00624775. The storage owner remains unresolved.
std::uint8_t __cdecl game_server_view_pending_00624770() {
    return *static_cast<const volatile std::uint8_t*>(&game_view_pending_00f9cd7d);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
