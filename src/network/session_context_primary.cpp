#include "context_protected.h"
#include "runtime/rts.h"

namespace nr2003::network {

std::int32_t __cdecl acquire_primary_context_005c2860(std::uint8_t** output) {
    auto* context = primary_socket_context_00f0d698;
    if (context[0] != 0) {
        *output = nullptr;
        return 0;
    }
    initialize_context_record_005c2610(context);
    context[0] = 1;
    set_context_state_005c3480(context, 0);
    *output = context;
    reinterpret_cast<::messageQueue*>(context + 0x86)->init(
        0x200, context_message_storage_00f406d8[0]);
    return 1;
}

}
