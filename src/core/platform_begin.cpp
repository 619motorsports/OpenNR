#include "platform_lifecycle.h"

namespace nr2003::core {

// NR2003.exe 005D03F0..005D040C.
void __cdecl begin_005d03f0(std::int32_t value) {
    platform_option_005d1ba0(static_cast<std::uint8_t>(value == 1));
    platform_active_00f5d4f0 = 1;
    platform_initialize_005d0950();
}

}
