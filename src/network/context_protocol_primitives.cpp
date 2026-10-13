#include "context_protocol_internal.h"

namespace nr2003::network {

std::int32_t __cdecl server_count_005f7cc0() {
    return core::task_signals_007559b8.counter_c0;
}

std::int32_t __cdecl context_mode_005c2d20(const std::uint8_t* context) {
    auto* socket = context_socket(context);
    if (socket == nullptr) return 0;
    std::int32_t mode;
    std::memcpy(&mode, socket, 4);
    return mode;
}

void __cdecl set_context_phase_005c34a0(std::uint8_t* context, std::int32_t phase) {
    context_store(context, 5, phase);
}

void __cdecl set_context_error_005c3160(std::uint8_t* context, std::int32_t error) {
    context_store(context, 0x1289, error);
}

void __cdecl set_packet_count_005c3670(std::uint8_t* packet, std::uint32_t count) {
    if (count == 0) {
        packet[0] &= 0xFE;
        return;
    }
    auto word = context_load<std::uint16_t>(packet, 0) | 1u;
    word ^= ((count * 2 - 1) ^ word) & 0x3E;
    context_store(packet, 0, static_cast<std::uint16_t>(word));
}

// Both original leaves contain only XOR AL,AL and RET.
bool __cdecl context_send_fault_005c4090(std::uint8_t*) { return false; }
bool __cdecl context_receive_fault_005c40a0(std::uint8_t*) { return false; }

}
