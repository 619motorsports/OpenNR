#include "layout_control_lifetime.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 00609BD0..00609C0A reads the right subtree after releasing the left one.
__declspec(noinline) void __cdecl free_layout_event_tree_00609bd0(void* node) {
    struct Capture { void* node; void* left; void* right; }; volatile Capture saved;
    saved.node = node;
    if (!saved.node) return;
    saved.left = field<void*>(saved.node, 0x10);
    __asm {
        push saved.left
        call free_layout_event_tree_00609bd0
    }
    saved.right = field<void*>(saved.node, 0x14);
    __asm {
        push saved.right
        call free_layout_event_tree_00609bd0
    }
    field<std::uint32_t>(saved.node, 0xC) = 0;
    field<void*>(saved.node, 0x10) = nullptr;
    field<void*>(saved.node, 0x14) = nullptr;
    __asm {
        push saved.node
        call mem_free_005cfccc
        add esp, 0Ch
    }
}

// Main 00609C10..00609C2D clears the current root only after recursive release.
__declspec(noinline) void __fastcall clear_layout_event_tree_00609c10(void* control, void*) {
    auto* root = field<void*>(control, 0x1A9);
    free_layout_event_tree_00609bd0(root);
    field<void*>(control, 0x1A9) = nullptr;
}

// Main 00609C30..00609C76 retains each pending resource through the getter.
__declspec(noinline) void __fastcall dispose_layout_control_base_00609c30(void* control, void*) {
    auto* first = field<void*>(control, 0x17);
    field<void* const*>(control, 0) = layout_control_table_006f9a30;
    if (first) {
        __asm {
            push first
            call resource_manager_00611db0
            mov ecx, eax
            call ResourceManager::release_00612950
        }
        field<void*>(control, 0x17) = nullptr;
    }
    auto* second = field<void*>(control, 0x1F);
    if (second) {
        __asm {
            push second
            call resource_manager_00611db0
            mov ecx, eax
            call ResourceManager::release_00612950
        }
        field<void*>(control, 0x1F) = nullptr;
    }
    clear_layout_event_tree_00609c10(control, nullptr);
}

// Main 00609FE0..0060A002 reads the deletion flag after disposal.
__declspec(noinline) void* __fastcall destroy_layout_control_00609fe0(void* control, void*, std::uint32_t flags) {
    dispose_layout_control_base_00609c30(control, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&flags) & 1u) && control) mem_free_005cfccc(control);
    return control;
}

// Main 0061AC20..0061AC2A.
__declspec(noinline) void __fastcall dispose_layout_button_base_0061ac20(void* control, void*) {
    field<void* const*>(control, 0) = layout_button_base_table_006f94f8;
    dispose_layout_control_base_00609c30(control, nullptr);
}
}
