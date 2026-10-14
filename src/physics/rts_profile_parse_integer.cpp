#include "rts_profile_selector.h"

namespace nr::physics {

// rts.dll 0x10021a31, CRT strtol.
std::int32_t __cdecl rts_strtol(const char* text, char** end, std::int32_t base) {
    return rts_strtoxl(text, end, base, 0);
}

}
