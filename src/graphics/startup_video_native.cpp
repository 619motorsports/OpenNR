#include "startup_video.h"

namespace nr2003::graphics {

// Main 005CFE94 and 005CFE8E forward to RTS.
bool __cdecl startup_cd_present_005cfe94() { return ::fileCdromPresent(); }
const char* __cdecl startup_cd_home_005cfe8e() { return ::fileGetCdromHomeDir(); }

}
