#include "context_packets.h"
#include "context_protocol_internal.h"

namespace nr2003::network {

std::uint32_t __cdecl packet_slots_005c34b0(std::uint32_t bytes) {
    return bytes > 4 ? (bytes - 4) >> 4 : 0;
}

std::int32_t __cdecl packet_type_005c3650(const std::uint8_t* packet) {
    const auto word = context_load<std::uint16_t>(packet, 0);
    return word & 1 ? ((word & 0x3E) >> 1) + 1 : 0;
}

std::uint8_t __cdecl context_copy_pending_005c40b0(const std::uint8_t* context) {
    return context[0x11F7];
}

}
