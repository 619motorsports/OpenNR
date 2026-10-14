#include "tapi_service.h"

namespace nr2003::network {

void __cdecl release_tapi_connection_005c8d30(SocketObject* socket) {
    close_tapi_comm_handle_005ca070(socket);
    if (read_tapi_field<std::uint32_t>(tapi_data(socket), tapi_field::call_handle) != 0)
        release_tapi_call_005ca130(socket);
    release_tapi_line_005ca160(socket);
    if (report_tapi_events(socket)) report_socket_005c2ff0(socket, 0x41E, nullptr);
    set_tapi_state_005ca1f0(socket, 0);
}

void __cdecl poll_tapi_completion_005c8de0(SocketObject* socket) {
    poll_comm_completion_005cb510(tapi_data(socket) + 0xA5);
}

void __cdecl service_tapi_connection_005c8e30(SocketObject* socket) {
    if (read_tapi_field<std::uint32_t>(tapi_data(socket), tapi_field::state) != 0)
        poll_tapi_completion_005c8de0(socket);
    const auto state = read_tapi_field<std::uint32_t>(tapi_data(socket), tapi_field::state);
    if (state == 1)
        service_tapi_phase_005c8e70(socket);
    else if (state == 3 || state == 4)
        service_tapi_teardown_005c8fe0(socket);
}

}
