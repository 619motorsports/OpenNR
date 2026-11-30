#include "startup_graphics_options.h"
#include "core/profile_single_value_exports.h"

#include <cassert>
#include <cstring>
#include <initializer_list>

namespace nr2003::graphics {

void check_startup_graphics_options() {
    const auto sequences = sequences_enabled_0072d590;
    const auto animations = menu_animations_enabled_0072d591;
    const auto task = core::task_flag_00f728fc;
    for (const std::uint8_t enabled : {std::uint8_t(0), std::uint8_t(1), std::uint8_t(255)}) {
        core::set_sequences_enabled_00443080(enabled);
        assert(core::value_00443070() == enabled);
        core::set_menu_animations_enabled_004430a0(enabled);
        assert(core::value_00443090() == enabled && core::task_flag_00f728fc == (enabled == 0));
    }
    sequences_enabled_0072d590 = sequences;
    menu_animations_enabled_0072d591 = animations;
    core::task_flag_00f728fc = task;

    char output[259];
    for (const std::uint32_t capacity : {0u, 1u, 255u, 256u, 257u}) {
        std::memset(output, 0x55, sizeof(output));
        core::renderer_filename_004415e0(output + 1, capacity);
        assert(output[0] == 0x55);
        if (capacity < 256) {
            assert(output[1] == '\0' && output[2] == 0x55);
        } else {
            assert(std::strcmp(output + 1, renderer_filename_0072c6f8) == 0);
            assert(output[capacity] == '\0' && output[capacity + 1] == 0x55);
        }
        core::renderer_filename_004415e0(nullptr, capacity);
    }

    ProfileSingleValueBool profile{};
    std::uint8_t value = 255;
    profile.destination = &value;
    core::single_reset_boolean(&profile, nullptr);
    assert(profile.default_value == 255 && core::single_equal_boolean(&profile, nullptr) == 1);
    value = 0;
    assert(core::single_equal_boolean(&profile, nullptr) == 0);
    core::single_restore_boolean(&profile, nullptr);
    assert(value == 255);
    profile.parsed_value = 7;
    assert(!core::single_live_boolean(nullptr, nullptr, nullptr, 19));
    assert(!core::single_saved_boolean(nullptr, nullptr, nullptr, 19));
    assert(!core::single_parsed_boolean(nullptr, nullptr, nullptr, 19));
    assert(core::single_live_boolean(&profile, nullptr, output, 20) == output);
    assert(std::strcmp(output, "255") == 0);
    assert(core::single_saved_boolean(&profile, nullptr, output, 20) == output);
    assert(std::strcmp(output, "255") == 0);
    assert(core::single_parsed_boolean(&profile, nullptr, output, 20) == output);
    assert(std::strcmp(output, "7") == 0);
}

}
