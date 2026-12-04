#pragma once

#include <cstdint>

namespace nr2003::server {

std::int32_t __cdecl context_send_available_005c2950(std::uint8_t*);
void __cdecl enqueue_context_packets_005c29d0(std::uint8_t*, std::int32_t, const std::uint8_t*);
void __cdecl set_packet_count_005c3180(std::uint8_t*, std::uint32_t);

void __cdecl context_first_state1_005cd1c0(std::uint8_t*);
void __cdecl context_second_state1_005cd420(std::uint8_t*);
void __cdecl context_first_state2_005cd5d0(std::uint8_t*);
void __cdecl context_second_state2_005cd6f0(std::uint8_t*);
void __cdecl context_first_state3_005cdd20(std::uint8_t*);
void __cdecl context_second_state3_005cdec0(std::uint8_t*);
void __cdecl context_state4_005cdf10(std::uint8_t*);

}
