#include "../platform/msvc_alias.h"
#include "../runtime/rts.h"

#include <windows.h>
#include <tapi.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace nr2003::server {

std::uintptr_t __cdecl tapi_export(const char*, volatile std::uintptr_t&);
std::uint8_t* __cdecl find_socket_context(void*);
std::int32_t __cdecl format_006c4a91(char*, const char*, ...);
std::int32_t __cdecl task_get_rate_005f7760();
std::uint32_t __cdecl interrupt_count_005f77e0();

extern std::uint8_t connection_log_flag_00f44f49;
extern std::uint32_t assumed_modem_rate_00f56618;

namespace {

constexpr auto tapi_unavailable = ~std::uintptr_t{0};
volatile std::uintptr_t line_get_call_info_00f9cb68;
volatile std::uintptr_t line_get_id_00f9cbb4;
volatile std::uintptr_t line_set_call_params_00f9ccb8;

constexpr std::size_t modem_state = 0;
constexpr std::size_t modem_phase = 4;
constexpr std::size_t terminal_flag = 0x0c;
constexpr std::size_t connection_rate = 0x0d;
constexpr std::size_t maximum_rate = 0x35;
constexpr std::size_t saved_timeouts = 0x81;
constexpr std::size_t saved_comm_mask = 0x95;
constexpr std::size_t call_handle = 0x9d;
constexpr std::size_t event_deadline = 0xa1;
constexpr std::size_t quiet_reporting = 0xa6;
constexpr std::size_t comm_handle = 0xa7;
constexpr std::size_t setup_flag = 0xab;
constexpr std::size_t transfer_windows[] = {0x19, 0x1d};

template<class T>
T read_field(const std::uint8_t* record, std::size_t offset) {
    T value;
    std::memcpy(&value, record + offset, sizeof value);
    return value;
}

template<class T>
void write_field(std::uint8_t* record, std::size_t offset, T value) {
    std::memcpy(record + offset, &value, sizeof value);
}

std::uint8_t* modem_data(void* socket) {
    return read_field<std::uint8_t*>(static_cast<const std::uint8_t*>(socket), 8);
}

bool report_events(void* socket) {
    return modem_data(socket)[quiet_reporting] == 0 || connection_log_flag_00f44f49 != 0;
}

template<class Header>
struct TapiBuffer {
    Header header;
    std::uint8_t payload[0x1000 - sizeof(Header)];
};
NR_ASSERT_LAYOUT_32((sizeof(TapiBuffer<VARSTRING>) == 0x1000 && offsetof(VARSTRING, dwStringOffset) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(TapiBuffer<LINECALLINFO>) == 0x1000 && offsetof(LINECALLINFO, dwRate) == 0x1c), "");
NR_ASSERT_LAYOUT_32((sizeof(COMMTIMEOUTS) == 0x14 && sizeof(HANDLE) == 4), "");

} // namespace

LONG WINAPI tapi_get_call_info_006bff80(HCALL call, LPLINECALLINFO info) {
    const auto address = tapi_export("lineGetCallInfo", line_get_call_info_00f9cb68);
    if (address == tapi_unavailable) return static_cast<LONG>(LINEERR_OPERATIONUNAVAIL);
    return reinterpret_cast<decltype(&::lineGetCallInfoA)>(address)(call, info);
}

LONG WINAPI tapi_get_device_id_006c04ca(HLINE line, DWORD address_id, HCALL call,
                                       DWORD select, LPVARSTRING id, LPCSTR device_class) {
    const auto address = tapi_export("lineGetID", line_get_id_00f9cbb4);
    if (address == tapi_unavailable) return static_cast<LONG>(LINEERR_OPERATIONUNAVAIL);
    return reinterpret_cast<decltype(&::lineGetIDA)>(address)(line, address_id, call, select, id, device_class);
}

LONG WINAPI tapi_set_call_parameters_006c1777(HCALL call, DWORD bearer, DWORD min_rate,
                                              DWORD max_rate, LPLINEDIALPARAMS dial) {
    const auto address = tapi_export("lineSetCallParams", line_set_call_params_00f9ccb8);
    if (address == tapi_unavailable) return static_cast<LONG>(LINEERR_OPERATIONUNAVAIL);
    return reinterpret_cast<decltype(&::lineSetCallParams)>(address)(call, bearer, min_rate, max_rate, dial);
}

void __cdecl set_tapi_state_005c9d00(void* socket, std::uint32_t state) {
    auto* const modem = modem_data(socket);
    write_field(modem, modem_state, state);
    write_field(modem, modem_phase, std::uint32_t{0});
}

void __cdecl set_tapi_phase_005c9d20(void* socket, std::uint32_t phase) {
    write_field(modem_data(socket), modem_phase, phase);
}

void __cdecl set_socket_error_005c2c80(void* socket, std::uint32_t error) {
    if (auto* context = find_socket_context(socket)) write_field(context, 0x1289, error);
}

// 00619150 ignores the supplied size and separates a numeric argument with a space.
void __cdecl format_socket_status_00619150(char* output, std::int32_t, std::int32_t status,
                                          const char* detail) {
    const auto* text = detail ? detail : "";
    const auto* separator = detail && *text >= '0' && *text <= '9' ? " " : "";
    format_006c4a91(output, "@#%d%s%s", status, separator, text);
}

