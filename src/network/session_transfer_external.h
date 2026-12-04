#pragma once

#include <cstdint>

namespace nr2003::network {

std::uint32_t __cdecl submit_external_transfer_005c3760(std::uint8_t*, std::uint32_t,
    std::uint32_t, const void*, std::uint32_t);
std::uint8_t __cdecl external_transfer_available_005c3870(std::uint8_t*, std::uint32_t);

}
