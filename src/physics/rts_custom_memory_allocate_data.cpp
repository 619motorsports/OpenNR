#include "rts_custom_memory.h"

namespace nr::physics {

// Native writable DWORD owners; profile constructors retain their addresses.
std::uint32_t rts_custom_region_bytes_1002b49c = 0x80000;
std::uint32_t rts_custom_large_threshold_1002b4a4 = 0x20000;
std::uint32_t rts_custom_peak_bytes_10045128{};

}
