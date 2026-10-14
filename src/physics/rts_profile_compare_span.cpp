#include "rts_profile_selector.h"

namespace nr::physics {

// rts.dll 0x10016900, CRT strncmp.
std::int32_t __cdecl rts_strncmp(const char* first, const char* second, std::uint32_t count) {
    std::uint32_t length = 0;
    while (length < count) {
        if (first[length++] == '\0') break;
    }
    for (std::uint32_t index = 0; index < length; ++index) {
        const auto left = static_cast<unsigned char>(first[index]);
        const auto right = static_cast<unsigned char>(second[index]);
        if (left != right) return left < right ? -1 : 1;
    }
    return 0;
}

}
