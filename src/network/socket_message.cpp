#include "socket_service.h"
#include "socket_message_literals.h"
#include "core/crt_formatted_output.h"

namespace nr2003 {
namespace network {

// NR2003.exe 00619640, 63 bytes. Capacity is unused; the native empty views remain unresolved.
void __cdecl format_network_message_00619640(char* output, int, int code, const char* detail) {
    const auto* separator = network_message_empty_separator_00f7293d;
    if (detail == nullptr) {
        detail = network_message_null_detail_00f7293c;
    } else {
        const auto first = *reinterpret_cast<const volatile std::int8_t*>(detail);
        if (first >= '0' && first <= '9')
            separator = network_message_space_00756654;
    }
    core::format_006c4f81(output, network_message_format_00756658, code, separator, detail);
}

}
}
