#include "context_protocol.h"

namespace nr2003::network {

void __cdecl report_context_005c30f0(std::uint8_t* context, int code, const char* detail) {
    char message[128];
    format_network_message_00619640(message, 128, code, detail);
    append_socket_report_005c3130(context, message);
}

}
