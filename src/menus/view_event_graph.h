#pragma once
#include "../platform/msvc_alias.h"

#include "view_manager.h"
#include "view_registry.h"

namespace nr2003::menus {

struct ViewAllocationEvent { void* resource; std::uint32_t value; };
NR_ASSERT_LAYOUT_32((sizeof(ViewAllocationEvent) == 8), "");
extern std::uint8_t view_draw_enabled_00f72869[];
extern std::uint8_t view_draw_active_00f7286a[];
extern std::int32_t view_draw_countdown_00f7286c[];

void __fastcall finish_view_callback_00613700(void*, void*);
void* __fastcall hit_registry_resource_006118c0(ViewRegistry*, void*, std::int32_t, std::int32_t);
void* __fastcall hit_registry_object_00611740(ViewRegistry*, void*, std::int32_t, std::int32_t);
void __fastcall dispatch_view_event_0060f380(ViewManager*, void*, std::uint32_t*);
void __fastcall advance_view_resources_0060f670(ViewManager*, void*);
void __cdecl advance_view_draw_0060f6c0();
void* __fastcall add_view_allocation_event_0060f540(ViewManager*, void*, void*, std::uint32_t);
void __fastcall remove_view_allocation_event_0060f5a0(ViewManager*, void*, void*, std::uint32_t);
std::uint8_t __fastcall register_view_resource_0060f910(ViewManager*, void*, void*);

}
