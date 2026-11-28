#if defined(NR2003_SERVER_FOREGROUND)

#include "game_main.h"
#include "network/tapi_static_startup.h"
#include "runtime/rts.h"
#include "runtime/rts_startup.h"

namespace nr2003::server {

extern volatile std::uint32_t session_window_mode_0072b328;
extern std::uint8_t server_zero_state_00760000[0x84f000];
const void* startup_integer_methods();

std::uint32_t __cdecl begin_session_window_0060dfd0(std::uint32_t width, std::uint32_t height,
    std::uint32_t format, std::uint32_t mode, std::uint32_t options, std::uint32_t adapter);
void __cdecl prepare_session_profile_00454db0();
std::uint32_t __cdecl begin_session_resources_00582c80();
std::uint32_t __cdecl begin_session_models_00584db0();
std::uint32_t __cdecl begin_session_views_00453190();
std::uint32_t __cdecl save_session_player_00444fc0();
void __cdecl reset_player_targets_0045ab30();
void __cdecl close_session_race_005869c0();
void __cdecl end_session_views_004531a0();
void __cdecl end_session_models_00584ed0();
void __cdecl end_session_resources_00582ce0();
void __cdecl end_session_window_0060e2d0();

std::uint32_t __cdecl initialize_game_session_0043ea00();
void __cdecl end_game_session_stages_0043eac0();

namespace {
template<class T>
volatile T& session_cell(unsigned address) {
    return *reinterpret_cast<volatile T*>(server_zero_state_00760000 + (address - 0x00760000));
}

using ReleaseSessionResource = void (__thiscall*)(void*, std::uint32_t);
}

// Server 004514D0 uses the same named RTS imports as Main.
void __cdecl prepare_session_topics_004514d0() {
    core::SeriesIntegerProfile profile;
    auto& mask = session_cell<std::uint32_t>(0x00897984);
    const auto* description = reinterpret_cast<const char*>(server_zero_state_00760000 + (0x0089d46a - 0x00760000));
    core::construct_profile_005cfd02(&profile.value, nullptr, 0, "SPCC", "topic_mask", description, 2, 2);
    const auto value = mask;
    static_cast<volatile core::SeriesIntegerProfile&>(profile).destination = const_cast<std::uint32_t*>(&mask);
    static_cast<volatile core::SeriesIntegerProfile&>(profile).default_value = value;
    static_cast<volatile core::SeriesIntegerProfile&>(profile).current_value = value;
    static_cast<volatile core::SeriesProfileValue&>(profile.value).table = static_cast<void**>(const_cast<void*>(startup_integer_methods()));
    ::fileChDir(::fileGetHomeDir());
    ::ProfileManager::Load(0, "core.ini");
    profile.value.destroy_005cfcd2();
}

// Server 00463D00 clears the file word even when the close fails.
std::uint32_t __cdecl close_session_profile_file_00463d00() {
    auto& file = session_cell<PapyFile*>(0x008b4a80);
    auto* const open_file = file;
    const bool closed = !open_file || static_cast<int>(::fileClose(open_file)) != 0;
    file = nullptr;
    return closed;
}

// Server 00463B40 reloads the profile object after closing its file.
void __cdecl close_session_profile_resource_00463b40() {
    auto& resource = session_cell<void*>(0x008b4978);
    if (!resource) return;
    close_session_profile_file_00463d00();
    if (auto* const object = resource) {
        auto* const table = *static_cast<void** volatile*>(object);
        reinterpret_cast<ReleaseSessionResource>(table[0])(object, 1);
    }
    resource = nullptr;
}

// Server 004C14F0 uses slot one of the shared resource.
void __cdecl close_session_shared_resource_004c14f0() {
    auto& resource = session_cell<void*>(0x008d0298);
    if (auto* const object = resource) {
        auto* const table = *static_cast<void** volatile*>(object);
        reinterpret_cast<ReleaseSessionResource>(table[1])(object, 1);
        resource = nullptr;
    }
}

// Server 005CF8C0 jumps through the ProfileManager::SetDefaults import.
std::int32_t __cdecl reset_session_profile_defaults_005cf8c0() {
    return static_cast<std::int32_t>(::ProfileManager::SetDefaults());
}

// Server 0043E9F0..0043E9FB.
std::uint32_t __cdecl begin_game_session_0043e9f0() {
    return initialize_game_session_0043ea00() != 0;
}

// Server 0043EA00..0043EA95.
std::uint32_t __cdecl initialize_game_session_0043ea00() {
    const auto mode = session_window_mode_0072b328;
    const volatile auto& configuration = game_configuration_0072b310;
    std::uint32_t width = 800, height = 600;
    if (mode != 0) {
        height = static_cast<std::uint32_t>(configuration.height);
        width = static_cast<std::uint32_t>(configuration.width);
    }
    const auto adapter = static_cast<std::uint32_t>(configuration.adapter);
    const auto option = static_cast<std::uint32_t>(configuration.window_option);
    // Each SETNE replaces only the low byte of the original option word.
    const auto option_high = option & 0xffffff00u;
    const auto option_word = option_high | static_cast<std::uint32_t>(option != 0);
    const auto mode_word = option_high | static_cast<std::uint32_t>(mode != 0);
    const auto format = static_cast<std::uint32_t>(configuration.depth);
    if (begin_session_window_0060dfd0(width, height, format, mode_word, option_word, adapter) != 1)
        return 0;

    prepare_session_profile_00454db0();
    reset_session_profile_defaults_005cf8c0();
    if (begin_session_resources_00582c80() == 1) {
        if (begin_session_models_00584db0() == 1) {
            prepare_session_topics_004514d0();
            if (begin_session_views_00453190() != 0) return 1;
            end_session_models_00584ed0();
        }
        end_session_resources_00582ce0();
    }
    end_session_window_0060e2d0();
    return 0;
}

// Server 0043EAA0..0043EABD.
void __cdecl end_game_session_0043eaa0() {
    save_session_player_00444fc0();
    reset_player_targets_0045ab30();
    close_session_race_005869c0();
    close_session_profile_resource_00463b40();
    close_session_shared_resource_004c14f0();
    end_game_session_stages_0043eac0();
}

// Server 0043EAC0..0043EAD3 is the teardown suffix.
void __cdecl end_game_session_stages_0043eac0() {
    end_session_views_004531a0();
    end_session_models_00584ed0();
    end_session_resources_00582ce0();
    end_session_window_0060e2d0();
}

} // namespace nr2003::server

#else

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

#endif
