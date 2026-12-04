#include "socket_lifecycle.h"
#include <intrin.h>

namespace nr2003::network {
// Main 005C5680..005C56EF. Reload the detail pointer after the state callback.
__declspec(noinline) void __cdecl close_socket_object_005c5680(SocketObject*) {
    using Word = std::uint32_t;
    const auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word object = home[0];
    const Word data = *reinterpret_cast<const volatile Word*>(object + 8u);
    const Word socket = *reinterpret_cast<const volatile Word*>(data + 8u);
    if (socket == 0xffffffffu) {
        set_socket_state_005c6b70(reinterpret_cast<SocketObject*>(object), 0);
        return;
    }
    const auto status = close_native_socket_006c3776(socket);
    set_socket_state_005c6b70(reinterpret_cast<SocketObject*>(object), status == -1 ? 4 : 0);
    const Word current = *reinterpret_cast<const volatile Word*>(object + 8u);
    *reinterpret_cast<volatile Word*>(current + 8u) = 0xffffffffu;
    *reinterpret_cast<volatile Word*>(current + 0xe8u) = 0xffffffffu;
    const auto mode = *reinterpret_cast<const volatile std::uint8_t*>(current + 0xf5u);
    if (mode == 0 || *static_cast<const volatile std::uint8_t*>(&connection_log_flag_00f45ed9) != 0)
        report_socket_005c2ff0(reinterpret_cast<SocketObject*>(object), 0x40a, nullptr);
}

// Main 005C56F0..005C5748. Keep the captured detail pointer across both callbacks.
__declspec(noinline) void __cdecl force_close_socket_005c56f0(SocketObject*) {
    using Word = std::uint32_t;
    const auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word object = home[0];
    const Word data = *reinterpret_cast<const volatile Word*>(object + 8u);
    const Word socket = *reinterpret_cast<const volatile Word*>(data + 8u);
    if (socket != 0xffffffffu) {
        close_native_socket_006c3776(socket);
        *reinterpret_cast<volatile Word*>(data + 8u) = 0xffffffffu;
        *reinterpret_cast<volatile Word*>(data + 0xe8u) = 0xffffffffu;
        const auto mode = *reinterpret_cast<const volatile std::uint8_t*>(data + 0xf5u);
        if (mode == 0 || *static_cast<const volatile std::uint8_t*>(&connection_log_flag_00f45ed9) != 0)
            report_socket_005c2ff0(reinterpret_cast<SocketObject*>(object), 0x40a, nullptr);
    }
    set_socket_state_005c6b70(reinterpret_cast<SocketObject*>(object), 0);
}
}
