#pragma once

#include <cstddef>
#include <cstdint>

namespace nr2003::menus {

struct ViewListNode { void* value; ViewListNode* next; };
#pragma pack(push, 1)
struct ViewManager {
    std::uint32_t value_00, value_04, value_08, value_0c;
    std::uint8_t ready, dirty, flag_12, flag_13, flag_14, flag_15;
    float scale_x, scale_y, value_1e, value_22;
    std::uint32_t value_26;
    ViewListNode* resources;
    ViewListNode* resource_cursor;
    ViewListNode* allocations;
    ViewListNode* allocation_cursor;
};
#pragma pack(pop)
static_assert(sizeof(ViewManager) == 0x3A);
static_assert(offsetof(ViewManager, scale_x) == 0x16);
static_assert(offsetof(ViewManager, resources) == 0x2A);
static_assert(offsetof(ViewManager, allocation_cursor) == 0x36);

extern std::uint8_t view_flag_00f72884;
ViewManager* __fastcall initialize_view_0060ec90(ViewManager*, void*);
std::uint8_t __fastcall view_ready_0060eed0(ViewManager*, void*);
void __fastcall mark_view_dirty_0060eee0(ViewManager*, void*);
void __fastcall view_noop_0060eef0(ViewManager*, void*, std::uint32_t);
std::uint32_t __fastcall view_value_0060ef00(ViewManager*, void*);
std::uint8_t __cdecl view_flag_0060ef10();
void check_view_primitives();

}
