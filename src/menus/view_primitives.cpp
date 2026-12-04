#include "view_list.h"

namespace nr2003::menus {


ViewManager* __fastcall initialize_view_0060ec90(ViewManager* view, void*) {
    return initialize_view_fields(view);
}

std::uint8_t __fastcall view_ready_0060eed0(ViewManager* view, void*) { return view->ready; }
void __fastcall mark_view_dirty_0060eee0(ViewManager* view, void*) { view->dirty = 1; }
void __fastcall view_noop_0060eef0(ViewManager*, void*, std::uint32_t) {}
std::uint32_t __fastcall view_value_0060ef00(ViewManager* view, void*) { return view->value_00; }
std::uint8_t __cdecl view_flag_0060ef10() { return view_flag_00f72884; }

}
