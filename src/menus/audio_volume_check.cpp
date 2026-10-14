#include "audio_backend_dispatch.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_audio_volume() {
    alignas(4) std::uint32_t saved_x87[27];
    __asm { fnsave saved_x87 }
    struct Sample { float value; std::int32_t expected; };
    const Sample samples[] = {{0, -9586}, {-0.0f, -9586}, {-1, -9586},
        {1.0e-20f, -9586}, {1.0e-10f, -9586}, {1.0e-9f, -9000},
        {0.25f, -602}, {0.5f, -301}, {1, 0}, {1.5f, 0}};
    const unsigned short controls[] = {0x007F, 0x027F, 0x037F};
    for (const auto control : controls) {
        __asm { fldcw control }
        for (const auto sample : samples) assert(convert_audio_volume_006c3b70(sample.value) == sample.expected);
        const std::uint32_t nan_bits = 0x7FA12345;
        float nan;
        std::memcpy(&nan, &nan_bits, sizeof(nan));
        assert(convert_audio_volume_006c3b70(nan) == -9586);
    }
    __asm { frstor saved_x87 }
}

}
