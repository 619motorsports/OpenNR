#pragma once

#include "view_event_graph.h"

namespace nr2003::menus {

// Native storage views. Their complete extents remain unproven.
extern void* volatile active_view_profile_00f7279c[];
extern void* volatile acquired_view_profile_00f727a0[];
extern void* volatile application_view_00f727b0[];
extern const double view_profile_decay_006f8e38[];
extern std::int32_t pending_view_overlay_007564d4[];
extern std::uint32_t view_overlay_message_00f72888[];
extern std::uint32_t view_overlay_active_message_00f7288c[];
extern std::uint8_t view_input_ring_00f77c20[];
extern std::uint8_t view_tick_ring_00f77c34[];
extern std::int32_t view_tick_previous_00756678[];
extern std::uint32_t view_tick_sequence_00f78148[];

void* __cdecl get_application_view_005fb040();
void __cdecl acquire_view_profile_005fb5b0();
void __cdecl update_acquired_view_005fb630();
void __cdecl release_view_profile_005fb650();
void __cdecl advance_active_view_005fb680();
void __cdecl select_view_overlay_00610550(std::uint32_t);
void __cdecl defer_view_overlay_006105a0(std::uint32_t);
std::uint32_t __fastcall enter_foreground_view_006199a0(void*, void*);
std::uint32_t __fastcall leave_foreground_view_006199e0(void*, void*);
std::int32_t __fastcall input_pointer_x_005d0fe0(void*, void*);
std::int32_t __fastcall input_pointer_y_005d0ff0(void*, void*);
std::int32_t __fastcall scaled_pointer_x_00619ab0(void*, void*);
std::int32_t __fastcall scaled_pointer_y_00619af0(void*, void*);
void __cdecl emit_view_ticks_0061a6d0();
std::uint8_t __cdecl poll_view_event_0061a750(std::uint32_t*);
std::uint8_t __fastcall query_view_drag_00613800(void*, void*, std::int32_t, std::int32_t);
std::uint8_t __fastcall query_view_close_00613820(void*, void*, std::int32_t, std::int32_t);
void __fastcall move_view_object_bridge_0060fc60(ViewManager*, void*, void*, std::uint32_t*);
void __cdecl move_view_object_0060ea60(void*, std::uint32_t*);
void __fastcall wait_view_close_0060f220(ViewManager*, void*, void*);
void __fastcall drag_view_object_0060f290(ViewManager*, void*, void*);
std::uint8_t __fastcall preprocess_view_event_0060f180(ViewManager*, void*, std::uint32_t*);
void __fastcall pump_view_manager_0060efc0(ViewManager*, void*);

namespace pump_detail {
template<class T> volatile T& field(void* object, std::size_t offset) {
    return *reinterpret_cast<volatile T*>(static_cast<std::uint8_t*>(object) + offset);
}
inline void invoke(void* object, std::size_t offset) {
    auto* table = field<const volatile std::uintptr_t*>(object, 0);
    reinterpret_cast<void(__thiscall*)(void*)>(table[offset / 4])(object);
}
}
}