void __cdecl write_context_status_005c2c40(void* context, const char* text) {
    auto* const queue = reinterpret_cast<messageQueue*>(static_cast<std::uint8_t*>(context) + 0x86);
    queue->write(0ul, text);
}

// Server 005C2C00. Format before writing to the embedded report queue.
void __cdecl report_context_status_005c2c00(void* context, std::int32_t status, const char* detail) {
    char text[128];
    format_socket_status_00619150(text, sizeof text, status, detail);
    write_context_status_005c2c40(context, text);
}

void __cdecl write_socket_status_005c2b40(void* socket, const char* text) {
    if (auto* context = find_socket_context(socket)) write_context_status_005c2c40(context, text);
}

void __cdecl report_socket_status_005c2b00(void* socket, std::int32_t status, const char* detail) {
    char text[128];
    format_socket_status_00619150(text, sizeof text, status, detail);
    write_socket_status_005c2b40(socket, text);
}

// Server 005C85D0 clears the line slot before closing the event.
void __cdecl destroy_tapi_connection_005c85d0(void* socket) {
    auto* data = modem_data(socket);
    data[8] = 0;
    write_field(data, 0x99, std::uint32_t{0});
    CloseHandle(read_field<HANDLE>(data, 0xc1));
    write_field(data, 0xc1, static_cast<HANDLE>(nullptr));
}

// Server 005CAA00 keeps the saved settings together and reloads before close.
std::int32_t __cdecl restore_serial_socket_005caa00(void* socket) {
    auto* data = modem_data(socket);
    SetCommTimeouts(read_field<HANDLE>(data, 0x72), reinterpret_cast<COMMTIMEOUTS*>(data + 0x5c));
    if (!SetCommState(read_field<HANDLE>(data, 0x72), reinterpret_cast<DCB*>(data + 0x40)))
        write_field(modem_data(socket), 0, std::uint32_t{4}); // 005CB6A0.
    if (CloseHandle(read_field<HANDLE>(modem_data(socket), 0x72))) return 1;
    auto* reporting_data = modem_data(socket);
    write_field(reporting_data, 0, std::uint32_t{4});
    if (reporting_data[0x71] == 0 || static_cast<volatile std::uint8_t&>(connection_log_flag_00f44f49))
        report_socket_status_005c2b00(socket, 0x413, nullptr);
    return 0;
}

// Server 005CA9D0 reloads the event's record after the restore.
void __cdecl destroy_serial_socket_005ca9d0(void* socket) {
    restore_serial_socket_005caa00(socket);
    auto* data = modem_data(socket);
    data[8] = 0;
    CloseHandle(read_field<HANDLE>(data, 0x8c));
    write_field(data, 0x8c, static_cast<HANDLE>(nullptr));
}

std::int32_t __cdecl set_tapi_timeouts_005ca030(void* socket) {
    auto* const modem = modem_data(socket);
    auto* const saved = reinterpret_cast<COMMTIMEOUTS*>(modem + saved_timeouts);
    if (!GetCommTimeouts(read_field<HANDLE>(modem, comm_handle), saved)) return 0;
    COMMTIMEOUTS replacement{MAXDWORD, 0, 0, 0, 0};
    return SetCommTimeouts(read_field<HANDLE>(modem, comm_handle), &replacement) != 0;
}

void __cdecl restore_tapi_timeouts_005ca0a0(void* socket) {
    auto* const modem = modem_data(socket);
    SetCommTimeouts(read_field<HANDLE>(modem, comm_handle),
                    reinterpret_cast<COMMTIMEOUTS*>(modem + saved_timeouts));
}

std::int32_t __cdecl set_tapi_comm_mask_005ca0c0(void* socket) {
    auto* const modem = modem_data(socket);
    auto* const saved = reinterpret_cast<DWORD*>(modem + saved_comm_mask);
    if (!GetCommMask(read_field<HANDLE>(modem, comm_handle), saved)) return 0;
    return SetCommMask(read_field<HANDLE>(modem, comm_handle), 0) != 0;
}

void __cdecl restore_tapi_comm_mask_005ca100(void* socket) {
    auto* const modem = modem_data(socket);
    SetCommMask(read_field<HANDLE>(modem, comm_handle), read_field<DWORD>(modem, saved_comm_mask));
}

std::int32_t __cdecl read_tapi_call_rate_005ca120(void* socket) {
    TapiBuffer<LINECALLINFO> info{};
    info.header.dwTotalSize = sizeof info;
    auto* const modem = modem_data(socket);
    if (tapi_get_call_info_006bff80(read_field<HCALL>(modem, call_handle), &info.header) != 0) return 0;
    auto rate = assumed_modem_rate_00f56618;
    if (!rate) {
        const auto maximum = read_field<DWORD>(modem, maximum_rate);
        rate = maximum && info.header.dwRate >= maximum ? maximum : info.header.dwRate;
    }
    write_field(modem, connection_rate, rate);
    return 1;
}

