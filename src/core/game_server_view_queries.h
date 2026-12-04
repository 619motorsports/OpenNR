#pragma once
#include <cstdint>

namespace nr2003::core {
// Game-view flags.
extern std::uint8_t game_server_view_guard_00f9cd51;
extern std::uint8_t game_server_view_ready_00f9cd52;
extern std::uint8_t server_messages_enabled_00f9cd85[];
std::uint8_t __cdecl game_server_view_guard_0061d940();
std::uint8_t __cdecl game_server_view_ready_0061d950();
std::uint8_t __cdecl game_server_messages_enabled_00625db0();

// Shared address views include packed DWORD fields.
extern std::uint8_t game_view_gate_00f997c8[];
extern std::uint8_t game_view_gate_00f99a74[];
extern std::uint8_t game_view_gate_00f9caf8[];
extern std::uint8_t game_view_gate_00f78514[];
extern std::uint8_t game_view_gate_00f78a64[];
extern std::uint8_t game_view_gate_00f997b4[];
extern std::uint8_t game_view_gate_00f997ad[];
extern std::uint8_t game_view_countdown_007566ec[];
extern std::uint8_t game_view_receiver_00f9cd58[];
extern std::uint8_t game_view_connection_00f999b3[];
extern std::uint8_t game_view_transition_00f99a2d[];
extern std::uint8_t game_view_first_text_00f997f8[];
extern std::uint8_t game_view_second_text_00f998ba[];
extern std::uint8_t game_view_value_00f9997a[];
extern std::uint8_t game_view_text_00f9997c[];
extern std::uint8_t game_view_option_00f999b2[];
extern std::uint8_t game_view_ready_00f99a28[];
extern std::uint8_t game_view_ready_00f99a27[];

std::uint32_t __cdecl game_server_view_mode_four_006209b0();
std::uint32_t __cdecl game_server_view_connected_0062a210();
std::uint32_t __cdecl game_server_view_transitioning_0062a840();
std::uint32_t __cdecl query_game_server_view_0062a230(
    wchar_t*, wchar_t*, std::uint16_t*, char*, std::uint8_t*);
std::uint32_t __cdecl game_server_view_waiting_0062a2d0();
void __cdecl advance_pending_game_server_view_0061d550();

// Genuine larger providers remain undefined. Their complete native contracts remain unqualified.
void __cdecl transition_game_server_view_0061d560();
void __cdecl flush_game_server_view_0061cfc0();
void __cdecl reset_game_server_view_00629f90();
void __cdecl finish_game_server_view_00620b20();
void __cdecl begin_pending_game_server_view_00626390();
struct GameServerViewReceiver {
    void __thiscall advance_0065ebc0(std::uint32_t, std::uint32_t);
};
}
