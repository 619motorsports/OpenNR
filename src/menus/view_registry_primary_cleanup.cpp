#include "menus/view_registry_dispose.h"

namespace nr2003::menus {

void __cdecl mem_free_005cfccc(void*);

// Main 00610A40..00610A66 keeps the captured primary pointer across both calls.
__declspec(noinline) void __cdecl cleanup_primary_registry_00610a40() {
    auto& primary = *reinterpret_cast<ViewRegistry* volatile*>(&view_registry_00f728a4);
    auto* captured = primary;
    if (!captured) return;
    dispose_registry_00610cf0(captured, nullptr);
    mem_free_005cfccc(captured);
    primary = nullptr;
}

}
