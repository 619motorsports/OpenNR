#include "socket_service.h"

#include <cstring>

namespace nr2003 {
namespace network {

std::uint8_t socket_context_storage_00f0d698[44][0x128D]{};
std::uint8_t (&primary_socket_context_00f0d698)[0x128D] = socket_context_storage_00f0d698[0];
std::uint8_t (&socket_contexts_00f0e925)[43][0x128D] =
    *reinterpret_cast<std::uint8_t (*)[43][0x128D]>(socket_context_storage_00f0d698 + 1);

bool __cdecl next_socket_context_005c2d60(std::uint8_t** context) {
    const auto first = reinterpret_cast<std::uintptr_t>(socket_contexts_00f0e925);
    const auto last = first + 42 * 0x128D;
    auto address = reinterpret_cast<std::uintptr_t>(*context);
    if (address == 0) {
        address = first;
    } else {
        address += 0x128D;
        if (address > last) {
            *context = nullptr;
            return false;
        }
    }
    do {
        *context = reinterpret_cast<std::uint8_t*>(address);
        if (**context != 0) {
            return true;
        }
        address += 0x128D;
    } while (address <= last);
    *context = nullptr;
    return false;
}

void __cdecl find_socket_context_005c3060(SocketObject* object, std::uint8_t** context) {
    SocketObject* associated;
    if (primary_socket_context_00f0d698[0] != 0) {
        std::memcpy(&associated, primary_socket_context_00f0d698 + 9, sizeof(associated));
        if (associated == object) {
            *context = primary_socket_context_00f0d698;
            return;
        }
    }
    *context = nullptr;
    while (next_socket_context_005c2d60(context)) {
        std::memcpy(&associated, *context + 9, sizeof(associated));
        if (associated == object) {
            return;
        }
    }
    *context = nullptr;
    next_socket_context_005c2d60(context);
}

}
}
