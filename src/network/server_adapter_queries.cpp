#include "server_activation.h"
#include "address_enumeration.h"
#include <intrin.h>

namespace nr2003::network {

// NR2003.exe 005C7D80 and 005C7EA0, 27 bytes each. Counts remain signed and unclamped.
std::int32_t __cdecl ipv4_adapter_count_005c7d80() {
    if (client_field<std::uint8_t>(&network_started_00f542cc, 0) != 0
        && client_field<std::uint8_t>(&ipv4_ready_00f542cd, 0) != 0) {
        return client_field<std::int32_t>(&ipv4_count_00f542d0, 0);
    }
    return 0;
}

std::int32_t __cdecl ipx_adapter_count_005c7ea0() {
    if (client_field<std::uint8_t>(&network_started_00f542cc, 0) != 0
        && client_field<std::uint8_t>(&ipx_ready_00f542d4, 0) != 0) {
        return client_field<std::int32_t>(&ipx_count_00f542d8, 0);
    }
    return 0;
}

// NR2003.exe 005C7E20..005C7E63. The signed bound also admits negative indices.
__declspec(noinline) void __cdecl copy_ipv4_adapter_005c7e20(void*, std::int32_t) {
    const auto* home = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    if (*static_cast<const volatile std::uint8_t*>(&network_started_00f542cc) != 0
        && *static_cast<const volatile std::uint8_t*>(&ipv4_ready_00f542cd) != 0) {
        const auto index = static_cast<std::int32_t>(home[1]);
        if (index < *static_cast<const volatile std::int32_t*>(&ipv4_count_00f542d0)) {
            const auto output = home[0];
            const auto source = reinterpret_cast<std::uintptr_t>(ipv4_records_00f48490)
                + static_cast<std::uint32_t>(index) * 0x119u;
            *reinterpret_cast<volatile std::uint32_t*>(output) =
                *reinterpret_cast<const volatile std::uint32_t*>(source);
            return;
        }
    }
    const auto output = home[0];
    *reinterpret_cast<volatile std::uint32_t*>(output) = 0;
}

// NR2003.exe 005C7F80..005C7FE7. Preserve overlapping DWORD/WORD access order.
__declspec(noinline) void __cdecl copy_ipx_adapter_005c7f80(void*, std::int32_t) {
    const auto* home = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    if (*static_cast<const volatile std::uint8_t*>(&network_started_00f542cc) != 0
        && *static_cast<const volatile std::uint8_t*>(&ipx_ready_00f542d4) != 0) {
        const auto index = static_cast<std::int32_t>(home[1]);
        if (index < *static_cast<const volatile std::int32_t*>(&ipx_count_00f542d8)) {
            const auto source = reinterpret_cast<std::uintptr_t>(ipx_records_00f48b98)
                + static_cast<std::uint32_t>(index) * 0x12Bu;
            const auto output = home[0];
            *reinterpret_cast<volatile std::uint32_t*>(output) =
                *reinterpret_cast<const volatile std::uint32_t*>(source);
            *reinterpret_cast<volatile std::uint32_t*>(output + 4u) =
                *reinterpret_cast<const volatile std::uint32_t*>(source + 4u);
            *reinterpret_cast<volatile std::uint16_t*>(output + 8u) =
                *reinterpret_cast<const volatile std::uint16_t*>(source + 8u);
            return;
        }
    }
    const auto output = home[0];
    const auto source = reinterpret_cast<std::uintptr_t>(empty_adapter_ipx_006f7958);
    const auto first = *reinterpret_cast<const volatile std::uint32_t*>(source);
    const auto second = *reinterpret_cast<const volatile std::uint32_t*>(source + 4u);
    *reinterpret_cast<volatile std::uint32_t*>(output) = first;
    const auto last = *reinterpret_cast<const volatile std::uint16_t*>(source + 8u);
    *reinterpret_cast<volatile std::uint32_t*>(output + 4u) = second;
    *reinterpret_cast<volatile std::uint16_t*>(output + 8u) = last;
}

}
