#pragma once

#include "socket_startup.h"

namespace nr2003::network {

std::uint8_t* __cdecl primary_context_005c2d50();
std::int32_t __cdecl context_state_005c2d40(const std::uint8_t*);
std::int32_t __cdecl context_mode_005c2d20(const std::uint8_t*);
std::int32_t __cdecl background_count_005f7cb0();
std::uint32_t __cdecl count16_005cebe0(std::uint32_t);
std::uint32_t __cdecl count10_005cebb0(std::uint32_t);
std::int32_t __cdecl difference16_005cebc0(std::uint32_t, std::uint32_t);
std::int32_t __cdecl difference10_005ceb90(std::uint32_t, std::uint32_t);
std::int32_t __cdecl communication_query_005c3220();
void __cdecl primary_first_tick_005cd4b0();
void __cdecl primary_second_tick_005cd520();
void __cdecl alternative_first_tick_005cd590();
void __cdecl alternative_second_tick_005cd620();

void __cdecl poll_first_tick_005ccb40();
void __cdecl poll_second_tick_005cced0();
void __cdecl context_first_state1_005cd6b0(std::uint8_t*);
void __cdecl context_second_state1_005cd910(std::uint8_t*);
void __cdecl context_first_state2_005cdac0(std::uint8_t*);
void __cdecl context_second_state2_005cdbe0(std::uint8_t*);
void __cdecl context_first_state3_005ce210(std::uint8_t*);
void __cdecl context_second_state3_005ce3b0(std::uint8_t*);
void __cdecl context_state4_005ce400(std::uint8_t*);

void check_communication_primitives();

}
