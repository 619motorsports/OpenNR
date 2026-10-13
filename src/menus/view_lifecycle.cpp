#include "view_manager.h"
#include "runtime/rts.h"

namespace nr2003::menus {

ViewManager* view_manager_00f728a0 = nullptr;
std::int32_t view_selector_007564d8 = -1;

ViewManager* __cdecl get_view_manager_0060ebc0() {
    if (!view_manager_00f728a0) {
        void* allocation;
        const auto status = ::_memAlloc(&allocation, 0x3A);
        view_manager_00f728a0 = static_cast<int>(status) == 0 || !allocation ? nullptr
            : initialize_view_0060ec90(static_cast<ViewManager*>(allocation), nullptr);
        view_selector_007564d8 = -1;
        if (view_manager_00f728a0 && !view_ready_0060eed0(view_manager_00f728a0, nullptr)) {
            auto* old = view_manager_00f728a0;
            dispose_view_0060ece0(old, nullptr);
            ::_memFree(old);
            view_selector_007564d8 = -1;
            view_manager_00f728a0 = nullptr;
            return nullptr;
        }
    }
    return view_manager_00f728a0;
}

void __cdecl cleanup_view_manager_0060ec50() {
    if (auto* old = view_manager_00f728a0) {
        dispose_view_0060ece0(old, nullptr);
        ::_memFree(old);
        view_manager_00f728a0 = nullptr;
        view_selector_007564d8 = -1;
    }
}

bool __cdecl release_view_resource_0060eb30(void* resource) {
    if (!get_view_manager_0060ebc0() || !resource) return false;
    return release_view_object_0060fab0(get_view_manager_0060ebc0(), nullptr, resource);
}

}
