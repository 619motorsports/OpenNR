#pragma once
#include <cstdint>

namespace nr2003::core {
extern volatile std::uint32_t session_window_mode_0072c328;

std::uint32_t __cdecl begin_game_session_0043e9f0();
std::uint32_t __cdecl initialize_game_session_0043ea00();
void __cdecl end_game_session_0043eaa0();

// Session service boundaries.
std::uint32_t __cdecl begin_session_window_0060e4c0(std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl prepare_session_profile_00454db0();
std::int32_t __cdecl reset_session_profile_defaults_005cfdb0();
std::uint32_t __cdecl begin_session_resources_00583170();
std::uint32_t __cdecl begin_session_models_005852a0();
void __cdecl prepare_session_topics_004514d0();
std::uint32_t __cdecl begin_session_views_00453190();
std::uint32_t __cdecl save_session_player_00444fc0();
void __cdecl close_session_race_00586eb0();
void __cdecl close_session_profile_resource_00463b40();
void __cdecl close_session_shared_resource_004c1590();
void __cdecl end_session_views_004531a0();
void __cdecl end_session_models_005853c0();
void __cdecl end_session_resources_005831d0();
void __cdecl end_session_window_0060e7c0();
}
