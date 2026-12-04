#pragma once

#include "view_object.h"
#include "view_registry_geometry.h"

namespace nr2003::menus {

extern void* const view_resource_table_006fa058[28];
extern void* const view_resource_base_table_006fa4c0[26];
std::int32_t __cdecl mem_allocate_005cfce4(void**, std::uint32_t);
void* __fastcall initialize_view_object_006134b0(void*, void*, void*);
void* __fastcall initialize_view_resource_00613840(void*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, void*, void*);
void* __fastcall initialize_view_resource_base_00614fd0(void*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
void* __fastcall invalidate_view_resource_006150b0(void*, void*);
void __fastcall view_object_noop_006136f0(void*, void*);
ViewRegistry* __fastcall invalidate_registry_rectangle_00611940(ViewRegistry*, void*, const std::int32_t*);
ViewRegistry* __fastcall invalidate_primary_registry_00611930();

}
