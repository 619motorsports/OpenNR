#include "core/game_main.h"
#include "rts_timestamp_import.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::core {
// NR2003.exe 005CFCFC..005CFD01. Main-only import boundary.
std::uint64_t __cdecl rdtsc_005cfcfc() { return ::rdtsc(); }
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
