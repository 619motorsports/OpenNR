#include "layout_control_lifetime.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 0060D2D0..0060D326 clears array fields only when the old array exists.
__declspec(noinline) void* __fastcall destroy_layout_button_list_0060d2d0(void* control, void*, std::uint32_t) {
    struct Capture { void* control; std::uint32_t flags; }; volatile Capture saved;
    saved.control = control;
    field<void* const*>(saved.control, 0) = layout_button_list_table_006f9cf8;
    auto* values = field<void*>(saved.control, 0x1D6);
    if (values) {
        mem_free_005cfccc(values);
        field<void*>(saved.control, 0x1D6) = nullptr;
        field<std::uint32_t>(saved.control, 0x1CA) = 0;
        field<std::uint32_t>(saved.control, 0x1CE) = 0;
    }
    dispose_layout_button_base_0061ac20(saved.control, nullptr);
    __asm {
        movzx eax, byte ptr [ebp+8]
        mov saved.flags, eax
    }
    if (saved.flags & 1u) mem_free_005cfccc(saved.control);
    return saved.control;
}

// Main 0060BDC0..0060BE16 destroys the current child before list cleanup.
__declspec(noinline) void __fastcall dispose_layout_label_button_0060bdc0(void* control, void*) {
    auto* child = field<void*>(control, 0x12);
    field<void* const*>(control, 0) = layout_label_button_table_006f9e08;
    if (child) {
        auto* table = field<const volatile std::uintptr_t*>(child, 0);
        reinterpret_cast<void*(__thiscall*)(void*, std::uint32_t)>(table[1])(child, 1);
        field<void*>(control, 0x12) = nullptr;
        field<void*>(control, 0x1FA) = nullptr;
    }
    field<void* const*>(control, 0) = layout_button_list_table_006f9cf8;
    auto* values = field<void*>(control, 0x1D6);
    if (values) {
        mem_free_005cfccc(values);
        field<void*>(control, 0x1D6) = nullptr;
        field<std::uint32_t>(control, 0x1CA) = 0;
        field<std::uint32_t>(control, 0x1CE) = 0;
    }
    dispose_layout_button_base_0061ac20(control, nullptr);
}

// Main 0060D360..0060D381 reads the original public flag after callbacks.
__declspec(noinline) void* __fastcall destroy_layout_label_button_0060d360(void* control, void*, std::uint32_t) {
    struct Capture { void* control; std::uint32_t flags; }; volatile Capture saved;
    saved.control = control;
    dispose_layout_label_button_0060bdc0(saved.control, nullptr);
    __asm {
        movzx eax, byte ptr [ebp+8]
        mov saved.flags, eax
    }
    if ((saved.flags & 1u) && saved.control) mem_free_005cfccc(saved.control);
    return saved.control;
}

// Main 0060B810..0060B8E4 releases bitmap resources only under the initial ownership byte.
__declspec(noinline) void __fastcall dispose_layout_bitmap_button_0060b810(void* control, void*) {
    const auto owns = field<std::uint8_t>(control, 0x16);
    field<void* const*>(control, 0) = layout_button_table_006f9d80;
    if (owns) {
        auto* child = field<void*>(control, 0x12);
        if (child) {
            auto* table = field<const volatile std::uintptr_t*>(child, 0);
            reinterpret_cast<void*(__thiscall*)(void*, std::uint32_t)>(table[1])(child, 1);
        }
        auto* first = field<void*>(control, 0x1FE);
        field<void*>(control, 0x12) = nullptr;
        field<void*>(control, 0x202) = nullptr;
        if (first) {
            __asm {
                push first
                call resource_manager_00611db0
                mov ecx, eax
                call ResourceManager::release_00612950
            }
        }
        constexpr std::uint32_t offsets[] = {0x1FA, 0x1F6, 0x1F2, 0x1EE};
        for (const auto offset : offsets) {
            auto* resource = field<void*>(control, offset);
            if (resource) {
                __asm {
                    push resource
                    call resource_manager_00611db0
                    mov ecx, eax
                    call ResourceManager::release_00612950
                }
            }
        }
    }
    field<void* const*>(control, 0) = layout_button_list_table_006f9cf8;
    auto* values = field<void*>(control, 0x1D6);
    if (values) {
        mem_free_005cfccc(values);
        field<void*>(control, 0x1D6) = nullptr;
        field<std::uint32_t>(control, 0x1CA) = 0;
        field<std::uint32_t>(control, 0x1CE) = 0;
    }
    dispose_layout_button_base_0061ac20(control, nullptr);
}

// Main 0060D330..0060D351 reads the original public flag after callbacks.
__declspec(noinline) void* __fastcall destroy_layout_bitmap_button_0060d330(void* control, void*, std::uint32_t) {
    struct Capture { void* control; std::uint32_t flags; }; volatile Capture saved;
    saved.control = control;
    dispose_layout_bitmap_button_0060b810(saved.control, nullptr);
    __asm {
        movzx eax, byte ptr [ebp+8]
        mov saved.flags, eax
    }
    if ((saved.flags & 1u) && saved.control) mem_free_005cfccc(saved.control);
    return saved.control;
}
}
