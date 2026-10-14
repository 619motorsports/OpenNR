#include "tapi_teardown.h"

namespace nr2003::network {

void __cdecl service_tapi_teardown_005c8fe0(SocketObject* socket) {
    auto* data = tapi_data(socket);
    if (data[tapi_field::purge_flag] != 0)
        PurgeComm(read_tapi_field<HANDLE>(data, tapi_field::comm_handle), PURGE_TXABORT | PURGE_RXABORT);
    data[tapi_field::purge_flag] = 0;

    const auto phase = tapi_phase_005ca220(socket);
    if (phase == 0) {
        if (close_tapi_comm_handle_005ca070(socket) != 1) goto failed;
        if (read_tapi_field<std::uint32_t>(tapi_data(socket), tapi_field::call_handle) != 0) {
            std::uint8_t idle = 0;
            if (read_tapi_idle_state_005ca0b0(socket, &idle) != 1) goto failed;
            if (idle == 0) {
                if (tapi_drop_call_006bfa89(
                        read_tapi_field<std::uint32_t>(tapi_data(socket), tapi_field::call_handle),
                        nullptr, 0) < 0) goto failed;
                set_tapi_phase_005ca210(socket, 1);
                return;
            }
            if (release_tapi_call_005ca130(socket) != 1) goto failed;
        }
    } else if (phase == 1) {
        std::uint8_t idle = 0;
        if (read_tapi_idle_state_005ca0b0(socket, &idle) != 1) goto failed;
        if (idle == 0) return;
        if (release_tapi_call_005ca130(socket) != 1) goto failed;
    } else {
        return;
    }

    if (release_tapi_line_005ca160(socket) != 1) goto failed;
    if (report_tapi_events(socket)) report_socket_005c2ff0(socket, 0x41E, nullptr);
    set_tapi_state_005ca1f0(socket, 0);
    tapi_data(socket)[tapi_field::terminal_flag] = 0;
    return;

failed:
    if (report_tapi_events(socket)) report_socket_005c2ff0(socket, 0x41F, nullptr);
    set_socket_error_005c3170(socket, 0x41F);
    set_tapi_state_005ca1f0(socket, 4);
}

}
