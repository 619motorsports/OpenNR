#pragma once

#include "context_packets.h"

namespace nr2003::network {

// The latency getter returns its second quotient in x87 ST(0).
double __cdecl context_latency_005c32d0(std::uint8_t*);
void __cdecl rewind_transfer_005c3ff0(std::uint8_t*, std::uint8_t*);
void __cdecl acknowledge_transfer_position_005c4010(std::uint8_t*, std::uint8_t*, std::uint32_t);
void __cdecl advance_context_copy_005c4040(std::uint8_t*, std::uint32_t);
void __cdecl receive_transfer_ack_005c3de0(std::uint8_t*, std::uint8_t, std::uint32_t, std::uint8_t);
void __cdecl receive_transfer_bytes_005c3bb0(std::uint8_t*, std::uint8_t, std::uint8_t,
    std::uint32_t, std::uint32_t, const std::uint8_t*);
void check_context_transfer_primitives();

}
