#include "tapi_teardown.h"
#include "tapi_loader.h"

// === src/network/tapi_teardown.cpp ===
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

// === src/network/tapi_teardown_apis.cpp ===
namespace nr2003::network {

std::int32_t __stdcall tapi_get_call_status_006c0539(std::uint32_t call, void* status) {
    if (tapi_call_status_api_00f9db04 == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_call_status_name_006fecd4,
                                                     &tapi_call_status_api_00f9db04);
        if (error != 0) {
            tapi_call_status_api_00f9db04 = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_call_status_api_00f9db04 == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using GetCallStatus = LONG (WINAPI*)(HCALL, LPLINECALLSTATUS);
    const auto get_status = reinterpret_cast<GetCallStatus>(tapi_call_status_api_00f9db04);
    return get_status(static_cast<HCALL>(call), static_cast<LPLINECALLSTATUS>(status));
}

std::int32_t __stdcall tapi_drop_call_006bfa89(std::uint32_t call,
    const char* user_data, std::uint32_t bytes) {
    if (tapi_drop_api_00f9da74 == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_drop_name_006fe9fc,
                                                     &tapi_drop_api_00f9da74);
        if (error != 0) {
            tapi_drop_api_00f9da74 = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_drop_api_00f9da74 == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using DropCall = LONG (WINAPI*)(HCALL, LPCSTR, DWORD);
    const auto drop = reinterpret_cast<DropCall>(tapi_drop_api_00f9da74);
    return drop(static_cast<HCALL>(call), user_data, bytes);
}

}

// === src/network/tapi_teardown_data.cpp ===
namespace nr2003::network {

const char tapi_call_status_name_006fecd4[18] = "lineGetCallStatus";
const char tapi_drop_name_006fe9fc[9] = "lineDrop";

}
