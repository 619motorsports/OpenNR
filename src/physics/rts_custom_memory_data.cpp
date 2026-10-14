#include "rts_custom_memory.h"

namespace nr::physics {

RtsMemoryPredicate rts_memory_unavailable_1002bb94 = rts_memory_default_unavailable_10014650;
RtsMemoryPredicate rts_memory_dispatch_enabled_1002bb98 = rts_memory_default_dispatch_enabled_10014660;
RtsMemoryPredicate rts_memory_direct_enabled_1002bb9c = rts_memory_default_direct_enabled_10014670;
RtsMemoryDispatch rts_memory_dispatch_1002bba0 = rts_memory_default_dispatch_10014680;
RtsCustomRegion rts_custom_regions_1003f010[256]{};
std::uint8_t rts_custom_global_mode_10045110{};
std::uint8_t rts_custom_heap_enabled_10045111{};
std::uint32_t* rts_custom_large_head_1004511c{};
std::uint32_t rts_custom_allocated_bytes_10045124{};
std::uint32_t rts_custom_missing_provider_1004512c{};
std::uint32_t rts_custom_global_bytes_1003ef7c{};
std::uint32_t rts_custom_empty_region_limit_1002b4a0 = 3;

}
