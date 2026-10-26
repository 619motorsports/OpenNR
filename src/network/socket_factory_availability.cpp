#include "socket_factory.h"

namespace nr2003::network {

// Main 005C7D30..005C7D53 reads the address count only after both byte flags.
__declspec(noinline) int __cdecl ipv4_available_005c7d30() {
    return *static_cast<const volatile std::uint8_t*>(&network_started_00f542cc) != 0 &&
        *static_cast<const volatile std::uint8_t*>(&ipv4_ready_00f542cd) != 0 &&
        *static_cast<const volatile std::int32_t*>(&ipv4_count_00f542d0) > 0;
}

// Main 005C7E70..005C7E93 retains the corresponding IPX flag and signed count.
__declspec(noinline) int __cdecl ipx_available_005c7e70() {
    return *static_cast<const volatile std::uint8_t*>(&network_started_00f542cc) != 0 &&
        *static_cast<const volatile std::uint8_t*>(&ipx_ready_00f542d4) != 0 &&
        *static_cast<const volatile std::int32_t*>(&ipx_count_00f542d8) > 0;
}

}
