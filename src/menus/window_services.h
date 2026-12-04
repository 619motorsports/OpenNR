#pragma once

#include <cstdint>

namespace nr2003::menus {
extern std::uint8_t foreground_input_ring_00f75154[];
extern std::uint8_t foreground_input_storage_00f72940[];
extern std::uint8_t view_input_storage_00f751a0[];
extern std::uint8_t view_tick_storage_00f77c48[];

std::uint32_t __cdecl begin_resource_manager_00612ac0();
std::uint32_t __fastcall begin_foreground_input_006197d0(void*, void*,
    std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::uint32_t);
void __fastcall end_foreground_input_00619830(void*, void*);
std::uint32_t __cdecl begin_view_event_rings_0061a5d0();
void __cdecl end_view_event_rings_0061a610();
void __cdecl end_primary_registry_00611980();

std::uint32_t __fastcall begin_input_object_005d0f20(void*, void*,
    std::int32_t, std::int32_t, std::int32_t, std::int32_t);
std::uint8_t __cdecl input_preflight_005d1170();
std::uint8_t __fastcall input_object_ready_005d1180(void*, void*);
void __fastcall clear_input_flags_005d0fc0(void*, void*);
std::uint8_t __fastcall update_foreground_input_00619840(void*, void*);
std::uint32_t __fastcall activate_input_object_00619940(void*, void*);
void __cdecl clear_view_overlay_00610490();

// Session window lifecycle providers.
std::uint8_t __cdecl begin_window_dialogs_00603df0();
void __cdecl end_window_dialogs_00603ed0();
void __cdecl end_resource_manager_00612ad0();
}

namespace nr2003::server {
std::uint32_t __fastcall begin_foreground_input_006192e0(void*, void*,
    std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::uint32_t);
void __fastcall end_foreground_input_00619340(void*, void*);

std::uint32_t __fastcall begin_input_object_005d0a30(void*, void*,
    std::int32_t, std::int32_t, std::int32_t, std::int32_t);
void __fastcall clear_input_flags_005d0ad0(void*, void*);
std::uint8_t __fastcall update_foreground_input_00619350(void*, void*);
void __fastcall set_foreground_rectangle_00619540(void*, void*,
    std::uint32_t left, std::uint32_t top, std::uint32_t right, std::uint32_t bottom);
}
