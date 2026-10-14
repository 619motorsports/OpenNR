#pragma once

#include <cstddef>
#include <cstdint>

namespace nr2003::menus {

extern const std::byte view_object_table_006fa028[];
void __fastcall dispose_view_object_006135c0(void*, void*);
void* __fastcall destroy_view_object_00613900(void*, void*, std::uint32_t);
bool __fastcall activate_view_object_00613620(void*, void*);
void __fastcall deactivate_view_object_00613630(void*, void*);
void __fastcall notify_view_object_00613640(void*, void*);
void __fastcall forward_view_object_00613660(void*, void*);
void __fastcall move_view_object_00613670(void*, void*, const std::int32_t*);
void __fastcall enable_view_object_006136b0(void*, void*);
void __fastcall disable_view_object_006136d0(void*, void*);

}
