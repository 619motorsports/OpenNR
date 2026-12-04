#include "audio_backend_dispatch.h"

namespace nr2003::menus {

void __cdecl set_audio_rate_limits_006c3b10(std::uint32_t minimum, std::uint32_t maximum) {
    audio_min_rate_0075ca34 = minimum;
    audio_max_rate_0075ca38 = maximum;
}

std::int32_t __cdecl current_listener_mode_004efd80() {
    return listener_mode_00748430;
}

}
