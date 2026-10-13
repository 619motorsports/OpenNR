#pragma once

#include "adapter_discovery.h"

namespace nr2003::core {
HANDLE __cdecl begin_thread_006c737b(void (__cdecl*)(void*), std::uint32_t, void*);
}

namespace nr2003::network {

struct HostAddressResult {
    volatile std::uint32_t count;
    std::uint32_t addresses[6];
};
static_assert(sizeof(HostAddressResult) == 0x1C);
static_assert(offsetof(HostAddressResult, addresses) == 4);
static_assert(offsetof(hostent, h_addr_list) == 0xC);
extern HostAddressResult host_addresses_00f48e9c;
extern char hostname_00f54030[64];
extern std::uint8_t hostname_discovery_00f53ffc;
extern std::uint8_t force_modem_0075318c;
extern std::int32_t hostname_timeout_00753190;
std::int32_t __cdecl resolve_hostname_005c7ae0();
void __cdecl resolve_host_addresses_005c7b30(void*);
void check_ipv4_discovery_data();

}
