#include "audio_backend_dispatch.h"

#include <cstring>

namespace nr2003::menus {

// Main and Server use the same threshold, multiplier, and x87 truncation.
std::int32_t convert_audio_volume_bits(std::uint32_t volume_bits) {
    // The x87 status distinguishes ordered input above the threshold.
    std::uint16_t status;
    __asm {
        fld dword ptr [volume_bits]
        fcomp qword ptr [audio_volume_threshold_006f3c68]
        fnstsw ax
        mov status, ax
    }
    constexpr std::int32_t minimum = -9586;
    if (status & 0x4100) return minimum;

    std::uint16_t saved_control;
    std::int64_t integral_volume;
    __asm {
        fldlg2
        fld dword ptr [volume_bits]
        fyl2x
        fmul qword ptr [audio_volume_scale_006ee688]
        fstcw word ptr [saved_control]
        fwait
    }
    const auto truncate_control = static_cast<std::uint16_t>(saved_control | 0x0c00);
    __asm {
        fldcw word ptr [truncate_control]
        fistp qword ptr [integral_volume]
        fldcw word ptr [saved_control]
    }
    const auto converted = static_cast<std::int32_t>(integral_volume);
    if (converted > 0) return 0;
    return converted < minimum ? minimum : converted;
}

std::int32_t __cdecl convert_audio_volume_006c3b70(float volume) {
    std::uint32_t volume_bits;
    std::memcpy(&volume_bits, &volume, sizeof(volume_bits));
    return convert_audio_volume_bits(volume_bits);
}

}
