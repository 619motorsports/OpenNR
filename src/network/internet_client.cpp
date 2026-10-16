#include "internet_client_fields.h"
#include "socket_handshake.h"
#include "socket_service.h"

namespace nr2003::network {
// NR2003.exe 005C4CE0, 1098 bytes. Public cdecl copies require DF clear.
__declspec(noinline) int __cdecl create_socket_client_005c4ce0(SocketObject**, const std::uint8_t*) {
    struct Frame { std::uint32_t dont_route, debug; u_long nonblocking; std::int32_t index; } frame;
    static_assert(sizeof(Frame) == 16 && offsetof(Frame, index) == 12);
    struct Capture {
        SocketObject* object;
        SocketObject** output;
        std::uint8_t* configuration;
        std::uint8_t* data;
        std::uint8_t* header;
        std::uint8_t* address;
        std::uint32_t family, index, ras, frequency, count, bytes, value, port;
        std::uint16_t word;
        SOCKET socket;
    } volatile captured;
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov captured.output, eax
    }
    *captured.output = nullptr;
    if (network_started_005c7d20() == 0) return 0;
    __asm {
        mov eax, dword ptr [ebp + 0Ch]
        mov captured.configuration, eax
    }
    if (!find_socket_adapter_005c5130(&frame.index, captured.configuration)) return 0;
    captured.object = acquire_socket_object_005c6ca0();
    if (captured.object == nullptr) return 0;
    captured.data = client_field<std::uint8_t*>(captured.object, 8);
    client_field<std::uint32_t>(captured.object, 0) = 2;
    client_field<SocketDispatch*>(captured.object, 4) = &socket_dispatch_00753118;
    client_field<std::uint32_t>(captured.data, 8) = 0xFFFFFFFFu;
    client_field<std::uint8_t>(captured.data, 0xF4) = 1;
    captured.header = captured.data + 0xA4;
    client_field<std::uint8_t>(captured.data, 0xF5) = 0;
    client_field<std::uint8_t>(captured.data, 0xF6) = 0;
    client_field<std::uint32_t>(captured.data, 0xE8) = 0xFFFFFFFFu;
    set_packet_count_005c3670(captured.header, 0x11);
    captured.family = client_field<std::uint32_t>(captured.configuration, 0);
    captured.index = static_cast<std::uint32_t>(frame.index);
    captured.ras = 1;
    if (captured.family == 0) {
        captured.ras = client_field<std::uint32_t>(ipv4_records_00f48490, captured.index * 0x119 + 4);
    } else if (captured.family == 1) {
        captured.ras = client_field<std::uint32_t>(ipx_records_00f48b98, captured.index * 0x12B + 0xA);
    }
    captured.address = reinterpret_cast<std::uint8_t*>(packet_config_0075316c) + (captured.ras == 0 ? 0 : 0x10);
    captured.frequency = client_field<std::uint8_t>(captured.address, 8);
    captured.word = client_field<std::uint16_t>(captured.header, 0);
    client_field<std::uint16_t>(captured.header, 0) = static_cast<std::uint16_t>(
        captured.word ^ (((captured.frequency << 8) ^ captured.word) & 0xF00u));
    captured.word = client_field<std::uint16_t>(captured.data, 0xA6);
    captured.value = (captured.word & 0xF2F0u) ^ (captured.frequency & 0xFu);
    captured.count = client_field<std::uint32_t>(captured.address, 0);
    client_field<std::uint16_t>(captured.data, 0xA6) = static_cast<std::uint16_t>(captured.value | 0x200u);
    captured.bytes = client_field<std::uint32_t>(captured.address, 12);
    client_field<std::uint16_t>(captured.data, 0xA8) = static_cast<std::uint16_t>(captured.bytes);
    client_field<std::uint16_t>(captured.data, 0xAC) = static_cast<std::uint16_t>(captured.bytes);
    client_field<std::uint16_t>(captured.data, 0xB0) = 0x304;
    captured.word = client_field<std::uint16_t>(captured.header, 0);
    client_field<std::uint16_t>(captured.header, 0) = static_cast<std::uint16_t>(
        (captured.word & 0xFFFu) ^ (captured.count << 12));
    captured.word = client_field<std::uint16_t>(captured.data, 0xA6);
    captured.value = ((captured.count & 0xFu) << 4) ^ (captured.word & 0xF0Fu);
    captured.bytes = client_field<std::uint32_t>(captured.address, 4);
    __asm {
        mov eax, dword ptr [ebp + 0Ch]
        mov captured.configuration, eax
    }
    client_field<std::uint16_t>(captured.data, 0xA6) = static_cast<std::uint16_t>(captured.value | 0x2000u);
    client_field<std::uint16_t>(captured.data, 0xAA) = static_cast<std::uint16_t>(captured.bytes);
    client_field<std::uint16_t>(captured.data, 0xAE) = static_cast<std::uint16_t>(captured.bytes);
    client_field<std::uint16_t>(captured.data, 0xB2) = 0x304;
    __asm {
        mov edi, captured.data
        add edi, 10h
        mov esi, captured.configuration
        mov ecx, 25h
        rep movsd
    }
    set_socket_state_005c6b70(captured.object, 0);
    captured.data = client_field<std::uint8_t*>(captured.object, 8);
    captured.port = socket_port_token_005c6b30(captured.object);
    make_socket_address_005c6bb0(reinterpret_cast<sockaddr*>(captured.data + 0xB8),
        reinterpret_cast<SocketAddressEntry*>(captured.configuration), static_cast<u_short>(captured.port));
    captured.port = client_field<std::uint16_t>(captured.configuration, 0x1C);
    if (captured.port == 0) captured.port = socket_port_005c7ff0();
    make_socket_address_005c6bb0(reinterpret_cast<sockaddr*>(captured.data + 0xC8),
        reinterpret_cast<SocketAddressEntry*>(captured.configuration + 0xE), static_cast<u_short>(captured.port));
    captured.family = client_field<std::uint32_t>(captured.configuration, 0);
    client_field<std::uint32_t>(captured.data, 0xD8) = 0;
    __asm {
        mov eax, captured.family
        mov dword ptr [ebp + 0Ch], eax
    }
    client_field<std::uint32_t>(captured.data, 0xDC) = 0;
    client_field<std::uint32_t>(captured.data, 0xE0) = 0;
    client_field<std::uint32_t>(captured.data, 0xE4) = 0;
    if (captured.family == 0) {
        client_field<SOCKET>(captured.data, 8) = create_native_socket_006c378e(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (client_field<std::uint8_t>(&winsock2_00f542e0, 0) != 0)
            client_field<SOCKET>(captured.data, 12) = create_native_socket_006c378e(AF_INET, SOCK_RAW, IPPROTO_ICMP);
        else client_field<SOCKET>(captured.data, 12) = INVALID_SOCKET;
    } else if (captured.family == 1) {
        client_field<SOCKET>(captured.data, 8) = create_native_socket_006c378e(AF_IPX, SOCK_DGRAM, 1000);
        client_field<SOCKET>(captured.data, 12) = INVALID_SOCKET;
    } else {
        client_field<SOCKET>(captured.data, 8) = INVALID_SOCKET;
        client_field<SOCKET>(captured.data, 12) = INVALID_SOCKET;
    }
    if (client_field<SOCKET>(captured.data, 8) == INVALID_SOCKET) goto inactive;
    if (captured.family == 0 && client_field<std::uint8_t>(&winsock2_00f542e0, 0) != 0 &&
        client_field<SOCKET>(captured.data, 12) == INVALID_SOCKET) goto inactive;
    frame.dont_route = 1;
    if (captured.family != 1) {
        captured.data = client_field<std::uint8_t*>(captured.object, 8);
        if (set_native_socket_option_006c3788(client_field<SOCKET>(captured.data, 8), SOL_SOCKET, SO_DONTROUTE,
            reinterpret_cast<const char*>(&frame.dont_route), 4) != 0) goto close_sockets;
        if (client_field<std::uint8_t>(&winsock2_00f542e0, 0) != 0 &&
            set_native_socket_option_006c3788(client_field<SOCKET>(captured.data, 12), SOL_SOCKET, SO_DONTROUTE,
                reinterpret_cast<const char*>(&frame.dont_route), 4) != 0) goto close_sockets;
    }
    frame.debug = 1;
    captured.data = client_field<std::uint8_t*>(captured.object, 8);
    captured.socket = client_field<SOCKET>(captured.data, 8);
    if (set_native_socket_option_006c3788(captured.socket, SOL_SOCKET, SO_DEBUG,
        reinterpret_cast<const char*>(&frame.debug), 4) != 0) goto close_sockets;
    if (captured.family == 0 && client_field<std::uint8_t>(&winsock2_00f542e0, 0) != 0 &&
        set_native_socket_option_006c3788(client_field<SOCKET>(captured.data, 12), SOL_SOCKET, SO_DEBUG,
            reinterpret_cast<const char*>(&frame.debug), 4) != 0) goto close_sockets;
    captured.address = captured.data + 0xB8;
    if (bind_native_socket_006c3782(captured.socket, reinterpret_cast<sockaddr*>(captured.address), 16) != 0) goto close_sockets;
    __asm {
        mov eax, dword ptr [ebp + 0Ch]
        mov captured.family, eax
    }
    if (captured.family == 0 && client_field<std::uint8_t>(&winsock2_00f542e0, 0) != 0 &&
        bind_native_socket_006c3782(client_field<SOCKET>(captured.data, 12), reinterpret_cast<sockaddr*>(captured.address), 16) != 0)
        goto close_sockets;
    frame.nonblocking = 1;
    captured.data = client_field<std::uint8_t*>(captured.object, 8);
    if (ioctl_native_socket_006c377c(client_field<SOCKET>(captured.data, 8), FIONBIO, &frame.nonblocking) != 0) goto close_sockets;
    if (captured.family == 0 && client_field<std::uint8_t>(&winsock2_00f542e0, 0) != 0 &&
        ioctl_native_socket_006c377c(client_field<SOCKET>(captured.data, 12), FIONBIO, &frame.nonblocking) != 0) goto close_sockets;
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov captured.output, eax
    }
    *captured.output = captured.object;
    return 1;
close_sockets:
    close_native_socket_006c3776(client_field<SOCKET>(captured.data, 8));
    client_field<SOCKET>(captured.data, 8) = INVALID_SOCKET;
    captured.socket = client_field<SOCKET>(captured.data, 12);
    if (captured.socket != INVALID_SOCKET) {
        close_native_socket_006c3776(captured.socket);
        client_field<SOCKET>(captured.data, 12) = INVALID_SOCKET;
    }
inactive:
    client_field<std::uint8_t>(captured.data, 0xF4) = 0;
    return 0;
}
}
