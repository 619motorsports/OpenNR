#include "layout_multiline_events.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 00609CB0..00609CD1.
std::uint32_t __fastcall acquire_layout_focus_00609cb0(void* control, void*) {
    using AcquireFocusFn = std::uint32_t (__fastcall*)(void*, void*);

    const std::uint8_t enabled = field<std::uint8_t>(control, 0x8F);
    if (enabled != 0) {
        field<std::uint8_t>(control, 9) = 1;
    }

    void* const parent = field<void*>(control, 4);
    if (parent == nullptr) {
        return enabled;
    }

    const std::uint8_t parent_focused = field<std::uint8_t>(parent, 9);
    if (parent_focused != 0) {
        return parent_focused;
    }

    auto* const vtable = *static_cast<void* const* const*>(parent);
    return reinterpret_cast<AcquireFocusFn>(vtable[0x14 / 4])(parent, nullptr);
}

// NR2003.exe 00609CE0..00609D09.
std::uint32_t __fastcall release_layout_focus_00609ce0(void* control, void*, void* input) {
    using ReleaseFocusFn = std::uint32_t (__fastcall*)(void*, void*, void*);

    void* const parent = field<void*>(control, 4);
    field<std::uint8_t>(control, 9) = 0;
    if (parent == nullptr) {
        return 0;
    }

    std::uint32_t result = layout_parent_chain_contains_0060a410(parent, nullptr, input);
    if (static_cast<std::uint8_t>(result) == 0) {
        auto* const vtable = *static_cast<void* const* const*>(parent);
        result = reinterpret_cast<ReleaseFocusFn>(vtable[0x18 / 4])(parent, nullptr, input);
    }
    return result;
}

// NR2003.exe 00609D10..00609D19.
std::uint32_t __fastcall bind_layout_event_view_00609d10(void* control, void*, std::uint32_t view) {
    field<std::uint32_t>(control, 0xA) = view;
    return view;
}

// NR2003.exe 0060A390..0060A3BE.
std::uint32_t __fastcall layout_group_views_bound_0060a390(void* group, void*) {
    const std::int32_t count = field<std::int32_t>(group, 0x5AD);
    std::uint32_t index = 0;
    if (count > 0) {
        auto* const children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(group) + 0x1AD);
        for (std::int32_t i = 0; i < count; ++i) {
            if (field<void*>(children[i], 0xA) == nullptr) {
                return index & 0xFFFFFF00u;
            }
            index += 1u;
        }
    }
    return (index & 0xFFFFFF00u) | 1u;
}

// NR2003.exe 0060A3C0..0060A40E.
std::uint32_t __fastcall append_layout_group_child_0060a3c0(void* group, void*, void* child) {
    using HasFocusChildrenFn = std::uint32_t (__fastcall*)(void*, void*);

    const std::uint32_t index = field<std::uint32_t>(group, 0x5AD);
    field<void*>(child, 4) = group;
    field<void*>(group, 0x1ADu + index * 4u) = child;
    field<std::uint32_t>(group, 0x5AD) = index + 1u;

    auto* const vtable = *static_cast<void* const* const*>(child);
    std::uint32_t result = reinterpret_cast<HasFocusChildrenFn>(vtable[0x5C / 4])(child, nullptr);
    if (static_cast<std::uint8_t>(result) != 0) {
        const std::uint32_t focus_index = field<std::uint32_t>(group, 0x9B1);
        field<void*>(group, 0x5B1u + focus_index * 4u) = child;
        result = focus_index + 1u;
        field<std::uint32_t>(group, 0x9B1) = result;
    }
    return result;
}

// NR2003.exe 0060A410..0060A42C.
std::uint32_t __fastcall layout_parent_chain_contains_0060a410(void* parent, void*, void* node) {
    auto cursor = reinterpret_cast<std::uintptr_t>(node);
    if (cursor == 0) {
        return 0;
    }
    do {
        cursor = field<std::uintptr_t>(reinterpret_cast<void*>(cursor), 4);
        if (cursor == reinterpret_cast<std::uintptr_t>(parent)) {
            return (static_cast<std::uint32_t>(cursor) & 0xFFFFFF00u) | 1u;
        }
    } while (cursor != 0);
    return 0;
}

// NR2003.exe 0060A430..0060A43D.
std::uint32_t __fastcall layout_group_has_focus_children_0060a430(void* group, void*) {
    return field<std::int32_t>(group, 0x9B1) > 0 ? 1u : 0u;
}

// NR2003.exe 0060A440..0060A470.
std::uint32_t __fastcall dispatch_layout_group_focus_0060a440(void* group, void*, std::uint32_t argument) {
    using FocusEventFn = std::uint32_t (__fastcall*)(void*, void*, std::uint32_t);

    const std::int32_t count = field<std::int32_t>(group, 0x9B1);
    std::uint8_t combined = 0;
    std::uint32_t result = 0;
    if (count > 0) {
        auto* const children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(group) + 0x5B1);
        for (std::int32_t i = 0; i < count; ++i) {
            void* const child = children[i];
            auto* const vtable = *static_cast<void* const* const*>(child);
            result = reinterpret_cast<FocusEventFn>(vtable[0x60 / 4])(child, nullptr, argument);
            combined |= static_cast<std::uint8_t>(result);
        }
    }
    return (result & 0xFFFFFF00u) | combined;
}
}
