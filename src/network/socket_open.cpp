#include "socket_service.h"
#include "socket_handshake.h"

#include <cstring>

namespace nr2003 {
namespace network {

int __cdecl open_socket_list_005c6d40(SocketAddressList* addresses) {
    std::int32_t index = 0;
    for (; index < addresses->count; ++index) {
        if (open_socket_005c6dd0(&sockets_00f48b60[index], &addresses->entries[index]) == 0) {
            break;
        }
    }
    if (index == addresses->count) {
        socket_count_00f48b58 = index;
        return 1;
    }
    while (--index >= 0) {
        close_socket_005c6f20(sockets_00f48b60[index]);
        sockets_00f48b60[index] = INVALID_SOCKET;
    }
    socket_count_00f48b58 = 0;
    return 0;
}

// NR2003.exe 005C6DD0, 226 bytes. The actual address word becomes the option DWORD.
__declspec(noinline) int __cdecl open_socket_005c6dd0(SOCKET*, SocketAddressEntry*) {
    struct Frame { u_long nonblocking; sockaddr address; } frame;
    static_assert(sizeof(Frame) == 20 && offsetof(Frame, address) == 4);
    struct Capture {
        SocketAddressEntry* address;
        SOCKET* output;
        SOCKET handle;
        std::int32_t family;
        std::uint16_t port;
        const char* option;
    } volatile captured;
    __asm {
        mov eax, dword ptr [ebp + 0Ch]
        mov captured.address, eax
    }
    captured.family = *reinterpret_cast<volatile std::int32_t*>(captured.address);
    if (captured.family == 0) captured.handle = create_native_socket_006c378e(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    else if (captured.family == 1) captured.handle = create_native_socket_006c378e(AF_IPX, SOCK_DGRAM, 1000);
    else {
        __asm {
            mov eax, dword ptr [ebp + 8]
            mov captured.output, eax
        }
        *captured.output = INVALID_SOCKET;
        return 0;
    }
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov captured.output, eax
    }
    *captured.output = captured.handle;
    if (captured.handle == INVALID_SOCKET) return 0;
    __asm {
        mov dword ptr [ebp + 0Ch], 1
        lea eax, [ebp + 0Ch]
        mov captured.option, eax
    }
    if (captured.family != 1 && set_native_socket_option_006c3788(captured.handle, SOL_SOCKET,
        SO_DONTROUTE, captured.option, 4) != 0) goto close_handle;
    captured.port = socket_port_005c7ff0();
    make_socket_address_005c6bb0(&frame.address, captured.address, captured.port);
    if (bind_native_socket_006c3782(captured.handle, &frame.address, 16) != 0) goto close_handle;
    frame.nonblocking = 1;
    if (ioctl_native_socket_006c377c(captured.handle, FIONBIO, &frame.nonblocking) != 0) goto close_handle;
    return 1;
close_handle:
    close_native_socket_006c3776(captured.handle);
    *captured.output = INVALID_SOCKET;
    return 0;
}

void __cdecl close_socket_list_005c6ed0(SocketAddressList*) {
    for (std::int32_t index = 0; index < socket_count_00f48b58; ++index) {
        close_socket_005c6f20(sockets_00f48b60[index]);
        sockets_00f48b60[index] = INVALID_SOCKET;
    }
    socket_count_00f48b58 = 0;
}

void __cdecl close_socket_005c6f20(SOCKET socket) {
    closesocket(socket);
}

// NR2003.exe 005C6BB0, 105 bytes. Preserve overlap and actual port-word timing.
__declspec(noinline) void __cdecl make_socket_address_005c6bb0(sockaddr*, SocketAddressEntry*, u_short) {
    struct Capture {
        std::uint8_t* input;
        std::uint8_t* output;
        std::uint32_t family, value, port;
        std::uint16_t word;
    } volatile captured;
    __asm {
        mov eax, dword ptr [ebp + 0Ch]
        mov captured.input, eax
    }
    captured.family = *reinterpret_cast<volatile std::uint32_t*>(captured.input);
    if (captured.family == 0) {
        __asm {
            mov eax, dword ptr [ebp + 8]
            mov captured.output, eax
            mov eax, dword ptr [ebp + 10h]
            mov captured.port, eax
        }
        *reinterpret_cast<volatile std::uint16_t*>(captured.output) = AF_INET;
        captured.word = htons(static_cast<u_short>(captured.port));
        captured.value = *reinterpret_cast<volatile std::uint32_t*>(captured.input + 4);
        *reinterpret_cast<volatile std::uint16_t*>(captured.output + 2) = captured.word;
        captured.value = htonl(captured.value);
        *reinterpret_cast<volatile std::uint32_t*>(captured.output + 4) = captured.value;
    } else if (captured.family == 1) {
        __asm {
            mov eax, dword ptr [ebp + 8]
            mov captured.output, eax
        }
        captured.value = *reinterpret_cast<volatile std::uint32_t*>(captured.input + 4);
        *reinterpret_cast<volatile std::uint32_t*>(captured.output + 2) = captured.value;
        captured.value = *reinterpret_cast<volatile std::uint32_t*>(captured.input + 8);
        *reinterpret_cast<volatile std::uint16_t*>(captured.output) = AF_IPX;
        *reinterpret_cast<volatile std::uint32_t*>(captured.output + 6) = captured.value;
        captured.word = *reinterpret_cast<volatile std::uint16_t*>(captured.input + 12);
        *reinterpret_cast<volatile std::uint16_t*>(captured.output + 10) = captured.word;
        __asm {
            mov eax, dword ptr [ebp + 10h]
            mov captured.port, eax
        }
        captured.word = htons(static_cast<u_short>(captured.port));
        *reinterpret_cast<volatile std::uint16_t*>(captured.output + 12) = captured.word;
    }
}

}
}
