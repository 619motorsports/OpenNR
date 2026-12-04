#include "socket_address.h"
#include "internet_client_fields.h"
#include <intrin.h>

namespace nr2003::network {
// Main 005C84B0, 114 bytes. Output capture follows the first conversion call.
void __cdecl decode_socket_address_005c84b0(std::uint8_t*, const sockaddr*) {
    using Word = std::uint32_t;
    using Half = std::uint16_t;
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto address = home[1];
    if (address == 0)
        return;
    auto* const source = reinterpret_cast<void*>(address);
    const auto family = client_field<Half>(source, 0);
    if (family == 2) {
        const auto port = host_native_short_006c37be(client_field<Half>(source, 2));
        const auto output = home[0];
        const auto network = client_field<Word>(source, 4);
        auto* const destination = reinterpret_cast<void*>(output);
        client_field<Half>(destination, 0xe) = port;
        client_field<Word>(destination, 0) = 0;
        const auto host = host_native_long_006c37c4(network);
        client_field<Word>(destination, 4) = host;
    } else if (family == 6) {
        const auto port = host_native_short_006c37be(client_field<Half>(source, 0xc));
        const auto output = home[0];
        auto* const destination = reinterpret_cast<void*>(output);
        client_field<Half>(destination, 0xe) = port;
        const auto network = client_field<Word>(source, 2);
        const auto node = client_field<Word>(source, 6);
        client_field<Word>(destination, 0) = 1;
        client_field<Word>(destination, 4) = network;
        const auto tail = client_field<Half>(source, 0xa);
        client_field<Word>(destination, 8) = node;
        client_field<Half>(destination, 0xc) = tail;
    }
}
}
