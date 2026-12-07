#include "../platform/ptr32.h"
#include "socket_address.h"
#include "internet_client_fields.h"
#include <intrin.h>

// === src/network/socket_address_lookup.cpp ===
namespace nr2003::network {
// Main 005C5130, 164 bytes. WORD comparisons require DF clear.
bool __cdecl find_socket_adapter_005c5130(std::int32_t*, const std::uint8_t*) {
    using Word = std::uint32_t;
    auto* const home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto address = home[1];
    const auto family = client_field<Word>(reinterpret_cast<void*>(address), 0);
    Word found = 0;
    bool matched = false;
    if (family == 0) {
        const auto count = static_cast<std::int32_t>(
            client_field<Word>(&ipv4_count_00f542d0, 0));
        auto record = nr::platform::ptr_to_u32(ipv4_records_00f48490);
        const auto incoming = address + 4u;
        while (static_cast<std::int32_t>(found) < count) {
            const auto stored = client_field<Word>(reinterpret_cast<void*>(record), 0);
            const auto value = client_field<Word>(reinterpret_cast<void*>(incoming), 0);
            if (stored == value) {
                matched = true;
                break;
            }
            ++found;
            record += 0x119u;
        }
    } else if (family == 1) {
        const auto count = static_cast<std::int32_t>(
            client_field<Word>(&ipx_count_00f542d8, 0));
        if (count > 0) {
            home[1] = address + 4u;
            auto record = nr::platform::ptr_to_u32(ipx_records_00f48b98);
            do {
                const auto incoming = home[1];
                Word offset = 0;
                do {
                    const auto stored = client_field<std::uint16_t>(reinterpret_cast<void*>(record), offset);
                    const auto value = client_field<std::uint16_t>(reinterpret_cast<void*>(incoming), offset);
                    if (stored != value)
                        break;
                    offset += 2u;
                } while (offset != 10u);
                if (offset == 10u) {
                    matched = true;
                    break;
                }
                ++found;
                record += 0x12bu;
            } while (static_cast<std::int32_t>(found) < count);
        }
    }
    const auto output = home[0];
    client_field<Word>(reinterpret_cast<void*>(output), 0) = matched ? found : 0u;
    return matched;
}
}

// === src/network/socket_address_data.cpp ===
namespace nr2003::network {

char ipv4_address_format_007538c4[15] = "%d.%d.%d.%d:%d";
char ipx_address_format_007538d4[9] = "%s-%s:%d";

}
