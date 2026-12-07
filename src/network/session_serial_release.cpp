#include "../platform/msvc_alias.h"
#include "session_socket_release.h"
#include "tapi_identity.h"

namespace nr2003::network {
namespace {

std::uint8_t* serial_data(SocketObject* socket) {
    return reinterpret_cast<std::uint8_t*>(static_cast<SocketData* volatile&>(socket->data));
}

HANDLE serial_handle(std::uint8_t* data, std::uint32_t offset) {
    return *reinterpret_cast<HANDLE volatile*>(data + offset);
}

}

NR_ASSERT_LAYOUT_32((sizeof(COMMTIMEOUTS) == 20), "");
NR_ASSERT_LAYOUT_32((sizeof(DCB) == 28), "");

// NR2003.exe 005CAEF0, 133 bytes. Retain the captured record for both restores, then reload before close and reporting.
std::int32_t __cdecl restore_serial_socket_005caef0(SocketObject* socket) {
    auto* data = serial_data(socket);
    SetCommTimeouts(serial_handle(data, 0x72), reinterpret_cast<COMMTIMEOUTS*>(data + 0x5C));
    if (SetCommState(serial_handle(data, 0x72), reinterpret_cast<DCB*>(data + 0x40)) == 0)
        set_comm_state_005cbb90(socket, 4);
    auto* closing_data = serial_data(socket);
    if (CloseHandle(serial_handle(closing_data, 0x72)) != 0) return 1;
    set_comm_state_005cbb90(socket, 4);
    auto* reporting_data = serial_data(socket);
    const auto quiet = *reinterpret_cast<volatile std::uint8_t*>(reporting_data + 0x71);
    if (quiet == 0 || *reinterpret_cast<volatile std::uint8_t*>(&connection_log_flag_00f45ed9) != 0)
        report_socket_005c2ff0(socket, 0x413, nullptr);
    return 0;
}

// NR2003.exe 005CAEC0, 46 bytes. Reload the record after restoration and clear the captured event after CloseHandle.
void __cdecl destroy_serial_socket_005caec0(SocketObject* socket) {
    restore_serial_socket_005caef0(socket);
    auto* data = serial_data(socket);
    *reinterpret_cast<volatile std::uint8_t*>(data + 8) = 0;
    CloseHandle(serial_handle(data, 0x8C));
    *reinterpret_cast<HANDLE volatile*>(data + 0x8C) = nullptr;
}

}
