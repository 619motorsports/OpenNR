#include "game_session_lifecycle.h"
#include "game_main.h"
#include "../menus/player_target_reset.h"

namespace nr2003::core {
namespace {
std::uint32_t configuration_word(const std::int32_t& value) {
    return *reinterpret_cast<const volatile std::uint32_t*>(&value);
}
}

// Main 0043E9F0..0043E9FB returns a complete zero-or-one DWORD.
std::uint32_t __cdecl begin_game_session_0043e9f0() {
    return initialize_game_session_0043ea00() != 0;
}

// Main 0043EA00..0043EA95. Each failed stage releases only its completed predecessors.
std::uint32_t __cdecl initialize_game_session_0043ea00() {
    const auto mode = session_window_mode_0072c328;
    std::uint32_t width = 800, height = 600;
    if (mode != 0) {
        height = configuration_word(game_configuration_0072c310.height_0072c320);
        width = configuration_word(game_configuration_0072c310.width_0072c31c);
    }
    const auto adapter = configuration_word(game_configuration_0072c310.value_0072c310);
    const auto option = configuration_word(game_configuration_0072c310.option_0072c318);
    const auto option_word = (option & 0xffffff00u) | static_cast<std::uint32_t>(option != 0);
    const auto mode_word = (option & 0xffffff00u) | static_cast<std::uint32_t>(mode != 0);
    const auto format = configuration_word(game_configuration_0072c310.value_0072c324);
    if (begin_session_window_0060e4c0(width, height, format, mode_word, option_word, adapter) != 1) return 0;

    prepare_session_profile_00454db0();
    reset_session_profile_defaults_005cfdb0();
    if (begin_session_resources_00583170() == 1) {
        if (begin_session_models_005852a0() == 1) {
            prepare_session_topics_004514d0();
            if (begin_session_views_00453190() != 0) return 1;
            end_session_models_005853c0();
        }
        end_session_resources_005831d0();
    }
    end_session_window_0060e7c0();
    return 0;
}

// Main 0043EAA0..0043EABD and 0043EAC0..0043EAD3 form one teardown path.
void __cdecl end_game_session_0043eaa0() {
    save_session_player_00444fc0();
    reset_player_targets_0045ab30();
    close_session_race_00586eb0();
    close_session_profile_resource_00463b40();
    close_session_shared_resource_004c1590();
    end_session_views_004531a0();
    end_session_models_005853c0();
    end_session_resources_005831d0();
    end_session_window_0060e7c0();
}
}
