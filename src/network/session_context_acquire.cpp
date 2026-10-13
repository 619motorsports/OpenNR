#include "session_contexts.h"
#include "context_protocol_internal.h"
#include "runtime/rts.h"

namespace nr2003::network {

std::int32_t __cdecl acquire_alternative_context_005c2940(std::uint8_t** output) {
    for (std::size_t index = 1; index < 44; ++index) {
        auto* context = socket_context_storage_00f0d698[index];
        if (context[0] != 0) continue;
        initialize_context_record_005c2610(context);
        context[0] = 1;
        context_store(context, 9, std::uint32_t{0});
        set_context_state_005c3480(context, 0);
        *output = context;
        reinterpret_cast<::messageQueue*>(context + 0x86)->init(
            0x200, context_message_storage_00f406d8[index]);
        return 1;
    }
    *output = nullptr;
    return 0;
}

}
