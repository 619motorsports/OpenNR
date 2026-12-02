#include "view_manager_pump.h"
#include "../core/task_state_exchange.h"
#include "../core/game_server.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FB040..005FB045.
__declspec(noinline) void* __cdecl get_application_view_005fb040() {
    return *application_view_00f727b0;
}

// NR2003.exe 005FB5B0..005FB62D.
__declspec(noinline) void __cdecl acquire_view_profile_005fb5b0() {
    if (*acquired_view_profile_00f727a0) release_view_profile_005fb650();
    auto* profile = *active_view_profile_00f7279c;
    if (!profile) return;
    auto* requests = field<core::TaskStateRequest*>(profile, 0x28);
    *acquired_view_profile_00f727a0 = profile;
    if (!requests) return;
    auto count = field<std::uint32_t>(profile, 0x2C);
    core::TaskStateCycles elapsed;
    core::acquire_task_states_005f8bb0(count, requests, &elapsed);
    profile = *active_view_profile_00f7279c;
    auto high = static_cast<std::int32_t>(elapsed.high);
    auto maximum_high = field<std::int32_t>(profile, 0x14);
    if (high > maximum_high || (high == maximum_high && elapsed.low > field<std::uint32_t>(profile, 0x10))) {
        field<std::uint32_t>(profile, 0x10) = elapsed.low;
        field<std::uint32_t>(profile, 0x14) = elapsed.high;
    }
    const auto elapsed_ticks = static_cast<std::int64_t>(
        (static_cast<std::uint64_t>(elapsed.high) << 32) | elapsed.low);
    const double elapsed_double = static_cast<double>(elapsed_ticks);
    field<double>(profile, 0x04) = field<double>(profile, 0x04) + elapsed_double;
    field<std::uint32_t>(profile, 0x0C) = field<std::uint32_t>(profile, 0x0C) + 1u;
    field<double>(profile, 0x18) =
        field<double>(profile, 0x18) * view_profile_decay_006f8e38[0] + elapsed_double;
}

// NR2003.exe 005FB630..005FB647.
__declspec(noinline) void __cdecl update_acquired_view_005fb630() {
    auto* profile = *active_view_profile_00f7279c;
    if (profile && profile == *acquired_view_profile_00f727a0) pump_detail::invoke(profile, 0x3C);
}

// NR2003.exe 005FB650..005FB678.
__declspec(noinline) void __cdecl release_view_profile_005fb650() {
    auto* profile = *acquired_view_profile_00f727a0;
    if (!profile) return;
    auto* requests = field<core::TaskStateRequest*>(profile, 0x28);
    if (requests) core::release_task_states_005f8cb0(field<std::uint32_t>(profile, 0x2C), requests);
    *acquired_view_profile_00f727a0 = nullptr;
}

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
// NR2003.exe 005FB680..005FB69F. Reload the active profile after its first callback.
__declspec(noinline) void __cdecl advance_active_view_005fb680() {
    using Update = void(__thiscall*)(void*);
    auto* profile = *active_view_profile_00f7279c;
    if (!profile) return;
    auto* table = *static_cast<const volatile std::uintptr_t* volatile*>(profile);
    reinterpret_cast<Update>(table[0x34 / 4])(profile);
    profile = *active_view_profile_00f7279c;
    table = *static_cast<const volatile std::uintptr_t* volatile*>(profile);
    reinterpret_cast<Update>(table[0x38 / 4])(profile);
    core::advance_game_server_view_0061d820();
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
} // namespace nr2003::menus
