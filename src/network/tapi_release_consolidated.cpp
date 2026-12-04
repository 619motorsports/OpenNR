#include "tapi_release.h"
#include "tapi_loader.h"

// === src/network/tapi_release_apis.cpp ===
namespace nr2003::network {

std::int32_t __stdcall tapi_deallocate_call_006bf8dc(std::uint32_t call) {
    if (tapi_deallocate_call_api_00f9da5c == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_deallocate_call_name_006fe99c,
                                                     &tapi_deallocate_call_api_00f9da5c);
        if (error != 0) {
            tapi_deallocate_call_api_00f9da5c = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_deallocate_call_api_00f9da5c == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using DeallocateCall = LONG (WINAPI*)(HCALL);
    const auto deallocate = reinterpret_cast<DeallocateCall>(tapi_deallocate_call_api_00f9da5c);
    return deallocate(static_cast<HCALL>(call));
}

std::int32_t __stdcall tapi_close_line_006bf5fc(std::uint32_t line) {
    if (tapi_close_line_api_00f9da34 == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_close_line_name_006fe8cc,
                                                     &tapi_close_line_api_00f9da34);
        if (error != 0) {
            tapi_close_line_api_00f9da34 = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_close_line_api_00f9da34 == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using CloseLine = LONG (WINAPI*)(HLINE);
    const auto close_line = reinterpret_cast<CloseLine>(tapi_close_line_api_00f9da34);
    return close_line(static_cast<HLINE>(line));
}

}

// === src/network/tapi_release.cpp ===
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

// === src/network/tapi_release_data.cpp ===
namespace nr2003::network {

const char tapi_call_parameters_name_006ff2bc[18] = "lineSetCallParams";
const char tapi_device_id_name_006fedf0[10] = "lineGetID";
const char tapi_deallocate_call_name_006fe99c[19] = "lineDeallocateCall";
const char tapi_close_line_name_006fe8cc[10] = "lineClose";

}
