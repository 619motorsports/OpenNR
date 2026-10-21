#include "session_ready.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::core {

// NR2003.exe 0043F840..0043F845.
__declspec(noinline) std::uint8_t __cdecl session_ready_0043f840() {
    return session_ready_00894e26[0];
}
}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
