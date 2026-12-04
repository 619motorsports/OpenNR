#include "track_startup.h"
#include "network/recording_events.h"
#include "core/platform_input_sdl3.h"
#if !defined(NR2003_SERVER_FOREGROUND)
#include "core/platform_input.h"
#endif

#include <cstddef>
#include <cstring>

namespace {
template<class T>
volatile T& field(std::uint8_t* storage, std::ptrdiff_t offset = 0) {
    return *reinterpret_cast<volatile T*>(storage + offset);
}

using Word = std::int32_t;
using Byte = std::uint8_t;
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
#define CHASSIS_IMAGE(main, server) server
#define CHASSIS_SYMBOL(name, main, server) name##_##server
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
struct PlatformInputContext;
extern PlatformInputContext input_context_00f5c578;
extern volatile Byte platform_active_00f5c560;
extern volatile Byte input_direct_mode_00f5d8b4;
void __cdecl free_track_surface_samples_00510590();
void __cdecl free_track_segments_00510610();
void __cdecl stop_recording_00501640();
void __cdecl request_foreground_action_005f74b0(RtsForegroundAction, void*, void*);
void __cdecl set_direct_input_condition_005d1d20(Word, float, float, float);
void __cdecl set_direct_input_constant_force_005d1d70(Word, float);
Word __cdecl format_006c4a91(char*, const char*, ...);
#else
#define CHASSIS_IMAGE(main, server) main
#define CHASSIS_SYMBOL(name, main, server) name##_##main
namespace nr2003::core {
extern Byte main_zero_state_00761000[0x84f000];
void __cdecl request_foreground_action_005f79a0(RtsForegroundAction, void*, void*);
void __cdecl set_direct_input_condition_005d2210(Word, float, float, float);
void __cdecl set_direct_input_constant_force_005d2260(Word, float);
Word __cdecl format_006c4f81(char*, const char*, ...);
#endif

namespace {
constexpr auto* image = CHASSIS_IMAGE(main_zero_state_00761000, server_zero_state_00760000);
constexpr unsigned image_base = CHASSIS_IMAGE(0x00761000, 0x00760000);
constexpr auto request_foreground = CHASSIS_SYMBOL(request_foreground_action, 005f79a0, 005f74b0);
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto stop_recording = stop_recording_00501640;
#else
constexpr auto stop_recording = network::stop_recording_00501b30;
#endif
constexpr const volatile auto& platform_active = CHASSIS_SYMBOL(platform_active, 00f5d4f0, 00f5c560);
constexpr auto& input_direct_mode = CHASSIS_SYMBOL(input_direct_mode, 00f5e844, 00f5d8b4);

template<class T>
volatile T& image_cell(unsigned address) {
    return field<T>(image, address - image_base);
}

auto& chassis_feedback_active() { return image_cell<Byte>(CHASSIS_IMAGE(0x00bf6ebb, 0x00bf5f2b)); }
auto& chassis_feedback_axis() { return image_cell<Word>(CHASSIS_IMAGE(0x00bf6ebc, 0x00bf5f2c)); }
auto& effects_active() { return image_cell<Byte>(CHASSIS_IMAGE(0x00f5d414, 0x00f5c484)); }
auto& chassis_feedback_setting() { return image_cell<Byte>(CHASSIS_IMAGE(0x00bf6f1c, 0x00bf5f8c)); }
volatile Word CHASSIS_SYMBOL(chassis_feedback_direction, 0074c95c, 0074b9c4) = 1;

constexpr unsigned chassis_binding = CHASSIS_IMAGE(0x00d37cb8, 0x00d36d28) + 7 * 0x1d;

void publish_chassis_button_description() {
    constexpr unsigned row = CHASSIS_IMAGE(0x00d39520, 0x00d38590) + 7 * 32;
    auto* const description = reinterpret_cast<char*>(image + (row - image_base));
    auto* const empty = reinterpret_cast<const char*>(
        image + (CHASSIS_IMAGE(0x00d3b02f, 0x00d3a09f) - image_base));
    *description = '\0';
    for (Word button = 0; button < 32; ++button) {
        if (!(image_cell<std::uint32_t>(chassis_binding + 0x14) & (1u << button))) continue;
        char part[8];
        CHASSIS_SYMBOL(format, 006c4f81, 006c4a91)(part, "%.1s%d", *description ? "," : empty, button);
        std::strcat(description, part);
    }
}

// Server 005D0330 / Main 005D0820 check the platform and the live SDL3 haptic axis.
bool validate_feedback_axis(Word handle) {
    return platform_active && input_direct_mode &&
           nr2003::core::sdl3_input::axis_supports_haptic(handle);
}

// Server 005D0350 / Main 005D0840 open SDL3 force feedback on the bound steering axis.
Word open_axis_feedback(Word handle) {
    if (!validate_feedback_axis(handle)) return 0;
    if (!nr2003::core::sdl3_input::open_axis_feedback(handle)) return 0;
    effects_active() = 1;
    return 1;
}
} // namespace

// Server 0054FB40 / Main 00550030 reload the global axis for each effect adapter.
__declspec(noinline) void __cdecl CHASSIS_SYMBOL(initialize_chassis_feedback, 00550030, 0054fb40)(void*, void*) {
    const auto axis = chassis_feedback_axis();
    if (platform_active && effects_active())
        CHASSIS_SYMBOL(set_direct_input_condition, 005d2210, 005d1d20)(axis, 0.0f, 0.0f, 0.75f);
    const auto force_axis = chassis_feedback_axis();
    if (platform_active && effects_active())
        CHASSIS_SYMBOL(set_direct_input_constant_force, 005d2260, 005d1d70)(force_axis, 0.0f);
}

namespace {
// Server 0054FB10 / Main 00550000 return the open status through the first argument.
void __cdecl CHASSIS_SYMBOL(open_chassis_feedback, 00550000, 0054fb10)(void* result, void*) {
    const auto status = open_axis_feedback(chassis_feedback_axis());
    *static_cast<Word*>(result) = status;
    if (status) CHASSIS_SYMBOL(initialize_chassis_feedback, 00550030, 0054fb40)(nullptr, nullptr);
}
} // namespace

// Server 005D0380 / Main 005D0870 stop SDL3 haptic effects and restore autocenter.
void __cdecl CHASSIS_SYMBOL(release_axis_force_feedback, 005d0870, 005d0380)(Word handle) {
    if (!platform_active) return;
    nr2003::core::sdl3_input::release_axis_feedback(handle);
    effects_active() = 0;
}

// Server 0054FB70 / Main 00550060 read the axis on the foreground thread.
void __cdecl CHASSIS_SYMBOL(close_chassis_force_feedback, 00550060, 0054fb70)(void*, void*) {
    CHASSIS_SYMBOL(release_axis_force_feedback, 005d0870, 005d0380)(chassis_feedback_axis());
}

namespace {
void close_active_chassis_feedback() {
    stop_recording();
    request_foreground(CHASSIS_SYMBOL(close_chassis_force_feedback, 00550060, 0054fb70), nullptr, nullptr);
    chassis_feedback_active() = 0;
}
} // namespace

// Server 0054FD80 / Main 00550270 store the low byte of the setting.
void __cdecl CHASSIS_IMAGE(set_chassis_force_feedback_enabled_00550270,
                           set_chassis_force_feedback_enabled_0054fd80)(Byte enabled) {
    chassis_feedback_setting() = enabled;
}

// Server 0054F9E0 / Main 0054FED0 refresh the effect from input binding 7.
void __cdecl CHASSIS_IMAGE(refresh_chassis_force_feedback_0054fed0, refresh_chassis_force_feedback_0054f9e0)() {
    // Server 0057ACF0 -> 0057AB00 / Main 0057B1E0 -> 0057AFF0.
    const auto type = image_cell<Word>(chassis_binding + 0x10);
    if (type == 2) publish_chassis_button_description();
    // Type 4 only computes an unused key name address.
    if (type != 1) {
        if (chassis_feedback_active()) close_active_chassis_feedback();
        return;
    }

    const auto described_axis = image_cell<Word>(chassis_binding + 0x14);
    // Only the first 16 axis labels can end in '>'.
    const Word direction = (static_cast<std::uint32_t>(described_axis) & 0x7fffffffu) < 16 &&
                           image_cell<Byte>(chassis_binding + 0x1c) ? -1 : 1;
    const auto handle = image_cell<Word>(chassis_binding + 0x14);
    if (chassis_feedback_active() && (!chassis_feedback_setting() || chassis_feedback_axis() != handle))
        close_active_chassis_feedback();

    const auto was_active = chassis_feedback_active();
    CHASSIS_SYMBOL(chassis_feedback_direction, 0074c95c, 0074b9c4) = direction;
    chassis_feedback_axis() = handle;
    if (was_active || !chassis_feedback_setting() || !validate_feedback_axis(chassis_feedback_axis())) return;

    stop_recording();
    Word status;
    request_foreground(CHASSIS_SYMBOL(open_chassis_feedback, 00550000, 0054fb10), &status, nullptr);
    if (status) chassis_feedback_active() = 1;
}

// Server 00550190 / Main 00550680 stop recording before asking the foreground to close.
void __cdecl CHASSIS_IMAGE(stop_session_recording_tools_00550680, release_track_chassis_00550190)() {
    if (chassis_feedback_active()) close_active_chassis_feedback();
}

#undef CHASSIS_SYMBOL
#undef CHASSIS_IMAGE

#if defined(NR2003_SERVER_FOREGROUND)

// Server 0050F2D0 clears the refresh byte after releasing both groups.
void __cdecl release_track_0050f2d0() {
    free_track_surface_samples_00510590();
    free_track_segments_00510610();
    static_cast<volatile std::uint8_t&>(server_zero_state_00760000[0x00bce7a0 - 0x00760000]) = 0;
}
}
#else
} // namespace nr2003::core

namespace nr::physics {

// Main 0050F7C0, 18 bytes. Publish the refresh byte after both release calls.
void __cdecl release_track_0050f7c0() {
    free_track_surface_samples_00510a80();
    free_track_segments_00510b00();
    static_cast<volatile std::uint8_t&>(track_refresh_flag_00bcf730)=0;
}

}
#endif
