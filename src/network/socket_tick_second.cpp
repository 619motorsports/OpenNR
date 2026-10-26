#include "socket_ticks.h"
#include <intrin.h>

namespace nr2003::network {

// Main 005C6340, 91 bytes. Poll callbacks can change the live state.
void __cdecl socket_second_tick_005c6340(SocketObject*) {
    using Word = std::uint32_t;
    const Word object = *(static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word data = *reinterpret_cast<const volatile Word*>(object + 8u);
    if (*reinterpret_cast<const volatile std::uint8_t*>(data + 0xf5u)) {
        const Word now = static_cast<Word>(interrupt_count_005f7cd0());
        auto& last = reinterpret_cast<volatile Word&>(socket_last_interrupt_00753198);
        if (last != now) {
            if (!active_state1_socket_005c6cf0() && poll_socket_handshake_005c6f30()) {
                do {
                    queue_socket_handshake_005c7330();
                } while (poll_socket_handshake_005c6f30());
            }
            const Word completed = static_cast<Word>(interrupt_count_005f7cd0());
            last = completed;
        }
    }
    if (*reinterpret_cast<const volatile Word*>(data) == 1u)
        socket_receive_phase_005c63a0(reinterpret_cast<SocketObject*>(object));
}

}
