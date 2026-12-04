#pragma once
#include "game_server_status_packets.h"

namespace nr2003::core {
void __cdecl phase_four_provider_0055c420(std::uint8_t*);
void __cdecl receive_server_model_packet_00545840(std::uint8_t*, std::uint8_t*);
void __cdecl set_server_pending_packet_00546500(std::uint8_t*);
void __cdecl set_server_phase_count_00544ea0(std::uint32_t);
void __cdecl advance_server_phase_three_005464e0();
std::uint8_t __cdecl take_server_phase_messages_00625cf0(std::uint8_t**);

// These native providers and storage views still have no substitute owners.
void __cdecl prepare_server_model_session_004f99b0();
struct ServerModelDecoder {
    std::uint32_t __thiscall decode_extended_005a0390(std::uint8_t*, std::uint32_t rate_bits);
    void __thiscall decode_short_005a0590(std::uint8_t*, std::uint32_t rate_bits);
};
struct ServerModelReceiver {
    std::uint32_t __thiscall receive_extended_005a1740(std::uint8_t*);
    std::uint32_t __thiscall receive_short_005a1810(std::uint8_t*);
};
extern std::uint8_t server_phase_pending_00b8f1f0[];
extern std::uint8_t server_mode_blocked_00c5f419[];
extern std::uint8_t server_mode_first_00c5f425[];
extern std::uint8_t server_mode_second_00c5d37e[];
extern std::uint8_t server_messages_enabled_00f9cd85[];
extern std::uint8_t server_messages_blocked_00f95238[];
extern std::uint8_t server_messages_pending_00f96ea8[];
extern std::uint8_t server_phase_messages_00f96ea9[];
extern char server_message_format_0074c874[7];
}
