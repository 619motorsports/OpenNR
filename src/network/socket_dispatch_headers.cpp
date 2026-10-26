#include "socket_factory.h"
#include <intrin.h>

namespace nr2003::network {

// Main 005C54E0..005C5507. Each output store precedes the next input read.
void __cdecl write_socket_header_005c54e0(SocketObject*, std::uint8_t*) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word object = homes[0];
    const Word output = homes[1];
    const Word source = *reinterpret_cast<const volatile Word*>(object + 8u) + 0xA4u;
    *reinterpret_cast<volatile Word*>(output) = *reinterpret_cast<const volatile Word*>(source);
    *reinterpret_cast<volatile Word*>(output + 4u) = *reinterpret_cast<const volatile Word*>(source + 4u);
    *reinterpret_cast<volatile Word*>(output + 8u) = *reinterpret_cast<const volatile Word*>(source + 8u);
    *reinterpret_cast<volatile Word*>(output + 12u) = *reinterpret_cast<const volatile Word*>(source + 12u);
}

// Main 005C5510..005C559F. The first update can change the later packet and limit reads.
void __cdecl read_socket_header_005c5510(SocketObject*, std::uint8_t*) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word object = homes[0];
    const Word packet = homes[1];
    const Word data = *reinterpret_cast<const volatile Word*>(object + 8u);
    const Word header = *reinterpret_cast<const volatile std::uint16_t*>(packet + 2u);
    const Word interval = (header >> 4) & 0xFu;
    const Word current_interval = *reinterpret_cast<const volatile std::uint8_t*>(data + 0xA5u) & 0xFu;
    if (interval != current_interval) {
        const Word minimum = *reinterpret_cast<const volatile std::uint8_t*>(data + 0xA7u) & 0xFu;
        if (interval >= minimum) {
            const Word previous = *reinterpret_cast<const volatile std::uint16_t*>(data + 0xA4u);
            const Word replacement = (((header << 4) ^ previous) & 0xF00u) ^ previous;
            *reinterpret_cast<volatile std::uint16_t*>(data + 0xA4u) = static_cast<std::uint16_t>(replacement);
        }
    }
    const Word capacity = *reinterpret_cast<const volatile std::uint16_t*>(packet + 10u);
    const volatile Word capacity_word = *reinterpret_cast<const volatile Word*>(data + 0xA8u);
    const Word current_capacity = capacity_word & 0xFFFFu;
    if (capacity != current_capacity) {
        const volatile Word maximum_word = *reinterpret_cast<const volatile Word*>(data + 0xB0u);
        const Word maximum = maximum_word & 0xFFFFu;
        if (capacity <= maximum) {
            *reinterpret_cast<volatile std::uint16_t*>(data + 0xA8u) = static_cast<std::uint16_t>(capacity);
        }
    }
}

}
