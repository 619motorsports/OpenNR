#include "../platform/msvc_alias.h"
#include "tapi_fields.h"
#include "socket_service.h"
#include "socket_startup.h"
#include "core/crt_formatted_output.h"

namespace nr2003::network {

void __cdecl dispatch_tapi_call_005c9650(std::uint32_t device, std::uint32_t,
    std::uint32_t instance, std::uint32_t call_state, std::uint32_t detail, std::uint32_t) {
    auto* socket = reinterpret_cast<SocketObject*>(instance);
    switch (call_state) {
    case LINECALLSTATE_IDLE:
        if (read_tapi_field<std::uint32_t>(tapi_data(socket), tapi_field::state) != 0) {
            set_tapi_state_005ca1f0(socket, 4);
            tapi_data(socket)[tapi_field::terminal_flag] = 1;
        }
        return;
    case LINECALLSTATE_OFFERING: {
        auto* data = tapi_data(socket);
        write_tapi_field(data, tapi_field::call_handle, device);
        tapi_set_call_parameters_006c1c67(device, 1, 0x5460,
            read_tapi_field<std::uint32_t>(data, tapi_field::maximum_rate), nullptr);
        const auto rate = static_cast<std::uint32_t>(task_rate_005f7c50());
        const auto interrupt = static_cast<std::uint32_t>(interrupt_count_005f7cd0());
        write_tapi_field(data, tapi_field::event_deadline, interrupt + rate * 2u);
        set_tapi_phase_005ca210(socket, 1);
        return;
    }
    case LINECALLSTATE_ACCEPTED:
        if (report_tapi_events(socket)) report_socket_005c2ff0(socket, 0x41A, nullptr);
        return;
    case LINECALLSTATE_DIALING:
        if (report_tapi_events(socket)) report_socket_005c2ff0(socket, 0x416, nullptr);
        return;
    case LINECALLSTATE_BUSY:
        if (report_tapi_events(socket)) report_socket_005c2ff0(socket, 0x418, nullptr);
        set_socket_error_005c3170(socket, 0x418);
        set_tapi_state_005ca1f0(socket, 4);
        if (read_tapi_field<std::uint32_t>(tapi_data(socket), tapi_field::state) != 0) tapi_data(socket)[tapi_field::terminal_flag] = 1;
        return;
    case LINECALLSTATE_UNKNOWN:
        set_tapi_state_005ca1f0(socket, 4);
        if (read_tapi_field<std::uint32_t>(tapi_data(socket), tapi_field::state) != 0) tapi_data(socket)[tapi_field::terminal_flag] = 1;
        return;
    case LINECALLSTATE_DISCONNECTED:
        if (detail == LINEDISCONNECTMODE_NOANSWER) {
            if (report_tapi_events(socket)) report_socket_005c2ff0(socket, 0x417, nullptr);
        } else if (detail == LINEDISCONNECTMODE_NODIALTONE) {
            if (report_tapi_events(socket)) report_socket_005c2ff0(socket, 0x415, nullptr);
        }
        if (report_tapi_events(socket)) report_socket_005c2ff0(socket, 0x41C, nullptr);
        if (read_tapi_field<std::uint32_t>(tapi_data(socket), tapi_field::state) != 0) {
            set_tapi_state_005ca1f0(socket, 4);
            tapi_data(socket)[tapi_field::terminal_flag] = 1;
        }
        return;
    case LINECALLSTATE_CONNECTED:
        break;
    default:
        return;
    }

    struct LocalStorage { char rate_text[16]; std::uint8_t device_id[0x1000]; } local;
    NR_ASSERT_LAYOUT_32((sizeof(LocalStorage) == 0x1010), "");
    auto* data = tapi_data(socket);
    write_tapi_field(data, tapi_field::call_handle, device);
    std::memset(local.device_id + 1, 0, sizeof(local.device_id) - 1);
    write_tapi_field(local.device_id, 0, std::uint32_t{0x1000});
    const auto old_handle = read_tapi_field<HANDLE>(data, tapi_field::comm_handle);
    if (tapi_get_device_id_006c09ba(0, 0, read_tapi_field<std::uint32_t>(data, tapi_field::call_handle),
                                  4, local.device_id, tapi_modem_class_007539e4) == 0) {
        if (old_handle != nullptr) CloseHandle(old_handle);
        // The original trusts the VARSTRING offset returned by TAPI.
        const auto offset = read_tapi_field<std::uint32_t>(local.device_id, 0x14);
        write_tapi_field(data, tapi_field::comm_handle, read_tapi_field<HANDLE>(local.device_id, offset));
        if (set_tapi_timeouts_005ca520(socket) == 1) {
            if (set_tapi_comm_mask_005ca5b0(socket) == 1) {
                if (read_tapi_call_rate_005ca610(socket) == 1) {
                    data = tapi_data(socket);
                    data[tapi_field::setup_flag] = 1;
                    const auto first_window = tapi_transfer_window_005caf80(
                        read_tapi_field<std::int32_t>(data, tapi_field::rate),
                        read_tapi_field<std::int32_t>(data, 0x11),
                        read_tapi_field<std::int32_t>(data, 0x15), 2);
                    write_tapi_field(data, 0x19, first_window);
                    const auto second_window = tapi_transfer_window_005caf80(
                        read_tapi_field<std::int32_t>(data, tapi_field::rate),
                        read_tapi_field<std::int32_t>(data, 0x11),
                        read_tapi_field<std::int32_t>(data, 0x15), 2);
                    write_tapi_field(data, 0x1D, second_window);
                    set_tapi_phase_005ca210(socket, 3);
                    if (report_tapi_events(socket)) {
                        core::format_006c4f81(local.rate_text, tapi_rate_format_007539f4,
                            read_tapi_field<std::int32_t>(tapi_data(socket), tapi_field::rate));
                        report_socket_005c2ff0(socket, 0x419, local.rate_text);
                    }
                    return;
                }
                restore_tapi_comm_mask_005ca5f0(socket);
            }
            restore_tapi_timeouts_005ca590(socket);
        }
    }
    if (report_tapi_events(socket)) report_socket_005c2ff0(socket, 0x41F, nullptr);
    set_socket_error_005c3170(socket, 0x41F);
    set_tapi_state_005ca1f0(socket, 4);
    if (read_tapi_field<std::uint32_t>(tapi_data(socket), tapi_field::state) != 0) tapi_data(socket)[tapi_field::terminal_flag] = 1;
}

}
