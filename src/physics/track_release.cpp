#include "track_startup.h"
#include "network/recording_events.h"
#if !defined(NR2003_SERVER_FOREGROUND)
#include "core/platform_input.h"
#endif

#define DIRECTINPUT_VERSION 0x0700
#include <dinput.h>

#include <cstddef>
#include <cstring>

namespace {
template<class T>
volatile T& field(std::uint8_t* storage, std::ptrdiff_t offset = 0) {
    return *reinterpret_cast<volatile T*>(storage + offset);
}

using Word = std::int32_t;
using Byte = std::uint8_t;
struct DeviceAxis {
    Byte* device;
    Word index;
};

// Server 005D1E80 / Main 005D2370 map a handle across the device axis counts.
DeviceAxis find_device_axis(Byte* context, Word handle) {
    const auto count = field<Word>(context, 0x1314);
    auto* device = context + 4;
    std::uint32_t first = 0;
    for (Word index = 0; index < count; ++index, device += 0x262) {
        const auto end = first + static_cast<std::uint32_t>(field<Word>(device, 0xae));
        if (handle < static_cast<Word>(end))
            return {device, static_cast<Word>(static_cast<std::uint32_t>(handle) - first)};
        first = end;
    }
    return {nullptr, 0};
}

bool supports_force_feedback(DeviceAxis axis) {
    return axis.device && axis.index < field<Word>(axis.device, 0xae) &&
           field<Byte>(axis.device, 0x112 + axis.index);
}

// Server 005D2810 / Main 005D2D00 retry Unacquire unless it returns 1.
HRESULT unacquire_feedback_device(IDirectInputDevice2A* device) {
    auto status = device->Unacquire();
    for (unsigned attempt = 1; attempt < 5 && status != S_FALSE; ++attempt)
        status = device->Unacquire();
    return status;
}

HRESULT acquire_feedback_device(IDirectInputDevice2A* device, DWORD autocenter) {
    const DIPROPDWORD property{{sizeof(DIPROPDWORD), sizeof(DIPROPHEADER), 0, DIPH_DEVICE}, autocenter};
    device->SetProperty(DIPROP_AUTOCENTER, &property.diph);
    return device->Acquire();
}

// Server 005D26C0 / Main 005D2BB0 create and start the selected axis's constant force.
Word create_constant_force(DeviceAxis axis) {
    if (axis.index >= field<Word>(axis.device, 0xae)) return 0;
    auto* const device = field<IDirectInputDevice2A*>(axis.device, 4);
    if (unacquire_feedback_device(device) < 0 || acquire_feedback_device(device, 0) < 0) return 0;

    static constexpr GUID constant_force_guid{0x13541c20, 0x8e33, 0x11d0,
                                               {0x9a, 0xd0, 0x00, 0xa0, 0xc9, 0xa0, 0x6e, 0x35}};
    auto axis_offset = field<DWORD>(axis.device, 0xb2 + axis.index * 4);
    LONG direction = 0;
    DICONSTANTFORCE force{};
    DIEFFECT parameters{};
    parameters.dwSize = sizeof(parameters);
    parameters.dwFlags = DIEFF_OBJECTOFFSETS | DIEFF_CARTESIAN;
    parameters.dwDuration = INFINITE;
    parameters.dwGain = DI_FFNOMINALMAX;
    parameters.dwTriggerButton = DIEB_NOTRIGGER;
    parameters.cAxes = 1;
    parameters.rgdwAxes = &axis_offset;
    parameters.rglDirection = &direction;
    parameters.cbTypeSpecificParams = sizeof(force);
    parameters.lpvTypeSpecificParams = &force;
    auto** const slot = reinterpret_cast<IDirectInputEffect**>(axis.device + 0x1e2 + axis.index * 4);
    const auto status = device->CreateEffect(constant_force_guid, &parameters, slot, nullptr);
    if (status != S_OK && status != S_FALSE) return 0;
    auto* const effect = *slot;
    effect->Download();
    effect->Start(1, 0);
    return 1;
}

// Server 005D2830 / Main 005D2D20 release the effects before restoring autocenter.
void release_axis_effects(DeviceAxis axis) {
    if (axis.index >= field<Word>(axis.device, 0xae)) return;
    auto* const row = axis.device + axis.index * 4;
    constexpr unsigned slots[]{0x162, 0x1a2, 0x1e2, 0x222};
    for (auto offset : slots)
        if (auto* const effect = field<IDirectInputEffect*>(row, offset)) effect->Release();
    field<IDirectInputEffect*>(row, 0x162) = nullptr;
    field<IDirectInputEffect*>(row, 0x1e2) = nullptr;
    field<IDirectInputEffect*>(row, 0x222) = nullptr;
    field<IDirectInputEffect*>(row, 0x1a2) = nullptr;

    auto* const device = field<IDirectInputDevice2A*>(axis.device, 4);
    if (unacquire_feedback_device(device) >= 0) acquire_feedback_device(device, 1);
}

static_assert(sizeof(DIEFFECT) == 0x38);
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
constexpr auto& input_context = CHASSIS_SYMBOL(input_context, 00f5d508, 00f5c578);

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

DeviceAxis find_live_axis(Word handle) {
    if (!input_direct_mode) return {nullptr, 0};
    return find_device_axis(reinterpret_cast<Byte*>(&input_context), handle);
}

// Server 005D0330 / Main 005D0820 check the platform and the live axis.
bool validate_feedback_axis(Word handle) {
    return platform_active && supports_force_feedback(find_live_axis(handle));
}

// Server 005D0350 / Main 005D0840 resolve the axis again after validation.
Word open_axis_feedback(Word handle) {
    if (!validate_feedback_axis(handle)) return 0;
    const auto axis = find_live_axis(handle);
    if (!supports_force_feedback(axis) || !create_constant_force(axis)) return 0;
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

// Server 005D0380 / Main 005D0870 validate, then release against the live context.
void __cdecl CHASSIS_SYMBOL(release_axis_force_feedback, 005d0870, 005d0380)(Word handle) {
    if (!validate_feedback_axis(handle)) return;
    const auto axis = find_live_axis(handle);
    if (supports_force_feedback(axis)) release_axis_effects(axis);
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
