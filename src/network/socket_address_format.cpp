#include "socket_address.h"
#include "core/series_profiles.h"
#include <intrin.h>

namespace nr2003::network {

// Main 005C8410..005C84AC. Capture the output home after source reads and IPX formatting.
void __cdecl format_socket_address_005c8410(char*, const std::uint8_t*) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word source = homes[1];
    if (source != 0) {
        const Word family = *reinterpret_cast<const volatile Word*>(source);
        if (family == 0) {
            const Word network = *reinterpret_cast<const volatile Word*>(source + 4u);
            const Word port = *reinterpret_cast<const volatile std::uint16_t*>(source + 14u);
            const Word second = *reinterpret_cast<const volatile std::uint8_t*>(source + 6u);
            const Word third = *reinterpret_cast<const volatile std::uint8_t*>(source + 5u);
            const Word first = *reinterpret_cast<const volatile std::uint8_t*>(source + 7u);
            const Word output = homes[0];
            core::format_006c4f81(reinterpret_cast<char*>(output), ipv4_address_format_007538c4,
                                first, second, third, network & 0xFFu, port);
            return;
        }
        if (family == 1) {
            char network[16];
            char node[32];
            format_ipx_005c8320(network, node, reinterpret_cast<const std::uint8_t*>(source + 4u));
            const Word port = *reinterpret_cast<const volatile std::uint16_t*>(source + 14u);
            const Word output = homes[0];
            core::format_006c4f81(reinterpret_cast<char*>(output), ipx_address_format_007538d4,
                                network, node, port);
            return;
        }
    }
    const Word output = homes[0];
    *reinterpret_cast<volatile std::uint8_t*>(output) = 0;
}

}
