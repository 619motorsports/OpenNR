#include "sound_bank_pcm.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::menus {

std::uint8_t __cdecl sound_mmx_available_005cfea6() {
    return ::mmxOk();
}

}

namespace nr2003::server {

std::uint8_t __cdecl sound_mmx_available_005cf9b6() {
    return ::mmxOk();
}

}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
