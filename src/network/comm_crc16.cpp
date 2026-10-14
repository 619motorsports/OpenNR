#include "comm_frame.h"

namespace nr2003::network {

std::uint16_t __cdecl crc16_005f7610(const std::uint8_t* bytes, std::uint32_t size, std::uint32_t seed) {
    auto crc = static_cast<std::uint16_t>(seed);
    while (size != 0) {
        crc = crc16_table_006f8b90[(crc & 0xFF) ^ *bytes++] ^ (crc >> 8);
        --size;
    }
    return crc;
}

}
