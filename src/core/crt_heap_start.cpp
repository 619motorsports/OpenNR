#include "crt_heap_startup.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D0F25..006D0F81. Rollback uses the current published heap handle.
__declspec(noinline) std::int32_t __cdecl crt_initialize_heap_006d0f25(std::int32_t serialize) {
    auto* const heap = static_cast<HANDLE volatile*>(&crt_heap_handle_00faeb68);
    const auto created = HeapCreate(serialize == 0 ? HEAP_NO_SERIALIZE : 0, 0x1000, 0);
    *heap = created;
    if (created == nullptr) return 0;
    const auto mode = crt_select_heap_006d0ddd();
    crt_heap_mode_00faeb6c = mode;
    bool ready = true;
    if (mode == 3) ready = initialize_small_heap_006d12b9(0x3f8) != 0;
    else if (mode == 2) ready = create_old_small_region_006d2222() != nullptr;
    if (!ready) {
        const auto current = *heap;
        HeapDestroy(current);
        return 0;
    }
    return 1;
}

}
#pragma runtime_checks("", restore)
