#include "audio_startup.h"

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
    const auto address = reinterpret_cast<std::uintptr_t>(&audio_option_channel_volume_0072d83c) +
        static_cast<std::uint32_t>(channel) * 4;
    auto value = channel == 8 ? audio_option_channel_volume_0072d858 :
        *reinterpret_cast<const std::int32_t*>(address);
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
