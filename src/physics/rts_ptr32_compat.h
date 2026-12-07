#pragma once

#include <cstdint>
#ifndef _WIN32
#include "../platform/ptr32.h"
#endif

namespace nr::physics {

inline std::uint32_t rts_ptr_to_u32(const volatile void* ptr) {
#ifdef _WIN32
    return reinterpret_cast<std::uint32_t>(const_cast<const void*>(ptr));
#else
    return nr::platform::ptr_to_u32(const_cast<const void*>(ptr));
#endif
}

template <typename T = void>
inline T* rts_u32_to_ptr(std::uint32_t token) {
#ifdef _WIN32
    return reinterpret_cast<T*>(static_cast<std::uintptr_t>(token));
#else
    return nr::platform::u32_to_ptr<T>(token);
#endif
}

} // namespace nr::physics
