#include "rts_custom_region_startup.h"

namespace nr::physics {
// RTS 1003F00E: one writable, loader-zero byte.
std::uint8_t rts_custom_region_exit_guard_1003f00e{};
}
