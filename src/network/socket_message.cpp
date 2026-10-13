#include "socket_service.h"

#include <cstdio>

namespace nr2003 {
namespace network {

void __cdecl format_network_message_00619640(char* output, int, int code, const char* detail) {
    if (detail == nullptr) {
        detail = "";
    }
    const auto separator = *detail >= '0' && *detail <= '9' ? " " : "";
    std::sprintf(output, "@#%d%s%s", code, separator, detail);
}

}
}
