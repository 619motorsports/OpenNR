#include "session_contexts.h"
#include "context_protocol_internal.h"
#include "runtime/rts.h"

namespace nr2003::network {

void __cdecl initialize_context_transfers_005c40c0(std::uint8_t* context) {
    const auto index = context_index_005c2e10(context);
    context[0x5DE] = 0;
    const auto storage = reinterpret_cast<std::uintptr_t>(context_transfer_storage_00f45ef0) +
        static_cast<std::uint32_t>(index) * 0xD8U;
    ::ringbufInit(context + 0xB6, 6, 0x24, reinterpret_cast<void*>(storage));
    for (std::size_t slot = 0; slot < 5; ++slot)
        context_store(context, 0x1CA + slot * 0x104, std::uint32_t{0});
    context_store(context, 0x5E7, std::uint32_t{0});
    context[0x5EB] = 0;
    context[0x5EC] = 0;
    context_store(context, 0x11F1, std::uint32_t{0});
    context[0x11F6] = 0;
    context[0x11F7] = 0;
    context[0x11F8] = 0;
}

}
