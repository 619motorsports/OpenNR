#include "rts_profile_heap_startup.h"

namespace nr::physics {
// RTS 1001C732..1001C78E, 93 bytes. Publish each result before its native branch.
__declspec(noinline) std::int32_t __cdecl rts_profile_initialize_heap_1001c732(std::int32_t volatile flags_home) {
    const std::uint32_t flags = flags_home == 0;
    const HANDLE heap = HeapCreate(flags, 0x1000u, 0);
    *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248) = heap;
    if (!heap) return 0;
    const auto mode = rts_profile_select_heap_1001c5ea();
    *reinterpret_cast<volatile std::int32_t*>(&rts_profile_heap_mode_1005924c) = mode;
    std::uint32_t result;
    if (mode == 3) result = static_cast<std::uint32_t>(rts_profile_initialize_small_heap_1001ce5c(0x3F8u));
    else if (mode == 2) result = reinterpret_cast<std::uint32_t>(rts_profile_initialize_old_region_1001ddc5());
    else return 1;
    if (result) return 1;
    const HANDLE current = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
    HeapDestroy(current);
    return 0;
}
}
