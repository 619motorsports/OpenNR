#include "core/game_main.h"
#include "rts_timestamp_import.h"

namespace nr2003::core {

// Main 005CFCFC, six bytes. Retain the incoming RTS packet.
__declspec(naked) std::uint64_t __cdecl rdtsc_005cfcfc() { __asm jmp rdtsc }

}
