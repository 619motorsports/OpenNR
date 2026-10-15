#pragma once

#include "view_object_initialize.h"
#include "resource_objects.h"

namespace nr2003::menus {

void __cdecl mem_free_005cfccc(void*);
void __fastcall sort_registry_resources_006115e0(ViewRegistry*, void*, void*);
void __fastcall draw_view_registry_006112a0(ViewRegistry*, void*);
void __fastcall move_view_registry_00611760(ViewRegistry*, void*, std::int32_t, std::int32_t);
void __fastcall resize_view_registry_00611820(ViewRegistry*, void*, std::int32_t, std::int32_t);
bool __fastcall view_object_ready_005fc770(void*, void*);
void __fastcall view_object_idle_005fc780(void*, void*);
std::uint32_t __fastcall view_object_code_006136a0(void*, void*, std::uint32_t);
std::int32_t __fastcall view_resource_order_005fc7d0(void*, void*);
void __fastcall view_resource_notify_005fc7e0(void*, void*);
std::uint8_t __fastcall view_resource_live_005fc7f0(void*, void*);
bool __fastcall view_resource_ready_005fc800(void*, void*);
void __fastcall view_resource_entry_12_005fc810(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall view_resource_entry_11_005fc820(void*, void*);
bool __fastcall view_resource_entry_13_005fc830(void*, void*, std::uint32_t);
void __fastcall view_resource_entry_15_005fc840(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall view_resource_entry_14_005fc850(void*, void*);
bool __fastcall view_resource_entry_16_005fc860(void*, void*, std::uint32_t);
bool __fastcall view_resource_entry_17_005fc870(void*, void*);
bool __fastcall view_resource_entry_18_005fc880(void*, void*);
void __fastcall view_resource_entry_19_005fc890(void*, void*, std::uint32_t);
void __fastcall view_resource_entry_20_005fc8a0(void*, void*, std::uint32_t);
std::uint32_t __fastcall view_resource_contains_005fc8b0(void*, void*, std::int32_t, std::int32_t);
bool __fastcall view_resource_entry_24_005fc8f0(void*, void*);
bool __fastcall view_resource_entry_25_005fc900(void*, void*);
void __fastcall dispose_view_resource_base_00615080(void*, void*);
void* __fastcall destroy_view_resource_00613950(void*, void*, std::uint32_t);
void* __fastcall destroy_view_resource_base_00616f30(void*, void*, std::uint32_t);
void __fastcall invalidate_child_view_resource_00613930(void*, void*);
void __fastcall set_view_resource_order_006151b0(void*, void*, std::int32_t);
void __fastcall hide_view_resource_006151e0(void*, void*);
void __fastcall show_view_resource_00615200(void*, void*);
void __fastcall move_view_resource_006150d0(void*, void*, std::int32_t, std::int32_t);
void __fastcall resize_view_resource_00615140(void*, void*, std::int32_t, std::int32_t);
void __fastcall attach_view_resource_registry_00615220(void*, void*, ViewRegistry*);
void __fastcall draw_child_view_resource_00613880(void*, void*, std::int32_t, std::int32_t);
void __fastcall move_child_view_resource_00613890(void*, void*, std::int32_t, std::int32_t);
void __fastcall resize_child_view_resource_006138d0(void*, void*, std::int32_t, std::int32_t);

}
