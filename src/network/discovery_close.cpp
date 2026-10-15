#include "discovery_startup.h"

namespace nr2003::network {

void __cdecl close_discovery_sockets_005cc900() {
    const auto last = static_cast<std::int32_t>(static_cast<std::uint32_t>(discovery_socket_count_00f5bb48) - 1);
    if (last >= 0) {
        auto address = reinterpret_cast<std::uintptr_t>(discovery_sockets_00f5a548) + static_cast<std::uint32_t>(last) * 20;
        auto remaining = static_cast<std::uint32_t>(last) + 1;
        do {
            auto* entry = reinterpret_cast<DiscoverySocket*>(address);
            const auto handle = entry->handle;
            if (handle != INVALID_SOCKET) {
                close_native_socket_006c3776(handle);
                entry->handle = INVALID_SOCKET;
            }
            address -= 20;
        } while (--remaining != 0);
    }
    discovery_socket_count_00f5bb48 = 0;
}

void __cdecl end_discovery_005cc790() {
    if (discovery_enabled_00f5bb41 != 0) {
        close_discovery_sockets_005cc900();
        discovery_enabled_00f5bb41 = 0;
    }
}

std::uint16_t __cdecl discovery_port_005c6b20() {
    return static_cast<std::uint16_t>(socket_port_005c7ff0() + 1);
}

}
