#include "server_activation.h"
#include "address_enumeration.h"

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

// NR2003.exe 005C7E20, 68 bytes. The native signed bound also admits negative indices.
__declspec(noinline) void __cdecl copy_ipv4_adapter_005c7e20(void*, std::int32_t) {
    void* output;
    if (client_field<std::uint8_t>(&network_started_00f542cc, 0) != 0
        && client_field<std::uint8_t>(&ipv4_ready_00f542cd, 0) != 0) {
        std::int32_t index;
        __asm {
            mov ecx, dword ptr [ebp + 0Ch]
            mov index, ecx
        }
        if (index < client_field<std::int32_t>(&ipv4_count_00f542d0, 0)) {
            __asm {
                mov eax, dword ptr [ebp + 8]
                mov output, eax
            }
            client_field<std::uint32_t>(output, 0) = client_field<std::uint32_t>(ipv4_records_00f48490,
                static_cast<std::uint32_t>(index) * 0x119u);
            return;
        }
    }
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov output, eax
    }
    client_field<std::uint32_t>(output, 0) = 0;
}

// NR2003.exe 005C7F80, 104 bytes. Preserve ordered overlapping DWORD/WORD accesses.
__declspec(noinline) void __cdecl copy_ipx_adapter_005c7f80(void*, std::int32_t) {
    void* output;
    if (client_field<std::uint8_t>(&network_started_00f542cc, 0) != 0
        && client_field<std::uint8_t>(&ipx_ready_00f542d4, 0) != 0) {
        std::int32_t index;
        __asm {
            mov eax, dword ptr [ebp + 0Ch]
            mov index, eax
        }
        if (index < client_field<std::int32_t>(&ipx_count_00f542d8, 0)) {
            auto* source = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(ipx_records_00f48b98)
                + static_cast<std::uint32_t>(index) * 0x12Bu);
            __asm {
                mov eax, dword ptr [ebp + 8]
                mov output, eax
            }
            client_field<std::uint32_t>(output, 0) = client_field<std::uint32_t>(source, 0);
            client_field<std::uint32_t>(output, 4) = client_field<std::uint32_t>(source, 4);
            client_field<std::uint16_t>(output, 8) = client_field<std::uint16_t>(source, 8);
            return;
        }
    }
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov output, eax
    }
    auto* source = const_cast<std::uint8_t*>(empty_adapter_ipx_006f7958);
    const auto first = client_field<std::uint32_t>(source, 0);
    const auto second = client_field<std::uint32_t>(source, 4);
    client_field<std::uint32_t>(output, 0) = first;
    const auto last = client_field<std::uint16_t>(source, 8);
    client_field<std::uint32_t>(output, 4) = second;
    client_field<std::uint16_t>(output, 8) = last;
}

}
