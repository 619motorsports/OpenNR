#include "../platform/msvc_alias.h"
#include "mem_current_allocated.h"

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(unsigned long) == 4 && sizeof(std::uint32_t) == 4), "");

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
// rts.dll 1000AF60..1000AF65. The scalar owner already exists.
unsigned long __cdecl memCurrentAllocated() {
    return *reinterpret_cast<volatile std::uint32_t*>(
        &nr::physics::rts_custom_allocated_bytes_10045124);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
