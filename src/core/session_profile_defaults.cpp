#include "game_session_lifecycle.h"
#include "runtime/rts.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::core {
// Main 005CFDB0..005CFDB5 retains the ProfileManager::SetDefaults import.
std::int32_t __cdecl reset_session_profile_defaults_005cfdb0() {
    return static_cast<std::int32_t>(ProfileManager::SetDefaults());
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
