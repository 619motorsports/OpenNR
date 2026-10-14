#include "rts_profile_locale_wrappers.h"

namespace nr::physics {

// rts.dll 0x1001bfc2, CRT strncnt.
std::uint32_t __cdecl rts_strncnt(const char* source, std::uint32_t count) {
    const char* cursor = source;
    auto remaining = count;
    while (remaining != 0 && *cursor != '\0') {
        ++cursor;
        --remaining;
    }
    // The original reads this byte even when count is zero or exhausted.
    const volatile char* finalByte = cursor;
    return *finalByte == '\0' ? static_cast<std::uint32_t>(cursor - source) : count;
}

}
