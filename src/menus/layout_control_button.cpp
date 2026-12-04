#include "layout_controls.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 0060B460..0060B634.
void* __fastcall initialize_layout_control_0060b460(void* control, void*, LayoutCursor* cursor) {
    initialize_layout_button_list_0060ac10(control, nullptr, cursor);
    auto* record = field<void*>(cursor, 4);
    field<void*>(control, 0x1DA) = nullptr;
    field<void*>(control, 0x1DE) = nullptr;
    field<void*>(control, 0x1E2) = nullptr;
    field<void*>(control, 0x1E6) = nullptr;
    field<void*>(control, 0x1EA) = nullptr;
    field<void* const*>(control, 0) = layout_button_table_006f9d80;
    for (std::uint32_t i = 0; i < 5; ++i) {
        field<std::uint32_t>(control, 0x1EE + i * 4u) = field<std::uint32_t>(control, 0x1DA + i * 4u);
    }
    field<std::uint8_t>(control, 0x16) = 0;

    const auto* first_name = static_cast<const char*>(record) + 0x1CC;
    auto* first = load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, first_name);
    field<void*>(control, 0x1DA) = first;
    auto* second = load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, static_cast<const char*>(record) + 0x1ED);
    field<void*>(control, 0x1DE) = second;
    auto* third = load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, static_cast<const char*>(record) + 0x20E);
    field<void*>(control, 0x1E2) = third;
    auto* fourth = load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, static_cast<const char*>(record) + 0x22F);
    field<void*>(control, 0x1E6) = fourth;

    if (!first) {
        if (second) resource_manager_00611db0()->release_00612950(second);
        if (third) resource_manager_00611db0()->release_00612950(third);
        if (fourth) resource_manager_00611db0()->release_00612950(fourth);
        return control;
    }

    if (!second) {
        field<void*>(control, 0x1DE) = load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, first_name);
    }
    if (!third) {
        field<void*>(control, 0x1E2) = load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, first_name);
    }
    if (!fourth) {
        field<void*>(control, 0x1E6) = load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, first_name);
    }

    void* resource = nullptr;
    if (mem_allocate_005cfce4(&resource, 0xF0) && resource) {
        auto* bitmap = field<void*>(first, 0xC);
        const auto y = field<std::uint32_t>(record, 0x108);
        const auto x = field<std::uint32_t>(record, 0x104);
        resource = initialize_layout_bitmap_sprite_00615880(resource, nullptr, x, y, 0, 0, bitmap);
    } else {
        resource = nullptr;
    }

    field<void*>(control, 0x12) = resource;
    if (resource) {
        field<void*>(control, 0x202) = resource;
        field<std::uint8_t>(control, 0x16) = 1;
        for (std::uint32_t i = 0; i < 5; ++i) {
            field<std::uint32_t>(control, 0x1EE + i * 4u) = field<std::uint32_t>(control, 0x1DA + i * 4u);
        }
    }
    return control;
}
}
