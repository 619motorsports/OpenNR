#include "../platform/msvc_alias.h"
#include <cstdint>

namespace {
using TaskHandler = void (__cdecl*)(std::uint32_t);
constexpr unsigned command_count = 111;

// Main 00752370 and Server 007513D8: flags match row for row; callbacks do not.
constexpr std::uint32_t command_flags[] = {
    0x00001, 0x09008, 0x00008, 0x09008, 0x09008, 0x09008, 0x09008, 0x09008,
    0x09008, 0x09008, 0x09008, 0x09008, 0x09008, 0x09008, 0x09008, 0x09008,
    0x09008, 0x09008, 0x09008, 0x09008, 0x09008, 0x09008, 0x09008, 0x00008,
    0x00008, 0x00008, 0x09008, 0x09008, 0x00008, 0x00008, 0x00008, 0x00008,
    0x00008, 0x00008, 0x00008, 0x00008, 0x00008, 0x00008, 0x00008, 0x00008,
    0x00008, 0x00008, 0x00008, 0x00008, 0x00008, 0x00008, 0x00008, 0x00008,
    0x00008, 0x00008, 0x09008, 0x09008, 0x09008, 0x09008, 0x09008, 0x09008,
    0x00001, 0x01200, 0x09240, 0x00001, 0x49241, 0x49249, 0x49249, 0x49249,
    0x49249, 0x49249, 0x09201, 0x09201, 0x09201, 0x09201, 0x09201, 0x09201,
    0x09201, 0x09201, 0x09201, 0x09201, 0x09201, 0x09201, 0x09201, 0x09201,
    0x09201, 0x09201, 0x09200, 0x01000, 0x09000, 0x09000, 0x09000, 0x01000,
    0x00200, 0x00200, 0x01000, 0x01000, 0x09000, 0x01000, 0x09000, 0x01000,
    0x01000, 0x09000, 0x00200, 0x00200, 0x00200, 0x01200, 0x00001, 0x00001,
    0x09200, 0x09200, 0x01000, 0x01000, 0x01000, 0x49249, 0x09008,
};
NR_ASSERT_LAYOUT_32((sizeof(command_flags) / sizeof(*command_flags) == command_count), "");

bool command_enabled(std::uint32_t command, std::int32_t phase) {
    const auto bit = (3u * static_cast<std::uint32_t>(phase)) & 31u;
    return (command_flags[command] & (std::uint32_t{1} << bit)) != 0;
}
} // namespace

#if !defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::core {
std::int32_t __cdecl game_background_phase_0055a5a0();
void __cdecl set_chassis_force_feedback_enabled_00550270(std::uint8_t);
// Required Main bindings for the callback column at 00752374; no missing rows may be null.
extern TaskHandler const game_task_update_callbacks_00752374[command_count];

// Main 005BB010, command 66.
void __cdecl apply_chassis_force_feedback_005bb010(std::uint32_t payload) {
    set_chassis_force_feedback_enabled_00550270(*reinterpret_cast<const std::uint8_t*>(payload));
}

// NR2003.exe 005BAD80. The request initializer supplies the command index.
void __cdecl dispatch_game_task_update_005bad80(std::uint32_t command, std::uint32_t payload) {
    if (command_enabled(command, game_background_phase_0055a5a0()))
        game_task_update_callbacks_00752374[command](payload);
}
} // namespace nr2003::core

#else
namespace nr2003::server {
std::int32_t __cdecl game_background_phase_0055a0b0();
void __cdecl set_chassis_force_feedback_enabled_0054fd80(std::uint8_t);
// Required Server bindings for the callback column at 007513DC.
extern TaskHandler const game_task_update_callbacks_007513dc[command_count];

// Server 005BAB20, command 66.
void __cdecl apply_chassis_force_feedback_005bab20(std::uint32_t payload) {
    set_chassis_force_feedback_enabled_0054fd80(*reinterpret_cast<const std::uint8_t*>(payload));
}

// server.exe 005BA890.
void __cdecl dispatch_game_task_update_005ba890(std::uint32_t command, std::uint32_t payload) {
    if (command_enabled(command, game_background_phase_0055a0b0()))
        game_task_update_callbacks_007513dc[command](payload);
}
} // namespace nr2003::server
#endif
