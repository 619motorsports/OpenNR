#include "session_profile.h"

__declspec(dllimport) unsigned long __cdecl memTotalPhysical();

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::core {
// Main 005CFD6E..005CFD73 keeps the RTS import separate.
std::uint32_t __cdecl session_total_physical_005cfd6e() {
    return ::memTotalPhysical();
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
