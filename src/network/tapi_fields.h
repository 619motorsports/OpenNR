#pragma once
#include "../platform/msvc_alias.h"

#include "tapi_callback.h"
#include <tapi.h>
#include <cstring>

namespace nr2003::network {

NR_ASSERT_LAYOUT_32((offsetof(VARSTRING, dwStringOffset) == 0x14), "");

namespace tapi_field {
constexpr std::size_t state = 0;
constexpr std::size_t phase = 4;
constexpr std::size_t terminal_flag = 0xC;
constexpr std::size_t line_flag = 0xA;
constexpr std::size_t identity_flag = 0xB;
constexpr std::size_t rate = 0xD;
constexpr std::size_t maximum_rate = 0x35;
constexpr std::size_t saved_timeouts = 0x81;
constexpr std::size_t saved_comm_mask = 0x95;
constexpr std::size_t line_handle = 0x99;
constexpr std::size_t call_handle = 0x9D;
constexpr std::size_t event_deadline = 0xA1;
constexpr std::size_t quiet_reporting = 0xA6;
constexpr std::size_t comm_handle = 0xA7;
constexpr std::size_t setup_flag = 0xAB;
constexpr std::size_t purge_flag = 0xAC;
constexpr std::size_t identity_buffer = 0x8F2;
}

// The original modem record is packed; its full layout remains unresolved.
inline std::uint8_t* tapi_data(SocketObject* socket) {
    return reinterpret_cast<std::uint8_t*>(socket->data);
}

template <class Value>
Value read_tapi_field(const std::uint8_t* data, std::size_t offset) {
    Value value;
    std::memcpy(&value, data + offset, sizeof(value));
    return value;
}

template <class Value>
void write_tapi_field(std::uint8_t* data, std::size_t offset, Value value) {
    std::memcpy(data + offset, &value, sizeof(value));
}

inline bool report_tapi_events(SocketObject* socket) {
    return tapi_data(socket)[tapi_field::quiet_reporting] == 0 || connection_log_flag_00f45ed9 != 0;
}

}
