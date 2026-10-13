#include "session_contexts.h"

namespace nr2003::network {

void __cdecl close_primary_context_005c2910(std::uint8_t* context) {
    if (context[0x24] == 0) report_context_005c30f0(context, 0x403, nullptr);
    request_context_close_005c2ce0(context);
}

void __cdecl close_alternative_context_005c2a20(std::uint8_t* context) {
    request_context_close_005c2ce0(context);
    if (connection_log_flag_00f45ed9 != 0)
        report_context_005c30f0(context, 0x403, nullptr);
}

}
