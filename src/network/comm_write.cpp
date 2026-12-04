#include "comm_write.h"

namespace nr2003::network {

bool __cdecl write_comm_frame_005cb390(std::uint8_t* record, SocketObject* socket,
                                      std::uint32_t size, const std::uint8_t* payload) {
    if (compare_packet_text_006d8090(payload, comm_client_identity_00753a20, 0x19) != 0)
        if (compare_packet_text_006d8090(payload, comm_nonidentity_00753a3c, 0x11) != 0)
            compare_packet_text_006d8090(payload, comm_server_identity_00753a08, 0x15);
    comm_payload_word_00f5a224 = read_tapi_field<std::uint16_t>(payload, 2);
    if (encode_comm_frame_005cbe30(record + 0x20, nullptr, payload, size) != 1) {
        record[7] = 0;
        return false;
    }
    const auto event = read_tapi_field<HANDLE>(record, 0x1C);
    write_tapi_field(record, 0xC, std::uint32_t{0});
    write_tapi_field(record, 8, std::uint32_t{0});
    write_tapi_field(record, 0x10, std::uint32_t{0});
    write_tapi_field(record, 0x14, std::uint32_t{0});
    ResetEvent(event);
    const auto encoded_size = read_tapi_field<std::uint32_t>(record, 0x420);
    const auto handle = read_tapi_field<HANDLE>(record, 2);
    comm_encoded_size_00f5a210 = encoded_size;
    DWORD transferred = static_cast<DWORD>(reinterpret_cast<std::uintptr_t>(payload));
    if (WriteFile(handle, record + 0x20, encoded_size,
                  &transferred, reinterpret_cast<OVERLAPPED*>(record + 8))) {
        record[6] = 1;
        record[7] = 0;
        return true;
    }
    if (GetLastError() == ERROR_IO_PENDING) {
        record[6] = 0;
        record[7] = 1;
        return true;
    }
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

}
