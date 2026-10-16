#pragma once
#include "transport_client.h"

namespace nr2003::network {
template<class T> __forceinline volatile T& client_field(void* base, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base) + offset);
}
}
