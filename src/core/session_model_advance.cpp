#include "game_server_session_step.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::core {
// NR2003.exe 005A1910..005A1916. Unsigned arithmetic retains DWORD wraparound.
void __thiscall ServerStepModel::advance_005a1910() {
    ++*reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(this) + 0x5B6);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
