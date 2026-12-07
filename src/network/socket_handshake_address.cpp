#include "../platform/ptr32.h"
#include "socket_handshake.h"
#include <intrin.h>

namespace nr2003::network {

// NR2003.exe 005C7050, 95 bytes. Native byte comparison requires DF clear.
bool __cdecl socket_address_exists_005c7050(const sockaddr*, std::uint32_t) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word length = homes[1];
    const Word address = homes[0];
    const Word base = nr::platform::ptr_to_u32(socket_data_storage_00f48eb8);
    for (Word index = 0; index < 42; ++index) {
        const Word data = base + index * 0x42fu;
        if (*reinterpret_cast<const volatile std::uint8_t*>(data + 0xf4u) == 0) continue;
        if (*reinterpret_cast<const volatile std::uint8_t*>(data + 0xf5u) == 0) continue;
        const auto state = *reinterpret_cast<const volatile std::int32_t*>(data);
        if (state <= 1) {
            if (state != 1) continue;
            if (*reinterpret_cast<const volatile std::int32_t*>(data + 4u) <= 0) continue;
        }
        bool equal = true;
        for (Word offset = 0; offset != length; ++offset) {
            const auto stored = *reinterpret_cast<const volatile std::uint8_t*>(data + 0xc8u + offset);
            const auto incoming = *reinterpret_cast<const volatile std::uint8_t*>(address + offset);
            if (stored != incoming) { equal = false; break; }
        }
        if (equal) return true;
    }
    return false;
}

}
