#include "../platform/ptr32.h"
#include "socket_ticks.h"
#include "crc32.h"
#include "core/series_profiles.h"
#include <intrin.h>

namespace nr2003::network {

using nr2003::core::format_006c4f81;

// Main 005C61A0..005C6333. Keep mode captured across readiness callbacks.
void __cdecl socket_send_phase_005c61a0(SocketObject*) {
    using Word = std::uint32_t;
    const auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word object = *home;
    const Word phase = static_cast<Word>(socket_phase_005c6ba0(reinterpret_cast<SocketObject*>(object)));
    if (phase != 1 && phase != 2) return;
    const Word data = *reinterpret_cast<const volatile Word*>(object + 8u);
    const Word mode = *reinterpret_cast<const volatile std::uint8_t*>(data + 0xF5u);
    const Word remaining = *reinterpret_cast<const volatile Word*>(data + 0xECu) - 1u;
    *reinterpret_cast<volatile Word*>(data + 0xECu) = remaining;
    if (static_cast<std::int32_t>(remaining) >= 0) return;

    const Word ready_table = *reinterpret_cast<const volatile Word*>(object + 4u);
    const Word ready_target = *reinterpret_cast<const volatile Word*>(ready_table + 0x3Cu);
    if (!reinterpret_cast<SocketPredicate>(ready_target)(reinterpret_cast<SocketObject*>(object))) return;
    const Word output = *reinterpret_cast<const volatile Word*>(object + 8u) + 0x127u;
    Word length = 25;
    if (mode != 0) {
        const Word token = socket_port_token_005c6b30(reinterpret_cast<SocketObject*>(object)) & 0xFFFFu;
        const char* format = phase == 1 ? client_reply_format_007537a4 : server_reply_format_0075379c;
        format_006c4f81(reinterpret_cast<char*>(output), format, token, server_identity_007530dc);
        length = 0;
        while (length != 0xFFFFFFFFu) {
            const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(output + length);
            ++length;
            if (byte == 0) break;
        }
    } else {
        Word input = nr::platform::ptr_to_u32(client_identity_007530f8);
        Word destination = output;
        std::uint8_t byte;
        do {
            byte = *reinterpret_cast<const volatile std::uint8_t*>(input);
            *reinterpret_cast<volatile std::uint8_t*>(destination) = byte;
            ++input;
            ++destination;
        } while (byte != 0);
    }
    const Word send_table = *reinterpret_cast<const volatile Word*>(object + 4u);
    const Word send_target = *reinterpret_cast<const volatile Word*>(send_table + 0x40u);
    if (reinterpret_cast<SocketSender>(send_target)(reinterpret_cast<SocketObject*>(object), length)) {
        const Word current = *reinterpret_cast<const volatile Word*>(object + 8u);
        const Word interval = *reinterpret_cast<const volatile std::uint8_t*>(current + 0xA5u) & 15u;
        *reinterpret_cast<volatile Word*>(current + 0xECu) = interval;
    }
}

}
