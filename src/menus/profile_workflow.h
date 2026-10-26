#pragma once

#include "application_profile.h"
#include "view_registry_registration.h"

namespace nr2003::menus {
std::uint32_t __fastcall dispatch_profile_session_00619f20(void*, void*, std::uint32_t*);
std::uint8_t __fastcall preprocess_profile_session_0061a100(void*, void*, std::uint32_t*);
void* __fastcall hit_profile_tooltip_0061a2c0(void*, void*, std::int32_t, std::int32_t);
void __fastcall previous_profile_focus_0061a390(void*, void*);
void* __fastcall first_profile_focus_0061a3e0(void*, void*);
void* __fastcall next_profile_focus_0061a420(void*, void*, void*);
void* __fastcall last_profile_focus_0061a490(void*, void*);
void* __fastcall hit_profile_child_0061a4d0(void*, void*, std::int32_t, std::int32_t);
void* __fastcall hit_view_child_006137c0(void*, void*, std::int32_t, std::int32_t);
std::uint8_t __cdecl profile_event_flag_0060e9a0();
std::uint8_t __fastcall set_profile_hover_00619e90(void*, void*, void*);
std::uint8_t __fastcall set_profile_focus_00619ec0(void*, void*, void*);
void __fastcall update_profile_hover_00619ef0(void*, void*);
std::uint8_t __fastcall select_profile_point_0061a330(void*, void*, const std::uint32_t*);
void __fastcall enter_profile_focus_00619dd0(void*, void*);
void __fastcall leave_profile_focus_00619df0(void*, void*);
std::uint32_t __fastcall enable_cached_view_005fb890(void*, void*);
std::uint32_t __fastcall disable_cached_view_005fb8a0(void*, void*);
std::uint8_t __fastcall register_profile_child_00619e20(void*, void*, void*);
std::uint8_t __fastcall add_cached_view_child_005fbad0(void*, void*, void*);
bool __fastcall bind_view_identity_00613780(void*, void*, void*, void*);
std::uint8_t __fastcall remove_profile_child_00619e60(void*, void*, void*);
std::uint8_t __fastcall remove_cached_view_child_005fbc00(void*, void*, void*);
void __fastcall unbind_view_identity_00613790(void*, void*, void*);
void __fastcall unbind_view_identity_bridge_006137a0(void*, void*, void*);
void __fastcall clear_view_parent_00609d20(void*, void*, void*);
void __fastcall notify_cached_child_removed_005fc530(void*, void*, void*);
void __cdecl remove_profile_allocation_0060eae0(void*, void*);
std::uint8_t __fastcall delete_cached_view_child_005fbbd0(void*, void*, void*);

namespace profile_detail {
template<class Result, class... Args> Result invoke(void* object, std::uint32_t offset, Args... args) {
    auto* table = pump_detail::field<const volatile std::uintptr_t*>(object, 0);
    return reinterpret_cast<Result(__thiscall*)(void*, Args...)>(table[offset / 4])(object, args...);
}
}
}
