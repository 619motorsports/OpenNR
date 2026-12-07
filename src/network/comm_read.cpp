#include "../platform/msvc_alias.h"
#include "tapi_identity.h"

namespace nr2003::network {

const char comm_server_identity_00753a08[21] = "Papyrus MP Server...";
const char comm_client_identity_00753a20[25] = "I am a Papyrus MP Client";
NR_ASSERT_LAYOUT_32((offsetof(SocketDispatch, state) == 0xC), "");

bool __cdecl read_comm_bytes_005cb7f0(std::uint8_t* record, SocketObject* socket,
                                     std::uint32_t capacity, void* buffer) {
    DWORD size = 0;
    if (ReadFile(read_tapi_field<HANDLE>(record, 2), buffer, capacity, &size,
                 reinterpret_cast<OVERLAPPED*>(record + 0x424)))
        return size != 0;
    if (record[0] == 0) {
        set_socket_error_005c3170(socket, 0x413);
        set_comm_state_005cbb90(socket, 4);
        if (record[1] == 0 || connection_log_flag_00f45ed9 != 0)
            report_socket_005c2ff0(socket, 0x413, nullptr);
    } else {
        set_socket_error_005c3170(socket, 0x41F);
        set_tapi_state_005ca1f0(socket, 4);
        if (record[1] == 0 || connection_log_flag_00f45ed9 != 0)
            report_socket_005c2ff0(socket, 0x41F, nullptr);
    }
    return false;
}

bool __cdecl read_comm_frame_005cb590(std::uint8_t* record, SocketObject* socket,
                                     std::uint32_t capacity, std::uint8_t* buffer,
                                     std::uint32_t* size) {
    const auto handle = read_tapi_field<HANDLE>(record, 2);
    DWORD errors = 0;
    ClearCommError(handle, &errors, nullptr);
    const auto queued_size = read_tapi_field<std::uint32_t>(record, 0x838);
    std::memset(record + 0x424, 0, sizeof(OVERLAPPED));
    DWORD received = 0;
    if (!ReadFile(handle, record + 0x438 + read_tapi_field<std::uint32_t>(record, 0x838),
                  0x400u - queued_size, &received, reinterpret_cast<OVERLAPPED*>(record + 0x424))) {
        if (record[0] == 0) {
            set_socket_error_005c3170(socket, 0x413);
            set_comm_state_005cbb90(socket, 4);
            if (record[1] == 0 || connection_log_flag_00f45ed9 != 0)
                report_socket_005c2ff0(socket, 0x413, nullptr);
        } else {
            set_socket_error_005c3170(socket, 0x41F);
            set_tapi_state_005ca1f0(socket, 4);
            if (record[1] == 0 || connection_log_flag_00f45ed9 != 0)
                report_socket_005c2ff0(socket, 0x41F, nullptr);
        }
        return false;
    }
    auto* frame = record + 0x438;
    advance_comm_frame_005cc0b0(frame, nullptr, received);
    std::uint32_t decoded_size = 0;
    if (decode_comm_frame_005cbf50(frame, nullptr, &decoded_size, buffer, capacity) != 1)
        return false;
    const auto modem = record[0];
    const auto quiet = record[1];
    *size = decoded_size;
    if (modem != 0) {
        if (quiet == 0 || socket->dispatch->state(socket) != 2 || tapi_phase_005ca220(socket) != 0)
            return true;
        if (compare_packet_text_006d8090(buffer, comm_client_identity_00753a20, 0x19) == 0)
            return false;
        set_tapi_phase_005ca210(socket, 1);
        return true;
    }

    bool result = true;
    if (quiet == 0 && socket->dispatch->state(socket) == 2 && comm_phase_005cbbc0(socket) == 1 &&
            decoded_size == 0x15 && compare_packet_text_006d8090(buffer, comm_server_identity_00753a08, 0x15) == 0) {
        result = false;
        set_comm_state_005cbb90(socket, 4);
        report_socket_005c2ff0(socket, 0x413, nullptr);
    }
    if (quiet == 0 || socket->dispatch->state(socket) != 2 || comm_phase_005cbbc0(socket) != 0)
        return result;
    if (compare_packet_text_006d8090(buffer, comm_client_identity_00753a20, 0x19) == 0)
        return false;
    set_comm_phase_005cbbb0(socket, 1);
    return result;
}

}
