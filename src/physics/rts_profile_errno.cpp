#include "rts_profile_selector.h"

namespace nr::physics {

// rts.dll 0x1001a9a4, CRT errno address.
std::int32_t* __cdecl rts_errno() {
    return static_cast<std::int32_t*>(rts_getptd()) + 2;
}

}
