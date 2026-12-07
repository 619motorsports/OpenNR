#include "../platform/ptr32.h"
#include "socket_handshake.h"
#include <intrin.h>

namespace nr2003::network {

// Main 005C70B0..005C732E. Socket options reuse the original argument home.
int __cdecl advance_socket_handshake_005c70b0(SocketObject*) {
    using Word = std::uint32_t;
    auto* const home = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word index = reinterpret_cast<const volatile Word&>(current_socket_index_00f48b94);
    const Word pool = nr::platform::ptr_to_u32(socket_data_storage_00f48eb8);
    Word cursor = pool + 0xE8u;
    Word active = 0;
    do {
        if (*reinterpret_cast<const volatile std::uint8_t*>(cursor + 12u) != 0 &&
            *reinterpret_cast<const volatile Word*>(cursor) == index) ++active;
        cursor += 0x42Fu;
    } while (static_cast<std::int32_t>(cursor) < static_cast<std::int32_t>(pool + 0xB09Eu));

    const Word object = *home;
    Word data = *reinterpret_cast<const volatile Word*>(object + 8u);
    const Word record = data + index * 18u;
    const Word limit = *reinterpret_cast<const volatile Word*>(record + 0x14u);
    if (static_cast<std::int32_t>(active) >= static_cast<std::int32_t>(limit)) {
        queue_socket_handshake_005c7330();
        return 0;
    }
    Word family = *reinterpret_cast<const volatile std::uint16_t*>(&socket_received_address_00f48b80);
    *reinterpret_cast<volatile Word*>(data + 8u) = 0xFFFFFFFFu;
    const auto native_short = reinterpret_cast<u_short (WSAAPI*)(Word)>(&network_native_short_006c37ca);
    if (family == 2) {
        const Word socket = create_native_socket_006c378e(2, 2, 17);
        *reinterpret_cast<volatile Word*>(data + 8u) = socket;
        if (reinterpret_cast<const volatile std::uint8_t&>(winsock2_00f542e0) != 0) {
            const Word second = create_native_socket_006c378e(2, 3, 1);
            *reinterpret_cast<volatile Word*>(data + 12u) = second;
        } else {
            *reinterpret_cast<volatile Word*>(data + 12u) = 0xFFFFFFFFu;
        }
        *reinterpret_cast<volatile std::uint16_t*>(data + 0xB8u) = 2;
        const Word token = socket_port_token_005c6b30(reinterpret_cast<SocketObject*>(object));
        const Word port = native_short(token);
        *reinterpret_cast<volatile std::uint16_t*>(data + 0xBAu) = static_cast<std::uint16_t>(port);
        const Word address = *reinterpret_cast<const volatile Word*>(record + 0x1Cu);
        const Word network = network_native_long_006c37d6(address);
        *reinterpret_cast<volatile Word*>(data + 0xBCu) = network;
        family = *reinterpret_cast<const volatile std::uint16_t*>(&socket_received_address_00f48b80);
    } else if (family == 6) {
        const Word socket = create_native_socket_006c378e(6, 2, 1000);
        *reinterpret_cast<volatile Word*>(data + 8u) = socket;
        *reinterpret_cast<volatile Word*>(data + 12u) = 0xFFFFFFFFu;
        *reinterpret_cast<volatile std::uint16_t*>(data + 0xB8u) = 6;
        *reinterpret_cast<volatile Word*>(data + 0xBAu) = *reinterpret_cast<const volatile Word*>(record + 0x1Cu);
        *reinterpret_cast<volatile Word*>(data + 0xBEu) = *reinterpret_cast<const volatile Word*>(record + 0x20u);
        *reinterpret_cast<volatile std::uint16_t*>(data + 0xC2u) = *reinterpret_cast<const volatile std::uint16_t*>(record + 0x24u);
        const Word token = socket_port_token_005c6b30(reinterpret_cast<SocketObject*>(object));
        const Word port = native_short(token);
        *reinterpret_cast<volatile std::uint16_t*>(data + 0xC4u) = static_cast<std::uint16_t>(port);
        family = *reinterpret_cast<const volatile std::uint16_t*>(&socket_received_address_00f48b80);
    } else {
        *reinterpret_cast<volatile Word*>(data + 8u) = 0xFFFFFFFFu;
        *reinterpret_cast<volatile Word*>(data + 12u) = 0xFFFFFFFFu;
    }
    data = *reinterpret_cast<const volatile Word*>(object + 8u);
    if (*reinterpret_cast<const volatile Word*>(data + 8u) == 0xFFFFFFFFu) return 0;
    if (family == 2 && reinterpret_cast<const volatile std::uint8_t&>(winsock2_00f542e0) != 0 &&
        *reinterpret_cast<const volatile Word*>(data + 12u) == 0xFFFFFFFFu) return 0;

    *home = 1;
    if (family != 6) {
        const SOCKET socket = *reinterpret_cast<const volatile Word*>(data + 8u);
        if (set_native_socket_option_006c3788(socket, 0xFFFF, 16,
                reinterpret_cast<const char*>(const_cast<Word*>(home)), 4) != 0) goto close_sockets;
        if (reinterpret_cast<const volatile std::uint8_t&>(winsock2_00f542e0) != 0) {
            const SOCKET second = *reinterpret_cast<const volatile Word*>(data + 12u);
            if (set_native_socket_option_006c3788(second, 0xFFFF, 16,
                    reinterpret_cast<const char*>(const_cast<Word*>(home)), 4) != 0) goto close_sockets;
        }
    }
    {
        const SOCKET socket = *reinterpret_cast<const volatile Word*>(data + 8u);
        const Word address = data + 0xB8u;
        if (bind_native_socket_006c3782(socket, reinterpret_cast<const sockaddr*>(address), 16) != 0) goto close_sockets;
        const Word current_family = *reinterpret_cast<const volatile std::uint16_t*>(&socket_received_address_00f48b80);
        if (current_family == 2 && reinterpret_cast<const volatile std::uint8_t&>(winsock2_00f542e0) != 0) {
            const SOCKET second = *reinterpret_cast<const volatile Word*>(data + 12u);
            if (bind_native_socket_006c3782(second, reinterpret_cast<const sockaddr*>(address), 16) != 0) goto close_sockets;
        }
        u_long nonblocking = 1;
        const SOCKET first = *reinterpret_cast<const volatile Word*>(data + 8u);
        if (ioctl_native_socket_006c377c(first, static_cast<long>(0x8004667E), &nonblocking) != 0) goto close_sockets;
        const Word latest_family = *reinterpret_cast<const volatile std::uint16_t*>(&socket_received_address_00f48b80);
        if (latest_family == 2 && reinterpret_cast<const volatile std::uint8_t&>(winsock2_00f542e0) != 0) {
            const SOCKET second = *reinterpret_cast<const volatile Word*>(data + 12u);
            if (ioctl_native_socket_006c377c(second, static_cast<long>(0x8004667E), &nonblocking) != 0) goto close_sockets;
        }
        const Word size = reinterpret_cast<const volatile Word&>(socket_received_address_size_00f48b90);
        Word input = nr::platform::ptr_to_u32(&socket_received_address_00f48b80);
        Word output = data + 0xC8u;
        for (Word count = size >> 2; count != 0; --count) {
            *reinterpret_cast<volatile Word*>(output) = *reinterpret_cast<const volatile Word*>(input);
            input += 4u;
            output += 4u;
        }
        const Word selected = reinterpret_cast<const volatile Word&>(current_socket_index_00f48b94);
        for (Word count = size & 3u; count != 0; --count) {
            *reinterpret_cast<volatile std::uint8_t*>(output) = *reinterpret_cast<const volatile std::uint8_t*>(input);
            ++input;
            ++output;
        }
        *reinterpret_cast<volatile Word*>(data + 0xE8u) = selected;
        return 1;
    }
close_sockets:
    const SOCKET first = *reinterpret_cast<const volatile Word*>(data + 8u);
    close_native_socket_006c3776(first);
    *reinterpret_cast<volatile Word*>(data + 8u) = 0xFFFFFFFFu;
    const SOCKET second = *reinterpret_cast<const volatile Word*>(data + 12u);
    if (second != 0xFFFFFFFFu) {
        close_native_socket_006c3776(second);
        *reinterpret_cast<volatile Word*>(data + 12u) = 0xFFFFFFFFu;
    }
    return 0;
}

}
