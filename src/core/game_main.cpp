#include "game_main.h"

#include "application.h"
#include "profile_series.h"
#include "series_profiles.h"
#include "series_selection.h"

#include <cstring>

namespace nr2003::core {

GameMainState game_main_state_00894ce4{};
GameConfiguration game_configuration_0072c310{-1, -1, 1, 0x280, 0x1E0, 0x10};
std::uint8_t task_flag_00f728fc{};

std::uint32_t __cdecl game_main_0043e5a0(std::int32_t count, char** arguments) {
    auto& state = game_main_state_00894ce4;
    auto& configuration = game_configuration_0072c310;
    state.arguments = arguments;
    state.argument_count = count;
    if (seconds_past_expiration_005cfdaa() > 0.0) {
        return 0xBEEFF00D;
    }
    bool handled = false;
    test_stack_usage_begin_005cfda4("main", 0x7C00);
    task_begin_005f8000();
    std::int32_t seed;
    do {
        seed = static_cast<std::int32_t>(rdtsc_005cfcfc());
    } while (seed == 0);
    seed_random_005f5650(seed, 0);
    bool freeze = false;

    if (libfile_begin_005cfd9e() != 0) {
        if (file_change_directory_005cfd14(file_home_directory_005cfd1a()) != 0) {
            load_profile_005cfd26(0, "core.ini");
            if (mode_0056e2b0() != 0) {
                if (value_005007f0() == 0) {
                    set_value_005007d0(0x200);
                }
                freeze = true;
            }
            if (count > 1) {
                for (std::int32_t index = 0; index < count; ++index) {
                    if (std::strncmp(state.arguments[index], "-freezeanims", 13) == 0) {
                        freeze = true;
                        break;
                    }
                }
            }
            load_profile_005cfd26(10, "app.ini");
        }

        if (configuration.value_0072c310 < 0 ||
            configuration.desktop_depth_0072c314 != desktop_depth_005d3390()) {
            if (state.argument_count > 0) {
                char command[0x104];
                std::strcpy(command, "config.exe \"");
                const char* basename = std::strrchr(state.arguments[0], '\\');
                basename = basename == nullptr ? state.arguments[0] : basename + 1;
                std::strcat(command, basename);
                std::strcat(command, "\"");
                request_launch_005f5120("config.exe", command, 0);
                handled = true;
            }
        } else {
            bool skip_intro = count > 1 && std::strncmp(state.arguments[1], "-nointro", 9) == 0;
            if (mode_0056e2b0() != 0 || value_00443070() == 0) {
                skip_intro = true;
            }
            const std::uint8_t option = configuration.option_0072c318 != 0;
            const std::int32_t value_6 = state.value_00894d24;
            const std::int32_t value_7 = state.value_00894d28;
            const std::int32_t width = configuration.width_0072c31c;
            const std::int32_t height = configuration.height_0072c320;
            const char* name = product_name_005cfd98();
            const char* version = product_version_005cfd92();
            const char* confidentiality = confidentiality_message_005cfd8c();
            begin_window_004e8450(confidentiality, version, name,
                                  skip_intro ? nullptr : "intro.bik", option,
                                  value_6, value_7, width, height);
            begin_005d03f0(1);
            if (begin_00556d40() != 0) {
                if (begin_0057dd30() != 0) {
                    if (value_0055d540()) {
                        begin_005c8730("NR2003");
                    }
                    begin_0061cd40("NR2003", file_home_directory_005cfd1a());
                    begin_0041c0e0();
                    begin_00415220();
                    begin_00581710();
                    begin_00469800();
                    begin_0060e2b0(state.value_00894d20 != 0, 0x66, 0x67, 0x65);
                    char renderer[0x100]{};
                    renderer[0] = state.initial_byte_00894d2c;
                    renderer_filename_004415e0(renderer, 0x100);
                    if (bind_renderer_005d3180(renderer) != 0) {
                        handled = compare_strings_006c6530(renderer, "rendserv.dll") == 0 ? true : freeze;
                        if (value_00443090() == 0 || handled) {
                            task_flag_00f728fc = 1;
                        }
                        task_start_005f8560(task_callback_0057e070, task_callback_0055cef0,
                                           task_callback_00546f80, 0x24, false);
                        unbind_renderer_005d3440();
                    }
                    end_0060e3f0();
                    end_004699c0();
                    end_00538aa0();
                    end_0041c100();
                    end_005c8770();
                    end_0057dd40();
                    handled = true;
                }
                end_00556d90();
            }
            end_005d0410();
            if (file_change_directory_005cfd14(file_home_directory_005cfd1a()) != 0) {
                save_profile_005cfd44(10, "app.ini");
                save_profile_005cfd44(0, "core.ini");
            }
        }
        libfile_end_005cfd86();
    }
    task_end_005f84f0();
    test_stack_usage_end_005cfd80("main", 0x7C00);
    return !handled;
}

}
