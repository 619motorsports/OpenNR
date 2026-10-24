#pragma runtime_checks("", off)
#include "foreground_view_reset.h"
#include "menus/view_manager_pump.h"
#include "menus/view_registry_finalizers.h"
#include "menus/view_object_initialize.h"
#include "core/application.h"

namespace nr2003::menus {
// Main 007564D0..007564D1: two separate byte states.
std::uint8_t registry_overlay_ready_007564d0[1] = {1};
std::uint8_t registry_overlay_guard_007564d1[1] = {1};

// Main 006104D0..00610509 returns the final registry pointer in EAX.
__declspec(noinline) std::uint32_t __cdecl restore_view_overlay_006104d0() {
    if (!*reinterpret_cast<volatile std::uint8_t*>(registry_overlay_guard_007564d1)) {
        if (!*reinterpret_cast<volatile std::uint8_t*>(registry_overlay_ready_007564d0))
            SendMessageA(core::main_window_005f50b0(), 0xD81, 1, 0);
        *reinterpret_cast<volatile std::uint8_t*>(registry_overlay_guard_007564d1) = 1;
    }
    auto* registry = get_view_registry_00610890();
    std::uint32_t result;
    // The existing void provider preserves the native EAX result.
    __asm {
        mov ecx, registry
        call invalidate_primary_registry_00611930
        mov result, eax
    }
    return result;
}
}

namespace nr2003::core {
// Main 00619970..00619991 restores the depth after the window callback.
__declspec(noinline) std::uint32_t __fastcall reset_game_view_00619970(void* view) {
    using menus::pump_detail::field;
    const auto depth = field<std::uint32_t>(view, 0x2D) + 1u;
    field<std::uint32_t>(view, 0x2D) = depth;
    menus::restore_view_overlay_006104d0();
    field<std::uint8_t>(view, 0x2C) = 0;
    field<std::uint32_t>(view, 0x2D) = depth - 1u;
    return 1;
}
}

#pragma runtime_checks("", restore)
