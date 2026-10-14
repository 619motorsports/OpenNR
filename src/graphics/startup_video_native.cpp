#include "startup_video.h"

namespace nr2003::graphics {

// NR2003.exe original six-byte RTS jumps, not additional recovered bodies.
__declspec(naked) bool __cdecl startup_cd_present_005cfe94() { __asm jmp dword ptr [fileCdromPresent] }
__declspec(naked) const char* __cdecl startup_cd_home_005cfe8e() { __asm jmp dword ptr [fileGetCdromHomeDir] }

}
