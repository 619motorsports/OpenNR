#include "tapi_teardown.h"
#include "tapi_phase_service.h"
#include "socket_startup.h"

// === src/network/tapi_phase.cpp ===
namespace nr2003::network {

std::uint32_t __cdecl tapi_phase_005ca220(SocketObject* socket) {
    return read_tapi_field<std::uint32_t>(tapi_data(socket), tapi_field::phase);
}

}

// === src/network/tapi_phase_service.cpp ===
namespace nr2003::network {

void __cdecl service_tapi_phase_005c8e70(SocketObject* socket) {
    switch (tapi_phase_005ca220(socket)) {
    case 1: {
        auto* data = tapi_data(socket);
        const auto interrupt = interrupt_count_005f7cd0();
        const auto deadline = read_tapi_field<std::int32_t>(data, tapi_field::event_deadline);
        if (interrupt < deadline) return;
        if (tapi_answer_call_006bf4e0(read_tapi_field<std::uint32_t>(data, tapi_field::call_handle),
                                     nullptr, 0) >= 0) {
            set_tapi_phase_005ca210(socket, 2);
            return;
        }
        if (connection_log_flag_00f45ed9 != 0) report_socket_005c2ff0(socket, 0x41F, nullptr);
        set_socket_error_005c3170(socket, 0x41F);
        set_tapi_state_005ca1f0(socket, 4);
        tapi_data(socket)[tapi_field::terminal_flag] = 1;
        return;
    }
    case 3:
        if (tapi_data(socket)[tapi_field::quiet_reporting] == 0 && socket->dispatch->ready(socket)) {
            std::memcpy(tapi_data(socket) + tapi_field::identity_buffer,
                        tapi_nonidentity_00753914, sizeof(tapi_nonidentity_00753914));
            socket->dispatch->send(socket, 0x11);
        }
        return;
    case 4: {
        auto* data = tapi_data(socket);
        if (data[tapi_field::quiet_reporting] != 0) {
            if (socket->dispatch->ready(socket)) {
                std::memcpy(tapi_data(socket) + tapi_field::identity_buffer,
                            tapi_server_identity_007538e0, sizeof(tapi_server_identity_007538e0));
                socket->dispatch->send(socket, 0x15);
            }
        } else if (data[tapi_field::identity_flag] != 0 && socket->dispatch->ready(socket)) {
            std::memcpy(tapi_data(socket) + tapi_field::identity_buffer,
                        tapi_client_identity_007538f8, sizeof(tapi_client_identity_007538f8));
            socket->dispatch->send(socket, 0x19);
        }
        return;
    }
    default:
        return;
    }
}

}

// === src/network/tapi_phase_service_data.cpp ===
namespace nr2003::network {

const char tapi_answer_name_006fe884[11] = "lineAnswer";
const char tapi_server_identity_007538e0[21] = "Papyrus MP Server...";
const char tapi_client_identity_007538f8[25] = "I am a Papyrus MP Client";
const char tapi_nonidentity_00753914[17] = "Not an ID string";

}
