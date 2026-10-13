#pragma once

#include "context_protocol.h"
#include <cstring>

namespace nr2003::network {

template<class T> inline T context_load(const std::uint8_t* context, std::size_t offset) {
    T value;
    std::memcpy(&value, context + offset, sizeof(value));
    return value;
}
template<class T> inline void context_store(std::uint8_t* context, std::size_t offset, T value) {
    std::memcpy(context + offset, &value, sizeof(value));
}
inline std::int32_t context_add(std::uint8_t* context, std::size_t offset, std::uint32_t addend) {
    auto value = context_load<std::uint32_t>(context, offset) + addend;
    context_store(context, offset, value);
    return static_cast<std::int32_t>(value);
}
inline SocketObject* context_socket(const std::uint8_t* context) {
    return context_load<SocketObject*>(context, 9);
}
inline void copy_close_timeout(std::uint8_t* context) {
    context_store(context, 0x15, context_load<std::uint32_t>(context, 0x11));
}
inline bool context_reports(const std::uint8_t* context) {
    return !alternative_context_005c2e00(context) || connection_log_flag_00f45ed9 != 0;
}

}
