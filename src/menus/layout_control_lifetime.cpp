#include "layout_control_lifetime.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 00609BD0..00609C0A. Reads the right subtree after releasing the left one.
void __cdecl free_layout_event_tree_00609bd0(void* node) {
    if (!node) return;
    free_layout_event_tree_00609bd0(field<void*>(node, 0x10));
    free_layout_event_tree_00609bd0(field<void*>(node, 0x14));
    field<std::uint32_t>(node, 0xC) = 0;
    field<void*>(node, 0x10) = nullptr;
    field<void*>(node, 0x14) = nullptr;
    mem_free_005cfccc(node);
}

// NR2003.exe 00609C10..00609C2D. Clears the current root only after recursive release.
void __fastcall clear_layout_event_tree_00609c10(void* control, void*) {
    auto* root = field<void*>(control, 0x1A9);
    free_layout_event_tree_00609bd0(root);
    field<void*>(control, 0x1A9) = nullptr;
}

// NR2003.exe 00609C30..00609C76.
void __fastcall dispose_layout_control_base_00609c30(void* control, void*) {
    auto* first = field<void*>(control, 0x17);
    field<void* const*>(control, 0) = layout_control_table_006f9a30;
    if (first) {
        resource_manager_00611db0()->release_00612950(first);
        field<void*>(control, 0x17) = nullptr;
    }
    auto* second = field<void*>(control, 0x1F);
    if (second) {
        resource_manager_00611db0()->release_00612950(second);
        field<void*>(control, 0x1F) = nullptr;
    }
    clear_layout_event_tree_00609c10(control, nullptr);
}

// NR2003.exe 00609FE0..0060A002. Reads the deletion flag after disposal.
void* __fastcall destroy_layout_control_00609fe0(void* control, void*, std::uint32_t flags) {
    dispose_layout_control_base_00609c30(control, nullptr);
    if ((flags & 1u) && control) mem_free_005cfccc(control);
    return control;
}

// NR2003.exe 0061AC20..0061AC2A.
void __fastcall dispose_layout_button_base_0061ac20(void* control, void*) {
    field<void* const*>(control, 0) = layout_button_base_table_006f94f8;
    dispose_layout_control_base_00609c30(control, nullptr);
}
}
