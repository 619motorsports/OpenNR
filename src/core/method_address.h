#pragma once
#include "../platform/msvc_alias.h"

#include <cstring>

namespace nr2003::core {

template<class Method>
void* method_address(Method method) {
    NR_ASSERT_LAYOUT_32((sizeof(method) == sizeof(void*)), "Single-inheritance x86 method address");
    void* address;
    std::memcpy(&address, &method, sizeof(address));
    return address;
}

}
