#include "game_main.h"
#include "application.h"
#include "profile_series.h"
#include "series_profiles.h"
#include "crt_strings.h"
#include "../physics/track_initialization.h"

namespace nr2003::core {

using nr::physics::track_constant_006ea4b0;

char game_text_0072c4f8[] = "main";
char game_text_0072c500[] = "core.ini";
char game_text_0072c50c[] = "-freezeanims";
char game_text_0072c51c[] = "app.ini";
char game_text_0072c524[] = "-nointro";
char game_text_0072c530[] = "intro.bik";
char game_text_0072c53c[] = "NR2003";
char game_text_0072c544[] = "NR2003";
char game_text_0072c54c[] = "rendserv.dll";
char game_text_0072c55c[] = "app.ini";
char game_text_0072c564[] = "core.ini";
char game_text_0072c570[] = "config.exe \"";
char game_text_0072c57e[] = "\"";
char game_text_0072c580[] = "config.exe";
char game_text_0072c58c[] = "main";

namespace {

bool game_expired() {
    std::uint16_t status;
    // Compare the RTS result in ST(0) without rounding it to memory.
    __asm {
        call seconds_past_expiration_005cfdaa
        fcomp qword ptr [track_constant_006ea4b0]
        fnstsw ax
        mov status, ax
    }
    return (status & 0x4100u) == 0;
}

template <std::size_t N>
bool matches_flag(const char* argument, const char (&flag)[N]) {
    for (std::size_t i = 0; i < N; ++i) {
        if (argument[i] != flag[i]) return false;
    }
    return true;
}

bool dedicated_mode() {
    return static_cast<std::uint8_t>(mode_0056e2b0()) != 0;
}

} // namespace

// Main 0043E5A0..0043E978.
std::uint32_t __cdecl game_main_0043e5a0(std::int32_t count, char** arguments) {
    auto& state = static_cast<volatile GameMainState&>(game_main_state_00894ce4);
    auto& configuration = static_cast<volatile GameConfiguration&>(game_configuration_0072c310);
    state.arguments = arguments;
    state.argument_count = count;
    if (game_expired()) return 0xbeeff00d;

    test_stack_usage_begin_005cfda4(game_text_0072c4f8, 0x7c00);
    task_begin_005f8000();
    std::uint32_t seed;
    do {
        seed = static_cast<std::uint32_t>(rdtsc_005cfcfc());
    } while (seed == 0);
    seed_random_005f5650(static_cast<std::int32_t>(seed), 0);

    bool ran = false;
    if (libfile_begin_005cfd9e()) {
        bool freeze = false;
        if (file_change_directory_005cfd14(file_home_directory_005cfd1a())) {
            load_profile_005cfd26(0, game_text_0072c500);
            if (dedicated_mode()) {
                if (value_005007f0() == 0) set_value_005007d0(0x200);
                freeze = true;
            }
            if (count > 1) {
                const auto* values = state.arguments;
                for (std::int32_t i = 0; i < count; ++i) {
                    if (matches_flag(values[i], game_text_0072c50c)) {
                        freeze = true;
                        break;
                    }
                }
            }
            load_profile_005cfd26(10, game_text_0072c51c);
        }

        const auto adapter = configuration.value_0072c310;
        bool use_display = false;
        if (adapter >= 0) {
            const auto depth = desktop_depth_005d3390();
            use_display = configuration.desktop_depth_0072c314 == depth;
        }
        if (use_display) {
            bool skip_intro = count > 1 && matches_flag(state.arguments[1], game_text_0072c524);
            if (dedicated_mode() || !value_00443070()) skip_intro = true;
            const auto height = configuration.height_0072c320;
            const auto width = configuration.width_0072c31c;
            const auto option = configuration.option_0072c318 != 0;
            const auto window_y = state.value_00894d28;
            const auto window_x = state.value_00894d24;
            const auto* product = product_name_005cfd98();
            const auto* version = product_version_005cfd92();
            const auto* confidentiality = confidentiality_message_005cfd8c();
            begin_window_004e8450(confidentiality, version, product, skip_intro ? nullptr : game_text_0072c530,
                                  option, window_x, window_y, width, height);
            begin_005d03f0(1);
            if (begin_00556d40()) {
                if (begin_0057dd30()) {
                    if (static_cast<std::uint8_t>(value_0055d540())) begin_005c8730(game_text_0072c53c);
                    begin_0061cd40(game_text_0072c544, file_home_directory_005cfd1a());
                    begin_0041c0e0();
                    begin_00415220();
                    begin_00581710();
                    begin_004697f0();
                    begin_0060e2b0(state.value_00894d20 != 0, 0x66, 0x67, 0x65);
                    char renderer[256]{state.initial_byte_00894d2c};
                    renderer_filename_004415e0(renderer, sizeof(renderer));
                    if (bind_renderer_005d3180(renderer)) {
                        const bool freeze_task = compare_strings_006c6530(renderer, game_text_0072c54c) == 0 || freeze;
                        if (!value_00443090() || freeze_task) task_flag_00f728fc = 1;
                        task_start_005f8560(task_callback_0057e070, task_callback_0055cef0, task_callback_00546f80,
                                            0x24, false);
                        unbind_renderer_005d3440();
                    }
                    end_0060e3f0();
                    end_004699b0();
                    end_004152e0();
                    end_0041c100();
                    end_005c8770();
                    end_0057dd40();
                    ran = true;
                }
                end_00556d90();
            }
            end_005d0410();
            if (file_change_directory_005cfd14(file_home_directory_005cfd1a())) {
                save_profile_005cfd44(10, game_text_0072c55c);
                save_profile_005cfd44(0, game_text_0072c564);
            }
        } else if (state.argument_count >= 1) {
            char command[256];
            auto* end = command;
            for (auto* src = game_text_0072c570; *src; ++src) *end++ = *src;
            const auto* slash = find_last_character_006c5b20(state.arguments[0], '\\');
            auto* name = slash ? slash + 1 : state.arguments[0];
            while (*name) *end++ = *name++;
            *end++ = game_text_0072c57e[0];
            *end = game_text_0072c57e[1];
            request_launch_005f5120(game_text_0072c580, command, 0);
            ran = true;
        }
        libfile_end_005cfd86();
    }
    task_end_005f84f0();
    test_stack_usage_end_005cfd80(game_text_0072c58c, 0x7c00);
    return ran ? 0 : 1;
}

}
