#pragma once

#include <cstdint>

namespace nr2003 {
namespace network {

std::uint32_t crc32_005f75c0(const std::uint8_t* bytes, std::uint32_t length,
                           std::uint32_t seed);
void check_crc32();

}
}
