#pragma once
#include "../platform/msvc_alias.h"

#include "profile_workflow.h"

namespace nr2003::menus {
extern const char layout_directory_007564c8[];
extern std::uint8_t layout_text_catalog_00f72794[];

// Three native stack words shared with the record constructors.
struct LayoutCursor { std::uint32_t base, current, count; };
NR_ASSERT_LAYOUT_32((sizeof(LayoutCursor) == 12), "");

std::uint8_t __fastcall activate_cached_view_005fb8e0(void*, void*);
void __fastcall deactivate_cached_view_005fba20(void*, void*);
void __fastcall dispose_cached_view_005fb830(void*, void*);
void* __fastcall destroy_cached_view_005fc7a0(void*, void*, std::uint32_t);
void __fastcall dispose_profile_session_00619dc0(void*, void*);
void* __fastcall destroy_profile_session_0061a5a0(void*, void*, std::uint32_t);
std::uint8_t __fastcall bind_cached_view_00613770(void*, void*, void*);
std::uint32_t* __fastcall cached_view_rectangle_006137f0(void*, void*);
std::uint8_t __cdecl instantiate_layout_0060dcf0(void*, void*, void*);
std::uint8_t __cdecl load_view_layout_0060de10(void*, const char*, void*, void**);
void __cdecl release_layout_resources_0060df60(void*, void*);
void __cdecl free_view_layout_0060dfc0(void*, void*);
void __cdecl dispatch_layout_event_0060dff0(void*, void*, std::int32_t, std::uint32_t);
void* __cdecl find_layout_record_0060e070(void*, const char*);
void __cdecl bind_layout_events_0060e1c0(void*, void*);
void __cdecl position_layout_0060d4d0(void*, void*);
std::uint8_t __cdecl create_layout_resource_0060d680(LayoutCursor*);
void __cdecl bind_layout_event_0060e0b0(void*, void*);
void* __cdecl insert_layout_event_0060e1f0(void*, void*);
void* __cdecl find_layout_event_0060e250(void*, std::int32_t);
void __fastcall invoke_layout_handler_005fadc0(void*, void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t*);
std::uint32_t __fastcall move_layout_resource_00609fb0(void*, void*, const std::uint32_t*);
}
