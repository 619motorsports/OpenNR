#pragma once

#include "context_protocol.h"

namespace nr2003::network {

std::uint32_t __cdecl context_send_capacity_005c31a0(std::uint8_t*);
std::uint32_t __cdecl context_receive_size_005c31e0(std::uint8_t*);
std::uint32_t __cdecl packet_slots_005c34b0(std::uint32_t);
std::int32_t __cdecl packet_type_005c3650(const std::uint8_t*);
std::uint32_t __cdecl reserve_context_slots_005c3ec0(std::uint8_t*);
std::uint32_t __cdecl context_transfer_slots_005c3f00(std::uint8_t*);
std::uint8_t __cdecl context_copy_pending_005c40b0(const std::uint8_t*);
void __cdecl read_context_address_005c3410(std::uint8_t*, std::uint8_t*);

void __cdecl update_transfer_timeout_005c3f60(std::uint8_t*, std::uint8_t*);
void __cdecl receive_context_transfer_005c3b30(std::uint8_t*, std::uint8_t*, std::int32_t);
void __cdecl set_background_count_005f7d00(std::int32_t);
void check_context_packet_primitives();

}
