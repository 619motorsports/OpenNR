#include "../platform/ptr32.h"
#include "layout_radio_group.h"
#include "layout_text_methods.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 0060E140..0060E1B6 registers an event binding node on the resource.
__declspec(noinline) std::uint32_t __cdecl register_resource_event_0060e140(
    void* resource, const WindowDialogBinding* binding) {
    if (!resource || !binding) return 0;
    void* node = nullptr;
    if (!mem_allocate_005cfce4(&node, 24) || !node) return 0;
    const auto key = field<std::uint32_t>(const_cast<WindowDialogBinding*>(binding), 4);
    field<std::uint32_t>(node, 0x10) = 0;
    field<std::uint32_t>(node, 0) = key;
    const auto mode = field<std::uint32_t>(const_cast<WindowDialogBinding*>(binding), 8);
    field<std::uint32_t>(node, 0x14) = 0;
    field<std::uint32_t>(node, 8) = mode;
    if (!mode) {
        field<std::uint32_t>(node, 0xC) = field<std::uint32_t>(const_cast<WindowDialogBinding*>(binding), 0xC);
    } else {
        field<std::uint32_t>(node, 0xC) = field<std::uint32_t>(const_cast<WindowDialogBinding*>(binding), 0x10);
    }
    const auto user = field<std::uint32_t>(const_cast<WindowDialogBinding*>(binding), 0x14);
    field<std::uint32_t>(node, 4) = user;
    auto* root = field<void*>(resource, 0x1A9);
    auto* result = insert_layout_event_0060e1f0(root, node);
    field<void*>(resource, 0x1A9) = result;
    return nr::platform::ptr_to_u32(result);
}

// Main 0060A0D0..0060A0E9 forwards the four native callback words.
__declspec(noinline) std::uint32_t __cdecl radio_group_event_adapter_0060a0d0(
    void* arg0, void* arg1, void* group, std::uint32_t arg3) {
    auto* table = field<const volatile std::uintptr_t*>(group, 0);
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*, void*, void*, void*, std::uint32_t)>(
        table[0x78 / 4])(group, arg0, arg1, group, arg3);
}

// Main 0060A5F0..0060A667 selects the clicked radio child and notifies the parent.
__declspec(noinline) std::uint32_t __fastcall handle_radio_group_event_0060a5f0(
    void* group, void*, void*, void* sender, void*, std::uint32_t) {
    const auto count = field<std::int32_t>(group, 0x5AD);
    if (count <= 0) return 0;
    bool not_found = true;
    for (std::int32_t i = 0; i < count; ++i) {
        void* child = field<void*>(group, 0x1AD + static_cast<std::size_t>(i) * 4u);
        if (child == sender) {
            field<std::int32_t>(group, 0x9B5) = i;
            not_found = false;
        } else {
            enable_dialog_action_0060b400(child, nullptr);
        }
    }
    if (not_found) return 0;
    const auto selected = field<std::int32_t>(group, 0x9B5);
    void* selected_child = field<void*>(group, 0x1AD + static_cast<std::size_t>(selected) * 4u);
    const auto identifier = layout_control_identifier_00609ea0(selected_child, nullptr);
    void* parent = field<void*>(group, 0xA);
    auto* table = field<const volatile std::uintptr_t*>(parent, 0);
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*, void*, std::uint32_t, std::uint32_t)>(
        table[0x40 / 4])(parent, group, 0x0AAA3000u, identifier);
}

// Main 0060A670..0060A6C1 enables all children then disables the requested index.
__declspec(noinline) std::uint32_t __fastcall select_radio_group_index_0060a670(
    void* group, void*, std::int32_t index) {
    if (index == field<std::int32_t>(group, 0x9B5) || index < 0) return 0;
    const auto count = field<std::int32_t>(group, 0x5AD);
    if (index >= count) return 0;
    for (std::int32_t i = 0; i < count; ++i) {
        enable_dialog_action_0060b400(field<void*>(group, 0x1AD + static_cast<std::size_t>(i) * 4u), nullptr);
    }
    disable_dialog_action_0060b320(field<void*>(group, 0x1AD + static_cast<std::size_t>(index) * 4u), nullptr);
    field<std::int32_t>(group, 0x9B5) = index;
    return 0;
}

std::uint32_t __fastcall ignore_layout_group_event_0060a510(void*, void*, void*, void*, void*, std::uint32_t) {
    return 0;
}

std::uint32_t __fastcall unhandled_layout_group_event_005ff930(void*, void*, const std::uint32_t*) {
    return 0xF00Eu;
}

std::uint32_t __fastcall enter_layout_group_005fd960(void* group, void*) {
    field<std::uint8_t>(group, 8) = 1;
    return 0;
}

std::uint32_t __fastcall leave_layout_group_005fd970(void* group, void*) {
    field<std::uint8_t>(group, 8) = 0;
    return 0;
}
}
