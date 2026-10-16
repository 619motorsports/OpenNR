#pragma once

#include "view_manager_pump.h"

namespace nr2003::menus {
extern std::uint32_t application_view_mode_00f727b4[];
extern std::uint8_t application_fullscreen_00f72871[];
extern const double renderer_mode_aspect_limit_006f85d0[];

void __fastcall set_previous_application_view_005fb050(void*, void*, void*);
void __fastcall push_application_view_005fafa0(void*, void*);
void __fastcall replace_application_view_005fafd0(void*, void*);
void __fastcall pop_application_view_005fb000(void*, void*);
void __cdecl clear_application_view_005fb020();
std::uint32_t __cdecl activate_application_view_005fb070();
void __cdecl deactivate_application_view_005fb280();
void __cdecl run_application_views_005fb6a0();
void __cdecl route_application_event_005fb6e0(std::uint32_t*);
void __cdecl clear_application_registry_flag_005fba00();
void __cdecl set_view_resource_hook_0060e850(std::uint32_t);
void __cdecl set_view_event_hook_0060e890(std::uint32_t);
void __cdecl request_view_exit_0060e930();
void __cdecl run_view_manager_0060e910();
std::uint8_t __cdecl application_fullscreen_0060e2a0();
std::uint32_t __cdecl query_renderer_modes_005d35a0(void**, std::uint32_t);
std::uint32_t __cdecl select_renderer_mode_005d3600(void*);
std::uint32_t __fastcall select_view_mode_0060edd0(ViewManager*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall set_foreground_rectangle_00619a30(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall set_input_rectangle_005d10b0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
}
