#include "tapi_release.h"

namespace nr2003::network {

std::int32_t __cdecl close_tapi_comm_handle_005ca070(SocketObject* socket) {
    auto* data = tapi_data(socket);
    const auto handle = read_tapi_field<HANDLE>(data, tapi_field::comm_handle);
    if (handle == INVALID_HANDLE_VALUE) return 1;
    const auto closed = CloseHandle(handle);
    write_tapi_field(data, tapi_field::comm_handle, INVALID_HANDLE_VALUE);
    return closed ? 1 : 0;
}

std::int32_t __cdecl release_tapi_call_005ca130(SocketObject* socket) {
    auto* data = tapi_data(socket);
    const auto error = tapi_deallocate_call_006bf8dc(
        read_tapi_field<std::uint32_t>(data, tapi_field::call_handle));
    write_tapi_field(data, tapi_field::call_handle, std::uint32_t{0});
    return error == 0 ? 1 : 0;
}

std::int32_t __cdecl release_tapi_line_005ca160(SocketObject* socket) {
    auto* data = tapi_data(socket);
    const auto line = read_tapi_field<std::uint32_t>(data, tapi_field::line_handle);
    if (line == 0) return 1;
    const auto error = tapi_close_line_006bf5fc(line);
    write_tapi_field(data, tapi_field::line_handle, std::uint32_t{0});
    data[tapi_field::line_flag] = 0;
    return error == 0 ? 1 : 0;
}

}
