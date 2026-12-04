#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include "discovery_configuration.h"
#include "tapi_fields.h"

namespace nr2003::network {

std::int32_t __cdecl resolve_discovery_host_005c8120(std::uint32_t* output, const char* text) {
    auto* host = ::gethostbyname(text);
    if (host != nullptr) {
        auto** list = host->h_addr_list;
        if (list != nullptr) {
            const auto* address = *list;
            if (address != nullptr) {
                const auto value = read_tapi_field<std::uint32_t>(reinterpret_cast<const std::uint8_t*>(address), 0);
                *output = host_native_long_006c37c4(value);
                return 1;
            }
        }
    }
    *output = 0;
    return 0;
}

}