std::uint32_t __cdecl tapi_transfer_window_005caa90(std::uint32_t rate, std::uint32_t first,
                                                    std::uint32_t second, std::uint32_t divisor) {
    const auto tick_bits = (static_cast<std::uint32_t>(task_get_rate_005f7760()) / divisor) << 3;
    return ((rate << 3) / (first + second + 9u)) / tick_bits - 15u;
}

namespace {

void finish_call(void* socket) {
    set_tapi_state_005c9d00(socket, 4);
    auto* const modem = modem_data(socket);
    if (read_field<std::uint32_t>(modem, modem_state)) modem[terminal_flag] = 1;
}

void finish_failed_call(void* socket, std::int32_t status) {
    if (report_events(socket)) report_socket_status_005c2b00(socket, status, nullptr);
    set_socket_error_005c2c80(socket, status);
    finish_call(socket);
}

// 005C93EA: only completed serial setup steps are restored on later failure.
bool connect_call(void* socket, HCALL call) {
    auto* modem = modem_data(socket);
    write_field(modem, call_handle, call);
    TapiBuffer<VARSTRING> id{};
    id.header.dwTotalSize = sizeof id;
    const auto old_handle = read_field<HANDLE>(modem, comm_handle);
    if (tapi_get_device_id_006c04ca(0, 0, read_field<HCALL>(modem, call_handle), LINECALLSELECT_CALL,
                                  &id.header, "comm/datamodem") != 0) return false;
    if (old_handle) CloseHandle(old_handle);
    // TAPI supplies the offset of the new handle in the caller's buffer.
    write_field(modem, comm_handle, read_field<HANDLE>(reinterpret_cast<const std::uint8_t*>(&id),
                                                       id.header.dwStringOffset));
    if (set_tapi_timeouts_005ca030(socket) != 1) return false;
    if (set_tapi_comm_mask_005ca0c0(socket) == 1) {
        if (read_tapi_call_rate_005ca120(socket) == 1) {
            modem = modem_data(socket);
            modem[setup_flag] = 1;
            for (const auto offset : transfer_windows) {
                const auto window = tapi_transfer_window_005caa90(read_field<std::uint32_t>(modem, connection_rate),
                    read_field<std::uint32_t>(modem, 0x11), read_field<std::uint32_t>(modem, 0x15), 2);
                write_field(modem, offset, window);
            }
            set_tapi_phase_005c9d20(socket, 3);
            if (report_events(socket)) {
                char text[16];
                format_006c4a91(text, "%d", read_field<std::int32_t>(modem_data(socket), connection_rate));
                report_socket_status_005c2b00(socket, 0x419, text);
            }
            return true;
        }
        restore_tapi_comm_mask_005ca100(socket);
    }
    restore_tapi_timeouts_005ca0a0(socket);
    return false;
}

} // namespace

// 005C9160. The small-state jump table and byte index start at 005C9584 and 005C9598.
void __cdecl dispatch_tapi_call_005c9160(std::uint32_t device, std::uint32_t, void* socket,
                                         std::uint32_t state, std::uint32_t detail, std::uint32_t) {
    switch (state) {
    case LINECALLSTATE_IDLE:
        if (read_field<std::uint32_t>(modem_data(socket), modem_state)) finish_call(socket);
        return;
    case LINECALLSTATE_OFFERING: {
        auto* const modem = modem_data(socket);
        write_field(modem, call_handle, static_cast<HCALL>(device));
        tapi_set_call_parameters_006c1777(device, LINEBEARERMODE_VOICE, 0x5460,
                                         read_field<DWORD>(modem, maximum_rate), nullptr);
        const auto rate = static_cast<std::uint32_t>(task_get_rate_005f7760());
        write_field(modem, event_deadline, interrupt_count_005f77e0() + 2u * rate);
        set_tapi_phase_005c9d20(socket, 1);
        return;
    }
    case LINECALLSTATE_ACCEPTED:
        if (report_events(socket)) report_socket_status_005c2b00(socket, 0x41a, nullptr);
        return;
    case LINECALLSTATE_DIALING:
        if (report_events(socket)) report_socket_status_005c2b00(socket, 0x416, nullptr);
        return;
    case LINECALLSTATE_BUSY:
        finish_failed_call(socket, 0x418);
        return;
    case LINECALLSTATE_CONNECTED:
        if (!connect_call(socket, device)) finish_failed_call(socket, 0x41f);
        return;
    case LINECALLSTATE_DISCONNECTED:
        if (detail == LINEDISCONNECTMODE_NOANSWER && report_events(socket)) {
            report_socket_status_005c2b00(socket, 0x417, nullptr);
        } else if (detail == LINEDISCONNECTMODE_NODIALTONE && report_events(socket)) {
            report_socket_status_005c2b00(socket, 0x415, nullptr);
        }
        if (report_events(socket)) report_socket_status_005c2b00(socket, 0x41c, nullptr);
        if (read_field<std::uint32_t>(modem_data(socket), modem_state)) finish_call(socket);
        return;
    case LINECALLSTATE_UNKNOWN:
        finish_call(socket);
        return;
    default:
        return;
    }
}

} // namespace nr2003::server
