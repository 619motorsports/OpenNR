#include "../platform/ptr32.h"
#include "socket_ticks.h"
#include "crc32.h"
#include "core/series_profiles.h"
#include <intrin.h>

// === src/network/socket_tick_first.cpp ===
namespace nr2003::network {

// Main 005C60D0, 201 bytes. Keep the captured data across callbacks.
void __cdecl socket_first_tick_005c60d0(SocketObject*) {
    using Word = std::uint32_t;
    const auto home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word object = *home;
    const Word data = *reinterpret_cast<const volatile Word*>(object + 8u);
    if (*reinterpret_cast<const volatile std::uint8_t*>(data + 0xf5u)) {
        auto& count = reinterpret_cast<volatile Word&>(network_counter_00f48e98);
        Word remaining = count;
        Word index = 0;
        if (static_cast<std::int32_t>(remaining) > 0) {
            Word entry = nr::platform::ptr_to_u32(pending_socket_addresses_00f48418);
            char reply[32];
            Word length;
            do {
                const Word port = socket_port_005c7ff0();
                nr2003::core::format_006c4f81(reply, full_reply_format_00753794, port);
                length = 0;
                while (length != 0xffffffffu) {
                    const auto value = *reinterpret_cast<const volatile std::uint8_t*>(nr::platform::ptr_to_u32(reply) + length);
                    ++length;
                    if (!value) break;
                }
                append_packet_crc_005c5890(reinterpret_cast<std::uint8_t*>(reply), &length);
                const Word bytes = reinterpret_cast<const volatile Word&>(length);
                const Word slot = *reinterpret_cast<const volatile Word*>(entry);
                const Word socket = *reinterpret_cast<const volatile Word*>(nr::platform::ptr_to_u32(sockets_00f48b60) + slot * 4u);
                send_native_datagram_006c37a0(socket, reply, static_cast<int>(bytes), 0,
                    reinterpret_cast<const sockaddr*>(entry + 4u), 16);
                remaining = count;
                ++index;
                entry += 20u;
            } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(remaining));
        }
        count = 0;
    }
    const Word countdown = *reinterpret_cast<const volatile Word*>(data + 0xb4u);
    *reinterpret_cast<volatile Word*>(data + 0xb4u) = countdown - 1u;
    if (*reinterpret_cast<const volatile Word*>(data) == 1u)
        socket_send_phase_005c61a0(reinterpret_cast<SocketObject*>(*home));
}

}

// === src/network/socket_tick_data.cpp ===
namespace nr2003::network {

std::int32_t socket_last_interrupt_00753198 = -1;
char server_identity_007530dc[25] = "I am a Papyrus MP Server";
char client_identity_007530f8[25] = "I am a Papyrus MP Client";
char full_reply_format_00753794[8] = "%d:FULL";
char server_reply_format_0075379c[6] = "%d:%s";
char client_reply_format_007537a4[6] = "%d:%s";

}
