#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include "adapter_ipv4.h"

#include <cstring>

namespace nr2003::network {

void __cdecl resolve_host_addresses_005c7b30(void* argument) {
    if (::gethostname(hostname_00f54030, 64) != 0) return;
    auto* host = ::gethostbyname(hostname_00f54030);
    if (host == nullptr || host->h_addr_list == nullptr) return;
    auto* result = static_cast<HostAddressResult*>(argument);
    auto** address = host->h_addr_list;
    std::uint32_t count = 0;
    while (count < 6 && *address != nullptr) {
        u_long value;
        std::memcpy(&value, *address, 4);
        result->addresses[count] = ::ntohl(value);
        ++count;
        ++address;
    }
    result->count = count;
}

std::int32_t __cdecl resolve_hostname_005c7ae0() {
    hostname_00f54030[0] = 0;
    host_addresses_00f48e9c.count = 0;
    auto thread = core::begin_thread_006c737b(resolve_host_addresses_005c7b30, 0, &host_addresses_00f48e9c);
    if (thread != reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(UINT32_MAX))) {
        const auto milliseconds = static_cast<std::uint32_t>(hostname_timeout_00753190) * 1000;
        WaitForSingleObject(thread, milliseconds);
    }
    return static_cast<std::int32_t>(host_addresses_00f48e9c.count);
}

}
