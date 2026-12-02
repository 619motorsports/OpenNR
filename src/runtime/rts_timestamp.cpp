#include "rts_timestamp.h"
#include <intrin.h>
#include <windows.h>

// RTS 10012F00 returns the processor timestamp counter.
extern "C" std::uint64_t __cdecl rts_timestamp_10012f00() {
  return __rdtsc();
}

// RTS 10012F20 and 10012F30 use the two native Sleep intervals.
void __cdecl rts_yield_to_equals_10012f20() { Sleep(0); }
void __cdecl rts_yield_to_all_10012f30() { Sleep(1); }
