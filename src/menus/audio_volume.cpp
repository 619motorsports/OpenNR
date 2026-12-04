#include "audio_backend_dispatch.h"

#include <cmath>
#include <cstring>

namespace nr2003::menus {

// Main 006C3B70 / Server: log10 volume conversion with [-9586, 0] clamp.
std::int32_t convert_audio_volume_bits(std::uint32_t volume_bits) {
    float volume = 0.0f;
    std::memcpy(&volume, &volume_bits, sizeof(volume));
    double threshold = 0.0;
    std::memcpy(&threshold, &audio_volume_threshold_006f3c68, sizeof(threshold));
    constexpr std::int32_t minimum = -9586;
    if (!(static_cast<double>(volume) > threshold)) {
        return minimum;
    }
    double scale = 0.0;
    std::memcpy(&scale, &audio_volume_scale_006ee688, sizeof(scale));
    const auto converted = static_cast<std::int32_t>(
        static_cast<std::int64_t>(std::log10(static_cast<double>(volume)) * scale));
    if (converted > 0) return 0;
    return converted < minimum ? minimum : converted;
}

std::int32_t __cdecl convert_audio_volume_006c3b70(float volume) {
    std::uint32_t volume_bits;
    std::memcpy(&volume_bits, &volume, sizeof(volume_bits));
    return convert_audio_volume_bits(volume_bits);
}

}
