#include "discovery_ticks.h"
#include "tapi_fields.h"
#include "core/task_clock_math.h"

namespace nr2003::network {

using nr2003::core::ftol_006c5018;

void __cdecl poll_first_tick_005ccb40() {
    if (!discovery_enabled_005cc7b0() || discovery_socket_count_005cc7e0() <= 0) {
        if (discovery_enabled_005cc7b0()) {
            discovery_reply_count_00f5a9f8 = 0;
            const auto used = ring_used_005cfcde(discovery_request_queue_00f5a3f4);
            ring_advance_tail_005cff6c(discovery_request_queue_00f5a3f4, used);
        }
        return;
    }
    std::uint8_t message[7];
    std::int32_t sent = 0;
    for (std::int32_t index = 0; index < discovery_reply_count_00f5a9f8; ++index) {
        auto* reply = discovery_replies_00f5a260[index];
        auto* address = reinterpret_cast<sockaddr*>(reply + 5);
        if (reply[0] == 'P') {
            write_tapi_field(reply, 25, socket_port_005c7ff0());
            write_tapi_field(message, 1, read_tapi_field<std::uint32_t>(reply, 21));
            const auto port = read_tapi_field<std::uint16_t>(reply, 25);
            const auto slot = read_tapi_field<std::int32_t>(reply, 1);
            write_tapi_field(message, 5, port);
            const auto handle = discovery_sockets_00f5a548[slot].handle;
            message[0] = 'p';
            if (send_native_datagram_006c37a0(handle, reinterpret_cast<const char*>(message), 7, 0, address, 16) != -1)
                sent = static_cast<std::int32_t>(static_cast<std::uint32_t>(sent) + 7);
        } else if (reply[0] == 'S') {
            const auto size = discovery_payload_size_00f5a380;
            if (size > 1) {
                const auto slot = read_tapi_field<std::int32_t>(reply, 1);
                if (send_native_datagram_006c37a0(discovery_sockets_00f5a548[slot].handle,
                    reinterpret_cast<const char*>(discovery_payload_00f5a408), size, 0, address, 16) != -1)
                    sent = static_cast<std::int32_t>(static_cast<std::uint32_t>(sent) + discovery_payload_size_00f5a380);
            }
        }
    }
    discovery_reply_count_00f5a9f8 = 0;
    if (sent > 256) return;
    const auto countdown = static_cast<std::int32_t>(static_cast<std::uint32_t>(discovery_countdown_00f5a25c) - 1);
    discovery_countdown_00f5a25c = countdown;
    if (countdown <= 0 && discovery_payload_size_00f5a380 > 1) {
        const auto rate = task_rate_005f7c50();
        std::int32_t reset;
        __asm {
            fild rate
            call discovery_interval_005cc7c0
            fmulp st(1), st(0)
            call ftol_006c5018
            mov reset, eax
        }
        discovery_countdown_00f5a25c = reset;
        for (std::int32_t index = 0; index < discovery_socket_count_005cc7e0(); ++index) {
            auto* entry = &discovery_sockets_00f5a548[index];
            if (discovery_target_00f5bbdc != 0 && entry->address.sa_family == 2)
                send_native_datagram_006c37a0(entry->handle, reinterpret_cast<const char*>(discovery_payload_00f5a408),
                    discovery_payload_size_00f5a380, 0, &discovery_target_address_00f5a370, 16);
            if (discovery_no_broadcast_00f5bb4d == 0) {
                const sockaddr* destination;
                if (entry->address.sa_family == 2) destination = &discovery_ipv4_broadcast_00f5a3e4;
                else if (entry->address.sa_family == 6) destination = &discovery_ipx_broadcast_00f5a360;
                else continue;
                send_native_datagram_006c37a0(entry->handle, reinterpret_cast<const char*>(discovery_payload_00f5a408),
                    discovery_payload_size_00f5a380, 0, destination, 16);
            }
        }
        return;
    }
    std::uint8_t request[34];
    sockaddr destination;
    while (ring_used_005cfcde(discovery_request_queue_00f5a3f4) > 0) {
        ring_read_005cff60(request, 1, discovery_request_queue_00f5a3f4);
        std::int32_t index = 0;
        for (; index < discovery_socket_count_005cc7e0(); ++index) {
            const auto* address = reinterpret_cast<const std::uint8_t*>(&discovery_sockets_00f5a548[index].address);
            if (read_tapi_field<std::uint32_t>(request, 16) == 0 && read_tapi_field<std::uint16_t>(address, 0) == 2) {
                const auto ip = network_native_long_006c37d6(read_tapi_field<std::uint32_t>(request, 20));
                if (read_tapi_field<std::uint32_t>(address, 4) == ip &&
                    read_tapi_field<std::uint16_t>(address, 2) == network_native_short_006c37ca(read_tapi_field<std::uint32_t>(request, 30))) {
                    auto* output = reinterpret_cast<std::uint8_t*>(&destination);
                    write_tapi_field(output, 0, std::uint32_t{0});
                    write_tapi_field(output, 4, std::uint32_t{0});
                    write_tapi_field(output, 0, std::uint16_t{2});
                    write_tapi_field(output, 8, std::uint32_t{0});
                    write_tapi_field(output, 12, std::uint32_t{0});
                    write_tapi_field(output, 4, network_native_long_006c37d6(read_tapi_field<std::uint32_t>(request, 4)));
                    write_tapi_field(output, 2, network_native_short_006c37ca(read_tapi_field<std::uint32_t>(request, 14)));
                    break;
                }
            }
            if (read_tapi_field<std::uint32_t>(request, 16) == 1 && read_tapi_field<std::uint16_t>(address, 0) == 6 &&
                read_tapi_field<std::uint32_t>(address, 2) == read_tapi_field<std::uint32_t>(request, 20)) {
                bool same = true;
                for (unsigned part = 0; part != 3 && same; ++part)
                    same = read_tapi_field<std::uint16_t>(address, 6 + 2 * part) == read_tapi_field<std::uint16_t>(request, 24 + 2 * part);
                if (same && read_tapi_field<std::uint16_t>(address, 12) == network_native_short_006c37ca(read_tapi_field<std::uint32_t>(request, 30))) {
                    auto* output = reinterpret_cast<std::uint8_t*>(&destination);
                    write_tapi_field(output, 0, std::uint32_t{0});
                    write_tapi_field(output, 4, std::uint32_t{0});
                    write_tapi_field(output, 2, read_tapi_field<std::uint32_t>(request, 4));
                    const auto node = read_tapi_field<std::uint32_t>(request, 8);
                    const auto port = read_tapi_field<std::uint32_t>(request, 14);
                    write_tapi_field(output, 8, std::uint32_t{0});
                    write_tapi_field(output, 12, std::uint32_t{0});
                    const auto tail = read_tapi_field<std::uint16_t>(request, 12);
                    write_tapi_field(output, 0, std::uint16_t{6});
                    write_tapi_field(output, 6, node);
                    write_tapi_field(output, 10, tail);
                    write_tapi_field(output, 12, network_native_short_006c37ca(port));
                    break;
                }
            }
        }
        if (index < discovery_socket_count_005cc7e0()) {
            message[0] = 'P';
            const auto count = count10_005cebb0(interrupt_count_005f7cd0());
            write_tapi_field(message, 1, static_cast<std::uint16_t>(count & 0x3FF));
            write_tapi_field(message, 3, read_tapi_field<std::uint16_t>(request, 32));
            const auto handle = discovery_sockets_00f5a548[index].handle;
            write_tapi_field(message, 5, std::uint16_t{0});
            send_native_datagram_006c37a0(handle, reinterpret_cast<const char*>(message), 7, 0, &destination, 16);
        }
    }
}

}
