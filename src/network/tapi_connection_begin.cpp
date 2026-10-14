#include "tapi_connection_begin.h"

namespace nr2003::network {

void __cdecl begin_tapi_connection_005c8b20(SocketObject* socket) {
    set_tapi_state_005ca1f0(socket, 1);
    auto* data = tapi_data(socket);
    const auto device_offset = read_tapi_field<std::uint32_t>(data, 0x5D) * 0xC0;
    auto* device = tapi_device_storage_00f54300 + device_offset;
    const auto result = tapi_open_line_006c1321(tapi_application_00f5759c,
        read_tapi_field<std::uint32_t>(device, 0), data + 0x99,
        read_tapi_field<std::uint32_t>(device, 0xBC), 0,
        reinterpret_cast<std::uintptr_t>(socket), 4, 0x10, nullptr);
    if (result == 0) {
        data = tapi_data(socket);
        data[0xA] = 1;
        const auto line = read_tapi_field<std::uint32_t>(data, 0x99);
        if (tapi_set_status_messages_006c1fe1(line, 1, 0) != 0) {
            tapi_close_line_006bf5fc(line);
            write_tapi_field(data, 0x99, std::uint32_t{0});
            data[0xA] = 0;
        } else if (!tapi_line_unavailable_005c9ce0(line) &&
                   acquire_tapi_comm_handle_005c9c60(socket) == 1 &&
                   configure_tapi_comm_005c9d50(socket) == 1) {
            if (tapi_data(socket)[0xA6] == 0) {
                if (dial_tapi_call_005c8c60(socket) != 1) {
                    restore_tapi_comm_005c9ec0(socket);
                } else {
                    report_socket_005c2ff0(socket, 0x414, nullptr);
                    return;
                }
            } else {
                if (connection_log_flag_00f45ed9 != 0)
                    report_socket_005c2ff0(socket, 0x414, nullptr);
                return;
            }
        }
    }
    if (report_tapi_events(socket)) report_socket_005c2ff0(socket, 0x41F, nullptr);
    set_socket_error_005c3170(socket, 0x41F);
    set_tapi_state_005ca1f0(socket, 4);
    tapi_data(socket)[0xC] = 1;
}

}
