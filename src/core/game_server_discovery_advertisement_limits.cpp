#include "game_server_discovery_advertisement.h"
#include "series_profiles.h"

#include <cstddef>

namespace nr2003::core {

void __cdecl format_server_discovery_limits_00546ea0(
    char* output, int, const std::uint8_t* first, const std::uint8_t* second,
    std::uint32_t limit) {
    // Main 00546EA0 formats four byte pairs and the low limit byte.
    for (std::size_t index = 0; index != 4; ++index) {
        format_006c4f81(
            output + index * 4,
            advertisement_format_0074c8d4,
            static_cast<unsigned int>(first[index]),
            static_cast<unsigned int>(second[index]));
    }
    format_006c4f81(
        output + 16,
        advertisement_format_0074c8e0,
        static_cast<unsigned int>(limit & 0xffu));
}

}
