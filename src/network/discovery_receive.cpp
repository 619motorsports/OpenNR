#include "discovery_ticks.h"
#include "tapi_fields.h"

namespace nr2003::network {

void __cdecl poll_second_tick_005cced0() {
    if (!discovery_enabled_005cc7b0() || discovery_socket_count_005cc7e0() <= 0) return;
    sockaddr sender;
    std::uint8_t ping[22];
    std::uint8_t addresses[32];
    for (std::int32_t index = 0; index < discovery_socket_count_005cc7e0(); ++index) {
        auto* entry = &discovery_sockets_00f5a548[index];
        int sender_size = 16;
        u_long available;
        auto result = ioctl_native_socket_006c377c(entry->handle, 0x4004667F, &available);
        while (result != -1 && available != 0) {
            const auto size = receive_native_datagram_006c37b2(entry->handle,
                reinterpret_cast<char*>(discovery_received_00f5ba40), 256, 0, &sender, &sender_size);
            if (size <= 0) break;
            sender_size = 16;
            switch (read_tapi_field<std::uint32_t>(discovery_received_00f5ba40, 0) & 0xFF) {
            case 'P':
                if (discovery_no_ping_00f5bb4e == 0) {
                    const auto count = discovery_reply_count_00f5a9f8;
                    if (count < 8 && size == 7) {
                        auto* reply = discovery_replies_00f5a260[count];
                        const auto* input = reinterpret_cast<const std::uint8_t*>(&sender);
                        const auto first = read_tapi_field<std::uint32_t>(input, 0);
                        reply[0] = 'P';
                        write_tapi_field(reply, 1, index);
                        write_tapi_field(reply, 5, first);
                        const auto second = read_tapi_field<std::uint32_t>(input, 4);
                        discovery_reply_count_00f5a9f8 = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) + 1);
                        write_tapi_field(reply, 9, second);
                        write_tapi_field(reply, 13, read_tapi_field<std::uint32_t>(input, 8));
                        write_tapi_field(reply, 17, read_tapi_field<std::uint32_t>(input, 12));
                        write_tapi_field(reply, 21, read_tapi_field<std::uint32_t>(discovery_received_00f5ba40, 1));
                        write_tapi_field(reply, 25, read_tapi_field<std::uint16_t>(discovery_received_00f5ba40, 5));
                    }
                }
                break;
            case 'p':
                if (discovery_no_ping_00f5bb4e == 0 && size == 7) {
                    const auto previous = read_tapi_field<std::uint16_t>(discovery_received_00f5ba40, 1) & 0x3FF;
                    const auto elapsed = difference10_005ceb90(count10_005cebb0(interrupt_count_005f7cd0()), previous);
                    float elapsed_float;
                    __asm {
                        fild elapsed
                        fstp elapsed_float
                    }
                    const auto rate = task_rate_005f7c50();
                    const auto tag = read_tapi_field<std::uint16_t>(discovery_received_00f5ba40, 3);
                    write_tapi_field(ping, 4, tag);
                    float seconds;
                    __asm {
                        fild rate
                        fdivr elapsed_float
                        fstp seconds
                    }
                    write_tapi_field(ping, 0, seconds);
                    decode_discovery_address_005c6c20(ping + 6, reinterpret_cast<std::uint16_t*>(ping + 20), &sender);
                    write_tapi_field(ping, 20, read_tapi_field<std::uint16_t>(discovery_received_00f5ba40, 5));
                    if (::ringbufAvail(discovery_ping_queue_00f5a9e4) > 0)
                        ring_write_005cff2a(discovery_ping_queue_00f5a9e4, 1, ping);
                }
                break;
            case 'S':
                if (discovery_no_broadcast_00f5bb4d == 0 && discovery_no_server_00f5bb4c == 0) {
                    const auto count = discovery_reply_count_00f5a9f8;
                    if (count < 8) {
                        auto* reply = discovery_replies_00f5a260[count];
                        const auto* input = reinterpret_cast<const std::uint8_t*>(&sender);
                        const auto first = read_tapi_field<std::uint32_t>(input, 0);
                        reply[0] = 'S';
                        write_tapi_field(reply, 1, index);
                        write_tapi_field(reply, 5, first);
                        write_tapi_field(reply, 9, read_tapi_field<std::uint32_t>(input, 4));
                        write_tapi_field(reply, 13, read_tapi_field<std::uint32_t>(input, 8));
                        write_tapi_field(reply, 17, read_tapi_field<std::uint32_t>(input, 12));
                        write_tapi_field(reply, 21, std::uint32_t{0});
                        discovery_reply_count_00f5a9f8 = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) + 1);
                        write_tapi_field(reply, 25, std::uint16_t{0});
                    }
                }
                break;
            case 's':
                if (discovery_payload_size_00f5a380 <= 1 && size > 1) {
                    decode_discovery_address_005c6c20(addresses, reinterpret_cast<std::uint16_t*>(addresses + 14), &sender);
                    decode_discovery_address_005c6c20(addresses + 16, reinterpret_cast<std::uint16_t*>(addresses + 30), &entry->address);
                    const auto payload_size = size - 1;
                    if (::ringbufAvail(discovery_server_queue_00f5a508) >= payload_size + 36) {
                        ring_write_005cff2a(discovery_server_queue_00f5a508, 32, addresses);
                        ring_write_005cff2a(discovery_server_queue_00f5a508, 4, &payload_size);
                        ring_write_005cff2a(discovery_server_queue_00f5a508, payload_size, discovery_received_00f5ba40 + 1);
                    }
                }
                break;
            }
            result = ioctl_native_socket_006c377c(entry->handle, 0x4004667F, &available);
        }
    }
}

}
