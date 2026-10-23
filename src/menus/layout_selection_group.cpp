#include "layout_selection_group.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
using pump_detail::field;

// Main0061B270..0061B45D keeps the original cursor and each captured child record.
void* __fastcall initialize_layout_control_0061b270(void* group, void*, LayoutCursor* cursor) {
    struct Capture { void* group; LayoutCursor* cursor; void* record; void* child; }; volatile Capture saved;
    saved.group = group;
    saved.cursor = cursor;
    initialize_layout_group_0060a010(saved.group, nullptr, saved.cursor);
    saved.record = field<void*>(saved.cursor, 4);
    field<void* const*>(saved.group, 0) = layout_selection_group_table_006fa9f0;
    field<std::uint32_t>(saved.group, 0x9b6) = 0;
    const auto present = field<std::uint8_t>(saved.record, 0);
    field<std::uint32_t>(saved.group, 0x9ba) = 0;
    field<std::uint32_t>(saved.group, 0x9be) = 0;
    if (!present) return saved.group;
    saved.record = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(saved.record) + 0x471u);
    if (!field<std::uint8_t>(saved.record, 0) || !saved.record) return saved.group;
    field<void*>(saved.cursor, 4) = saved.record;
    if (!create_layout_resource_0060d680(saved.cursor)) return saved.group;
    saved.child = field<void*>(saved.record, 0x46d);
    if (layout_control_kind_00609e80(saved.child, nullptr) != 5) return saved.group;
    append_selection_group_child_0061b510(saved.group, nullptr, saved.child);
    bind_layout_group_event_0060a0f0(saved.group, nullptr, saved.child, 0x0aaa0000);
    bind_layout_group_event_0060a0f0(saved.group, nullptr, saved.child, 0x0aaa0003);
    field<void*>(saved.group, 0x9b6) = saved.child;
    saved.record = field<void*>(saved.cursor, 4);
    if (!field<std::uint8_t>(saved.record, 0)) return saved.group;
    saved.record = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(saved.record) + 0x471u);
    if (!field<std::uint8_t>(saved.record, 0) || !saved.record) return saved.group;
    field<void*>(saved.cursor, 4) = saved.record;
    if (!create_layout_resource_0060d680(saved.cursor)) return saved.group;
    saved.child = field<void*>(saved.record, 0x46d);
    bind_layout_group_event_0060a0f0(saved.group, nullptr, saved.child, 0x0aaa1001);
    bind_layout_group_event_0060a0f0(saved.group, nullptr, saved.child, 0x0aaa1003);
    if (layout_control_kind_00609e80(saved.child, nullptr) != 0) return saved.group;
    field<void*>(saved.group, 0x9be) = saved.child;
    append_selection_group_child_0061b510(saved.group, nullptr, saved.child);
    saved.record = field<void*>(saved.cursor, 4);
    if (!field<std::uint8_t>(saved.record, 0)) return saved.group;
    saved.record = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(saved.record) + 0x471u);
    if (!field<std::uint8_t>(saved.record, 0) || !saved.record) return saved.group;
    field<void*>(saved.cursor, 4) = saved.record;
    if (!create_layout_resource_0060d680(saved.cursor)) return saved.group;
    saved.child = field<void*>(saved.record, 0x46d);
    if (layout_control_kind_00609e80(saved.child, nullptr) != 15) return saved.group;
    append_selection_group_child_0061b510(saved.group, nullptr, saved.child);
    bind_layout_group_event_0060a0f0(saved.group, nullptr, saved.child, 0x0aaa4000);
    bind_layout_group_event_0060a0f0(saved.group, nullptr, saved.child, 0x0aaa4001);
    auto* inner = field<void*>(saved.child, 0x9c9);
    field<void*>(saved.group, 0x9ba) = saved.child;
    if (inner) bind_file_list_text_control_00606400(inner, nullptr, field<void*>(saved.group, 0x9b6));
    field<std::uint8_t>(saved.child, 0x9cf) = 1;
    inner = field<void*>(saved.child, 0x9c9);
    if (inner) {
        field<std::uint8_t>(inner, 0x1d3) = 1;
        field<void*>(inner, 0x1d8) = static_cast<std::uint8_t*>(saved.child) + 0x9c5;
    }
    field<std::uint8_t>(saved.group, 0x9b5) = 0;
    if (saved.child) {
        clear_file_list_group_state_00607200(saved.child, nullptr);
        refresh_file_list_parent_00607280(saved.child, nullptr);
    }
    return saved.group;
}
std::int32_t __fastcall file_list_child_selection_00606840(void* list, void*) {
    auto* slot = field<void*>(list, 0x1b7);
    auto* rows = field<void*>(slot, 0);
    return field<std::int32_t>(rows, 0x57);
}
__declspec(noinline) void* __fastcall destroy_selection_group_0061b630(void* group, void*, std::uint32_t) {
    struct Capture { void* group; volatile std::uint32_t* flags; }; volatile Capture saved;
    saved.group = group;
    saved.flags = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    dispose_layout_group_0060a0b0(saved.group, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(saved.flags) & 1u) && saved.group) mem_free_005cfccc(saved.group);
    return saved.group;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
