#pragma once
#include "serial_transport.h"

namespace nr2003::network {
template<class T>
T volatile& serial_field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
}
