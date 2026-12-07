#include "../platform/ptr32.h"
#include "socket_handshake.h"
#include "crc32.h"

namespace nr2003::network {

// Main 005C6F30..005C704D. Callback returns precede fresh loop-state reads.
bool __cdecl poll_socket_handshake_005c6f30() {
    using Word = std::uint32_t;
    auto& index_home = reinterpret_cast<volatile Word&>(current_socket_index_00f48b94);
    auto& count_home = reinterpret_cast<volatile Word&>(socket_count_00f48b58);
    auto& last_interrupt = reinterpret_cast<volatile Word&>(last_network_interrupt_00f48b5c);
    if (!socket_list_open_005c6ec0()) return false;
    const Word now = static_cast<Word>(interrupt_count_005f7cd0());
    if (last_interrupt == now) return false;

    Word index = index_home;
    Word count = count_home;
    if (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count)) {
        u_long available;
        char packet[0x308];
        Word length;
        do {
            const Word slot = nr::platform::ptr_to_u32(sockets_00f48b60) + index * 4u;
            const SOCKET socket = *reinterpret_cast<const volatile Word*>(slot);
            const int status = ioctl_native_socket_006c377c(
                socket, 0x4004667F, &available);
            if (status != -1 && reinterpret_cast<const volatile Word&>(available) != 0) {
                const Word capacity = reinterpret_cast<const volatile Word*>(packet_config_0075316c)[1];
                reinterpret_cast<volatile Word&>(socket_received_address_size_00f48b90) = 16;
                length = static_cast<Word>(receive_native_datagram_006c37b2(
                    socket, packet, static_cast<int>(capacity), 0,
                    &socket_received_address_00f48b80, &socket_received_address_size_00f48b90));
                if (length != 0xFFFFFFFFu) {
                    if ((accept_packet_crc_005c5a00(reinterpret_cast<const std::uint8_t*>(packet), &length) & 0xFFu) != 0) {
                        const Word size = reinterpret_cast<const volatile Word&>(socket_received_address_size_00f48b90);
                        if (!socket_address_exists_005c7050(&socket_received_address_00f48b80, size)) return true;
                    } else if (reinterpret_cast<const volatile std::uint8_t&>(connection_log_flag_00f45ed9) != 0) {
                        report_socket_005c2ff0(nullptr, 0x3FA, 0);
                    }
                }
            }
            index = index_home;
            count = count_home;
            ++index;
            index_home = index;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
    }
    last_interrupt = static_cast<Word>(interrupt_count_005f7cd0());
    index_home = 0;
    return false;
}

}
