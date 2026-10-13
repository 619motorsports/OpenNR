#include "view_manager.h"

namespace nr2003::menus {

std::uint8_t view_flag_00f72884 = 0;

ViewManager* __fastcall initialize_view_0060ec90(ViewManager* view, void*) {
    view->resource_cursor = nullptr;
    view->resources = nullptr;
    view->allocation_cursor = nullptr;
    view->allocations = nullptr;
    view->current_resource = nullptr;
    view->value_08 = 0;
    view->value_0c = 0;
    view->value_00 = 0;
    view->value_26 = 0;
    view->dirty = view->flag_12 = view->flag_13 = view->flag_14 = view->flag_15 = 0;
    view->ready = 1;
    view->scale_x = view->scale_y = view->value_1e = view->value_22 = 1.0f;
    return view;
}

std::uint8_t __fastcall view_ready_0060eed0(ViewManager* view, void*) { return view->ready; }
void __fastcall mark_view_dirty_0060eee0(ViewManager* view, void*) { view->dirty = 1; }
void __fastcall view_noop_0060eef0(ViewManager*, void*, std::uint32_t) {}
std::uint32_t __fastcall view_value_0060ef00(ViewManager* view, void*) { return view->value_00; }
std::uint8_t __cdecl view_flag_0060ef10() { return view_flag_00f72884; }

}
