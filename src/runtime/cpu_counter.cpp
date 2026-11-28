#include "core/game_main.h"
#include "rts_timestamp_import.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {

// 005CF80C forwards to the same named RTS import as Main.
std::uint64_t __cdecl rdtsc_005cf80c() { return ::rdtsc(); }

}
#else
namespace nr2003::core {

// NR2003.exe 005CFCFC..005CFD01. Preserve the RTS import jump.
std::uint64_t __cdecl rdtsc_005cfcfc() { return ::rdtsc(); }

}
#endif
#pragma optimize("", on)
#pragma runtime_checks("", restore)
