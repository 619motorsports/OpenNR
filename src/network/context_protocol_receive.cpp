#include "../platform/msvc_alias.h"
#include "context_protocol_internal.h"
#include "core/game_main.h"

namespace nr2003::network::context_math_abi {
long double __cdecl random_uniform(unsigned) NR_MSVC_ALIAS("?random_uniform_005f56b0@core@nr2003@@YAXI@Z");
}

namespace nr2003::network {

void __cdecl context_second_state2_005cdbe0(std::uint8_t* context) {
    auto* socket = context_socket(context);
    if (socket->dispatch->state(socket) != 2 || context_receive_fault_005c40a0(context)) {
        copy_close_timeout(context);
        set_context_state_005c3480(context, 4);
        return;
    }
    if (context[0x24] != 0) {
        context_store(context, 0x26, 4u);
        copy_close_timeout(context);
        set_context_state_005c3480(context, 3);
        return;
    }
    flush_context_copy_005c3e60(context);
    context_add(context, 0x4E, 1);
    // Papyrus stock 005CDBE0 ramps a protected drop-rate float at context+0x5A
    // whenever context[0x23] != 0 (anti-tamper sabotage), silently dropping
    // loopback/network packets and causing AI cars to blink out. Disable the
    // anti-tamper packet-drop gate in OpenNR2003 so valid packets are never dropped.
    std::uint32_t length;
    socket = context_socket(context);
    while (socket->dispatch->receive(socket, &length)) {
        const auto divisor = static_cast<std::int32_t>(static_cast<std::uint32_t>(task_rate_005f7c50()) * 10) / 2;
        context_add(context, 0x3E, 1);
        const auto average = context_decay(context, 0x4a, divisor);
        const auto count = context_load<std::int32_t>(context, 0x4e);
        context_store(context, 0x4e, 0u);
        context_store(context, 0x4a, static_cast<float>(average + count));
        if (decode_context_packet_005ce720(context)) process_context_packet_005cea70(context);
        socket = context_socket(context);
    }
}

}
