#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr2003::menus {

struct ViewListNode { void* value; ViewListNode* next; };
#pragma pack(push, 1)
struct ViewManager {
    std::uint32_t value_00;
    void* current_resource;
    std::uint32_t value_08, value_0c;
    std::uint8_t ready, dirty, flag_12, flag_13, flag_14, flag_15;
    float scale_x, scale_y, value_1e, value_22;
    std::uint32_t value_26;
    ViewListNode* resources;
    ViewListNode* resource_cursor;
    ViewListNode* allocations;
    ViewListNode* allocation_cursor;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ViewManager) == 0x3A), "");
NR_ASSERT_LAYOUT_32((offsetof(ViewManager, scale_x) == 0x16), "");
NR_ASSERT_LAYOUT_32((offsetof(ViewManager, resources) == 0x2A), "");
NR_ASSERT_LAYOUT_32((offsetof(ViewManager, allocation_cursor) == 0x36), "");

extern std::uint8_t view_flag_00f72884;
extern ViewManager* view_manager_00f728a0;
extern std::int32_t view_selector_007564d8;
ViewManager* __cdecl get_view_manager_0060ebc0();
void __cdecl cleanup_view_manager_0060ec50();
bool __cdecl release_view_resource_0060eb30(void*);
void __fastcall dispose_view_0060ece0(ViewManager*, void*);
bool __fastcall release_view_object_0060fab0(ViewManager*, void*, void*);
bool __fastcall select_view_resource_0060f730(ViewManager*, void*, void*);
bool __fastcall rotate_view_resource_0060f750(ViewManager*, void*, void*);
bool __fastcall activate_view_resource_0060f7f0(ViewManager*, void*, void*);
void __fastcall notify_view_resource_removed_00613740(void*, void*);
std::uint32_t __fastcall set_view_resource_value_006138c0(void*, void*, std::uint32_t);
void* __fastcall get_view_resource_006137b0(void*, void*);
std::uint32_t __fastcall clear_view_resource_value_00613760(void*, void*);
ViewManager* __fastcall initialize_view_0060ec90(ViewManager*, void*);
std::uint8_t __fastcall view_ready_0060eed0(ViewManager*, void*);
void __fastcall mark_view_dirty_0060eee0(ViewManager*, void*);
void __fastcall view_noop_0060eef0(ViewManager*, void*, std::uint32_t);
std::uint32_t __fastcall view_value_0060ef00(ViewManager*, void*);
std::uint8_t __cdecl view_flag_0060ef10();
void check_view_primitives();
void check_view_selection();

}
