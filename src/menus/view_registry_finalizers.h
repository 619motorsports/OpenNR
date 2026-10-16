#pragma once

#include "view_manager.h"

namespace nr2003::menus {

extern std::uint8_t registry_overlay_ready_007564d0[];
extern std::uint8_t registry_overlay_guard_007564d1[];
extern void* registry_overlay_resources_00f72810[];
extern std::int32_t registry_overlay_width_00f72874[];
extern std::int32_t registry_overlay_height_00f72878[];
extern std::uint32_t registry_overlay_index_00f7287c[];
extern void* registry_load_overlay_00f72880[];
extern const float registry_load_scale_y_006ef608[];
extern const float registry_load_scale_x_006ef60c[];
extern const float registry_timing_threshold_006ef604[];
extern const float registry_timing_samples_006ea630[];
extern const double registry_timing_minimum_006f0688[];
using RegistryConsoleQuery = const std::uint16_t*(__thiscall*)(void*);
extern RegistryConsoleQuery* registry_console_query_006e9608[];
extern std::uint8_t registry_timing_state_00f72820[];

std::uint32_t __cdecl registry_overlay_disabled_00610480();
std::uint32_t __fastcall registry_view_offset_00610780(ViewManager*, void*);
void __fastcall finish_registry_overlay_006105b0(ViewManager*, void*);
void __cdecl finish_registry_load_00610640();
void __fastcall advance_registry_timing_0060fcb0(void*, void*);

}
