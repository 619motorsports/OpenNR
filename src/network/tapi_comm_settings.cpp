#include "tapi_modem.h"

namespace nr2003::network {

std::int32_t __cdecl set_tapi_timeouts_005ca520(SocketObject* socket) {
    auto* data = tapi_data(socket);
    auto* saved = reinterpret_cast<COMMTIMEOUTS*>(data + tapi_field::saved_timeouts);
    if (!GetCommTimeouts(read_tapi_field<HANDLE>(data, tapi_field::comm_handle), saved)) return 0;
    COMMTIMEOUTS replacement{MAXDWORD, 0, 0, 0, 0};
    return SetCommTimeouts(read_tapi_field<HANDLE>(data, tapi_field::comm_handle), &replacement) ? 1 : 0;
}

void __cdecl restore_tapi_timeouts_005ca590(SocketObject* socket) {
    auto* data = tapi_data(socket);
    SetCommTimeouts(read_tapi_field<HANDLE>(data, tapi_field::comm_handle),
        reinterpret_cast<COMMTIMEOUTS*>(data + tapi_field::saved_timeouts));
}

std::int32_t __cdecl set_tapi_comm_mask_005ca5b0(SocketObject* socket) {
    auto* data = tapi_data(socket);
    auto* saved = reinterpret_cast<DWORD*>(data + tapi_field::saved_comm_mask);
    if (!GetCommMask(read_tapi_field<HANDLE>(data, tapi_field::comm_handle), saved)) return 0;
    return SetCommMask(read_tapi_field<HANDLE>(data, tapi_field::comm_handle), 0) ? 1 : 0;
}

void __cdecl restore_tapi_comm_mask_005ca5f0(SocketObject* socket) {
    auto* data = tapi_data(socket);
    SetCommMask(read_tapi_field<HANDLE>(data, tapi_field::comm_handle),
        read_tapi_field<DWORD>(data, tapi_field::saved_comm_mask));
}

}
