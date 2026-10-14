#include "tapi_identity.h"

namespace nr2003::network {

void __cdecl service_tapi_identity_005c91b0(SocketObject* socket) {
    auto* identity = tapi_data(socket) + tapi_field::identity_buffer;
    const auto phase = tapi_phase_005ca220(socket);
    if (phase == 3) {
        if (read_tapi_bytes_005c9310(socket, 0x200, identity))
            set_tapi_phase_005ca210(socket, 4);
        return;
    }
    if (phase != 4) return;

    std::uint32_t size;
    if (tapi_data(socket)[tapi_field::quiet_reporting] != 0) {
        if (!read_tapi_frame_005c8e00(socket, &size)) return;
        if (compare_packet_text_006d8090(identity, tapi_client_identity_007538f8, 0x19) != 0) return;
        tapi_data(socket)[tapi_field::identity_flag] = 1;
        if (connection_log_flag_00f45ed9 != 0)
            report_socket_005c2ff0(socket, 0x41B, nullptr);
        set_tapi_state_005ca1f0(socket, 2);
        return;
    }

    if (!read_tapi_frame_005c8e00(socket, &size)) return;
    auto* data = tapi_data(socket);
    const auto identity_seen = data[tapi_field::identity_flag];
    const auto matches_server = compare_packet_text_006d8090(identity, tapi_server_identity_007538e0, 0x15);
    if (identity_seen == 0) {
        if (matches_server == 0) data[tapi_field::identity_flag] = 1;
        return;
    }
    if (matches_server == 0) return;
    if (data[tapi_field::quiet_reporting] == 0 || connection_log_flag_00f45ed9 != 0)
        report_socket_005c2ff0(socket, 0x41B, nullptr);
    set_tapi_state_005ca1f0(socket, 2);
    set_tapi_phase_005ca210(socket, 1);
}

}
