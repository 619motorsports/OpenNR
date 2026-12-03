#include "audio_startup.h"
#include "../core/task_clock_math.h"
#include "audio_backend_dispatch.h"
#include "../physics/track_coordinates.h"
#include <cstring>

// === src/menus/audio_option_getters.cpp ===
namespace nr2003::menus {

std::int32_t __cdecl audio_option_device_00443d40() {
    auto value = audio_option_device_0072d82c;
    if (value < 0 || value > 3) audio_option_device_0072d82c = value = 0;
    return value;
}

std::int32_t __cdecl audio_option_mode_00443d80() {
    auto value = audio_option_mode_0072d830;
    if (value < 0 || value > 2) audio_option_mode_0072d830 = value = 0;
    return value;
}

std::int32_t __cdecl audio_option_volume_00443dc0() {
    auto value = audio_option_volume_0072d834;
    if (value < 0) audio_option_volume_0072d834 = value = 0;
    else if (value > 100) audio_option_volume_0072d834 = value = 100;
    return value;
}

std::int32_t __cdecl audio_option_channel_volume_00443e10(std::int32_t channel) {
    std::int32_t value = 0;
    switch (channel) {
    case 0: value = audio_option_channel_volume_0072d83c; break;
    case 1: value = audio_option_channel_volume_0072d840; break;
    case 2: value = audio_option_channel_volume_0072d844; break;
    case 3: value = audio_option_channel_volume_0072d848; break;
    case 4: value = audio_option_channel_volume_0072d84c; break;
    case 5: value = audio_option_channel_volume_0072d850; break;
    case 6: value = audio_option_channel_volume_0072d854; break;
    case 8: value = audio_option_channel_volume_0072d858; break;
    default: value = 0; break;
    }
    if (value < 0) return 0;
    if (value > 100) return 100;
    return value;
}

std::int32_t __cdecl audio_option_voices_00443e70() {
    auto value = audio_option_voices_0072d87c;
    if (value < 8) audio_option_voices_0072d87c = value = 8;
    else if (value > 24) audio_option_voices_0072d87c = value = 24;
    return value;
}

std::int32_t __cdecl audio_option_selection_00443ed0() {
    auto value = audio_option_selection_0072d880;
    if (value != 0 && value != 1 && value != 2) audio_option_selection_0072d880 = value = 2;
    return value;
}

std::int32_t __cdecl audio_option_flags_00443f30() {
    auto value = audio_option_flags_0072d884;
    if (value < 0 || value > 3) audio_option_flags_0072d884 = value = 2;
    return value;
}

std::int32_t __cdecl map_audio_device_00443f90(std::int32_t value) {
    return value == 1 || value == 2 || value == 3 ? value : 0;
}

}

// === src/menus/audio_option_bridges.cpp ===
namespace nr2003::menus {

std::int32_t __cdecl apply_audio_device_00557210(std::int32_t value) {
    return set_audio_requested_mode_004ef760(value == 1 || value == 2 || value == 3 ? value : 0);
}

std::int32_t __cdecl apply_audio_mode_00557270(std::int32_t value) {
    return set_audio_channel_mode_004efd10(value == 1 || value == 2 ? value : 0);
}

std::int32_t __cdecl configure_audio_channels_005572c0(std::int32_t voices) {
    float extra_scale = 0.0f;
    std::memcpy(&extra_scale, &audio_extra_voice_scale_006f4a2c, sizeof(extra_scale));
    const auto extra = static_cast<std::int32_t>(
        static_cast<double>(voices) * static_cast<double>(extra_scale));
    reset_audio_channel_capacity_004efc60(static_cast<std::int32_t>(
        static_cast<std::uint32_t>(extra) + static_cast<std::uint32_t>(voices) + 4));
    register_audio_channel_004ef940(static_cast<std::int32_t>(static_cast<std::uint32_t>(voices) - 1), 1, 12, 2);
    audio_channel_handle_00c01504 = register_audio_channel_004ef940(1, 0, 54, 48);
    audio_channel_handle_00c01508 = register_audio_channel_004ef940(extra, 1, 12, 2);
    return register_audio_special_channel_004ef9e0(4, 1, 12, 2);
}

// Main 00557340.
void __cdecl apply_audio_volume_00557340(float volume) {
    set_audio_volume_bridge_006c4aa0(volume);
}

// Main 006C4AA0.
void __cdecl set_audio_volume_bridge_006c4aa0(float volume) {
    set_audio_volume_004f37c0(volume);
}
void __cdecl apply_audio_flag_004531f0(std::uint32_t value) {
    set_audio_flag_004548d0(value);
}

void __cdecl apply_audio_flag_00453200(std::uint32_t value) {
    set_audio_flag_004548e0(value);
}

}

// === src/menus/audio_option_controls.cpp ===
namespace nr2003::menus {

std::int32_t __cdecl set_audio_selection_00453210(std::int32_t value) {
    if (value > 2) value = 2;
    else if (value < 0) value = 0;
    audio_selection_007325a4 = value;
    return value;
}

#pragma optimize("y", on)
__declspec(noinline) void __cdecl set_audio_flag_004548d0(std::uint32_t value) {
    audio_flag_0089e458 = static_cast<std::uint8_t>(value);
}

__declspec(noinline) void __cdecl set_audio_flag_004548e0(std::uint32_t value) {
    audio_flag_008a1a44 = static_cast<std::uint8_t>(value);
}
#pragma optimize("y", off)

// Main 004F37C0: clamp ordered values to [0, 1], preserving NaN.
__declspec(noinline) void __cdecl set_audio_volume_004f37c0(float value) {
    if (value < nr::physics::track_zero_006ea454) {
        audio_volume_00748504 = 0.0f;
        return;
    }
    if (value > nr::physics::track_one_006e97d8) {
        audio_volume_00748504 = 1.0f;
        return;
    }
    audio_volume_00748504 = value;
}

}
#pragma optimize("", on)
