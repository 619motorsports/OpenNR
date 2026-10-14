#include "platform_input.h"

namespace nr2003::core {

// NR2003.exe 005D1FF0, 174 bytes. Preserve the partially initialized legacy driver request.
void __cdecl input_query_axes_005d1ff0(std::uint32_t* centers, std::uint32_t mask) {
    if (input_direct_mode_00f5e844 != 0) {
        input_context_00f5d508.query_axes_005d2560(centers, mask);
        return;
    }
    std::uint32_t bytes;
    if (input_nt_driver_00f5e846 != 0) {
        auto* output = centers;
        auto input = mask;
        input_device_00f5d500.ioctl_006c38d8(0x80002004, &input, 4, &output, 4, &bytes);
        return;
    }
    std::uint32_t request[27];
    request[4] = 1;
    request[5] = mask;
    request[7] = reinterpret_cast<std::uintptr_t>(centers);
    if (!input_device_00f5d500.ioctl_006c38d8(1, request, 0x6c, request, 0x6c, &bytes))
        input_device_00f5d500.close_006c38e4();
}

}
