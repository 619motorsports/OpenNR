#include "platform_input.h"

namespace nr2003::core {

// NR2003.exe 005D20A0, 140 bytes. Both drivers receive the original partially initialized request storage.
std::uint32_t __cdecl input_query_buttons_005d20a0() {
    if (input_direct_mode_00f5e844 != 0) return input_context_00f5d508.query_buttons_005d2600(0xffffffffu);
    std::uint32_t bytes;
    if (input_nt_driver_00f5e846 != 0) {
        std::uint32_t input, output;
        input_device_00f5d500.ioctl_006c38d8(0x80002008, &input, 4, &output, 4, &bytes);
        return output;
    }
    std::uint32_t request[27];
    request[4] = 2;
    if (!input_device_00f5d500.ioctl_006c38d8(1, request, 0x6c, request, 0x6c, &bytes))
        input_device_00f5d500.close_006c38e4();
    return request[7];
}

}
