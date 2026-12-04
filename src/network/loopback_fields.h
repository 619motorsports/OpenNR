#pragma once
#include "loopback.h"

namespace nr2003::network {
template<class T>
T volatile& loopback_field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
}
