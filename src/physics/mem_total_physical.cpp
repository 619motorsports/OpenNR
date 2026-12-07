#include "../platform/msvc_alias.h"
#include "mem_total_physical.h"

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(unsigned long) == 4 && sizeof(std::uint32_t) == 4), "");

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
// rts.dll 1000C510..1000C515. The scalar owner already exists.
unsigned long __cdecl memTotalPhysical() {
    return *reinterpret_cast<volatile std::uint32_t*>(
        &nr::physics::rts_custom_physical_bytes_10045118);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
