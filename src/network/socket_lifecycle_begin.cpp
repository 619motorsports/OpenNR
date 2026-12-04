#include "socket_lifecycle.h"
#include <intrin.h>

namespace nr2003::network {
// Main 005C55C0..005C5671. Hold the detail pointer after the initial state call.
__declspec(noinline) void __cdecl begin_socket_005c55c0(SocketObject*) {
    using Word = std::uint32_t;
    const auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word object = home[0];
    set_socket_state_005c6b70(reinterpret_cast<SocketObject*>(object), 1);
    const Word data = *reinterpret_cast<const volatile Word*>(object + 8u);
    *reinterpret_cast<volatile Word*>(data + 0xb4u) = 0;
    const auto mode = *reinterpret_cast<const volatile std::uint8_t*>(data + 0xf5u);
    if (mode != 0) {
        if (!socket_list_open_005c6ec0() &&
            open_socket_list_005c6d40(reinterpret_cast<SocketAddressList*>(data + 0x10u)) == 0) {
            set_socket_error_005c3170(reinterpret_cast<SocketObject*>(object), 0x40c);
            set_socket_state_005c6b70(reinterpret_cast<SocketObject*>(object), 4);
            report_socket_005c2ff0(reinterpret_cast<SocketObject*>(object), 0x40c, nullptr);
            return;
        }
        const auto logging = *static_cast<const volatile std::uint8_t*>(&connection_log_flag_00f45ed9);
        *reinterpret_cast<volatile Word*>(data + 0xecu) = 0;
        if (logging != 0)
            report_socket_005c2ff0(reinterpret_cast<SocketObject*>(object), 0x408, nullptr);
    } else {
        *reinterpret_cast<volatile Word*>(data + 0xecu) = 0;
        set_socket_phase_005c6b90(reinterpret_cast<SocketObject*>(object), 1);
        report_socket_005c2ff0(reinterpret_cast<SocketObject*>(object), 0x408, nullptr);
    }
}
}
