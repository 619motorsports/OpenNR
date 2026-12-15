#pragma once

#include "context_protocol.h"
#ifndef _WIN32
#include "../platform/ptr32.h"
#include <type_traits>
#endif
#include <cstring>

namespace nr2003::network {

template<class T> inline T context_load(const std::uint8_t* context, std::size_t offset) {
#ifndef _WIN32
    if constexpr (std::is_pointer_v<T>) {
        std::uint32_t token = 0;
        std::memcpy(&token, context + offset, sizeof(token));
        return nr::platform::u32_to_ptr<std::remove_pointer_t<T>>(token);
    }
#endif
    T value;
    std::memcpy(&value, context + offset, sizeof(value));
    return value;
}
template<class T> inline void context_store(std::uint8_t* context, std::size_t offset, T value) {
#ifndef _WIN32
    if constexpr (std::is_pointer_v<T>) {
        const std::uint32_t token = nr::platform::ptr_to_u32(value);
        std::memcpy(context + offset, &token, sizeof(token));
        return;
    }
#endif
    std::memcpy(context + offset, &value, sizeof(value));
}
inline std::int32_t context_add(std::uint8_t* context, std::size_t offset, std::uint32_t addend) {
    auto value = context_load<std::uint32_t>(context, offset) + addend;
    context_store(context, offset, value);
    return static_cast<std::int32_t>(value);
}

#pragma pack(push, 1)
struct ContextFloat { float value; };
#pragma pack(pop)

inline long double context_decay(const std::uint8_t* context, std::size_t offset, std::int32_t divisor) {
    const auto& average = reinterpret_cast<const volatile ContextFloat*>(context + offset)->value;
    const auto drop = static_cast<long double>(average) / divisor;
    return static_cast<long double>(average) - drop;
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
