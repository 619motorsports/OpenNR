#include "discovery_startup.h"

namespace nr2003::network {

std::int32_t __cdecl create_discovery_socket_005cc940(DiscoverySocket* entry) {
    const auto family = entry->address.sa_family;
    const auto handle = create_native_socket_006c378e(family, 2, family == 2 ? 17 : 1000);
    entry->handle = handle;
    if (handle == INVALID_SOCKET) return 0;
    const std::uint32_t route = 1;
    if ((family == 6 || set_native_socket_option_006c3788(handle, 0xFFFF, 0x10, reinterpret_cast<const char*>(&route), 4) == 0) &&
        bind_native_socket_006c3782(handle, &entry->address, 16) == 0) {
        const auto bound_handle = entry->handle;
        u_long nonblocking = 1;
        if (ioctl_native_socket_006c377c(bound_handle, static_cast<long>(0x8004667E), &nonblocking) == 0) {
            const std::uint32_t broadcast = 1;
            if (set_native_socket_option_006c3788(bound_handle, 0xFFFF, 0x20, reinterpret_cast<const char*>(&broadcast), 4) != -1)
                return 1;
        }
    }
    close_native_socket_006c3776(entry->handle);
    entry->handle = INVALID_SOCKET;
    return 0;
}

}
