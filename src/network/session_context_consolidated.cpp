#include "session_contexts.h"
#include "context_protocol_internal.h"
#include "runtime/rts.h"
#include "context_protected.h"

// === src/network/session_context_primitives.cpp ===
namespace nr2003::network {

void __cdecl release_primary_context_005c28c0(std::uint8_t* context) {
    context[0] = 0;
    context_store(context, 9, std::uint32_t{0});
}

void __cdecl release_alternative_context_005c29d0(std::uint8_t* context) {
    context[0] = 0;
    context_store(context, 9, std::uint32_t{0});
}

void __cdecl request_context_close_005c2ce0(std::uint8_t* context) {
    context[0x24] = 1;
}

}

// === src/network/session_context_acquire.cpp ===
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

// === src/network/session_context_close.cpp ===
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

// === src/network/session_context_transfers.cpp ===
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

// === src/network/session_context_primary.cpp ===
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
