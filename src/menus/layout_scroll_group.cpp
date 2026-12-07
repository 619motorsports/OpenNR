#include "../platform/ptr32.h"
#pragma runtime_checks("", off)
#include "layout_scroll_group.h"
#include <intrin.h>
namespace nr2003::menus {
using pump_detail::field;
// Native 00606D40..00606EEF keeps the public cursor live after each child callback.
__declspec(noinline) void* __fastcall initialize_layout_control_00606d40(void* group, void*, LayoutCursor*) {
    struct Capture { void* group; LayoutCursor* cursor; void* record; void* child; void* first_slider; void* first; std::int32_t depth; std::uint32_t kind, step; }; volatile Capture saved;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    saved.group = group;
    saved.cursor = reinterpret_cast<LayoutCursor*>(incoming[0]);
    initialize_multiline_group_005fdcb0(saved.group, nullptr, saved.cursor);
    saved.record = field<void*>(saved.cursor, 4);
    field<void* const*>(saved.group, 0x9C5) = layout_scroll_group_link_base_table_006f9914;
    field<void* const*>(saved.group, 0) = layout_scroll_group_table_006f9880;
    field<void* const*>(saved.group, 0x9C5) = layout_scroll_group_link_table_006f9874;
    saved.depth = field<std::int16_t>(saved.record, 0x45F);
    saved.first_slider = nullptr;
    for (;;) {
        if (field<std::uint8_t>(saved.record, 0) == 0) break;
        saved.record = reinterpret_cast<void*>(nr::platform::ptr_to_u32(saved.record) + 0x471u);
        if (field<std::uint8_t>(saved.record, 0) == 0 || saved.record == nullptr) break;
        if (static_cast<std::int32_t>(field<std::int16_t>(saved.record, 0x45D)) != saved.depth) break;
        field<void*>(saved.cursor, 4) = saved.record;
        if (create_layout_resource_0060d680(saved.cursor) == 0) break;
        saved.child = field<void*>(saved.record, 0x46D);
        if ((bind_multiline_group_child_005fddc0(saved.group, nullptr, saved.child) & 0xFFu) == 0) {
            append_layout_group_child_0060a3c0(saved.group, nullptr, saved.child);
        } else {
            saved.kind = field<std::uint32_t>(saved.record, 0x100);
            if (saved.kind == 12 && field<std::uint32_t>(saved.record, 0x441) == 0) saved.first_slider = saved.child;
            saved.step = field<std::uint32_t>(saved.group, 0x9B5);
            if (static_cast<std::int32_t>(saved.step) < 1) saved.step = 1;
            if (saved.kind == 12) set_slider_step_005fece0(saved.child, nullptr, saved.step);
            else if (saved.kind == 13) set_repeat_button_step_005ff4f0(saved.child, nullptr, saved.step);
        }
        saved.cursor = reinterpret_cast<LayoutCursor*>(incoming[0]);
        saved.record = field<void*>(saved.cursor, 4);
    }
    saved.first = field<void*>(saved.group, 0x1AD);
    field<void*>(saved.group, 0x9C9) = nullptr;
    if (saved.first) {
        if (layout_control_kind_00609e80(saved.first, nullptr) == 16) {
            field<void*>(saved.group, 0x9C9) = saved.first;
            bind_layout_group_event_0060a0f0(saved.group, nullptr, saved.first, 0xAAA4000);
            bind_layout_group_event_0060a0f0(saved.group, nullptr, field<void*>(saved.group, 0x9C9), 0xAAA4001);
            attach_scroll_slider_006063e0(field<void*>(saved.group, 0x9C9), nullptr, saved.first_slider);
        } else {
            if (layout_control_kind_00609e80(saved.first, nullptr) != 19 && layout_control_kind_00609e80(saved.first, nullptr) != 26)
                layout_control_kind_00609e80(saved.first, nullptr);
            field<void*>(saved.group, 0x9C9) = nullptr;
        }
    }
    field<std::uint8_t>(saved.group, 0x9CE) = 0;
    field<std::uint8_t>(saved.group, 0x9CD) = 1;
    field<std::uint8_t>(saved.group, 0x9CF) = 0;
    return saved.group;
}
// Native 005FECE0..005FECEC retains the incoming value in EAX.
std::uint32_t __fastcall set_slider_step_005fece0(void* slider, void*, std::uint32_t step) {
    field<std::uint32_t>(slider, 0x1cc) = step;
    return step;
}
// Native 006063E0..006063F4.
std::uint32_t __fastcall attach_scroll_slider_006063e0(void* list, void*, void* slider) {
    auto* const slot = field<void*>(list, 0x1b7);
    auto* const rows = field<void*>(slot, 0);
    field<void*>(rows, 0xa7) = slider;
    return nr::platform::ptr_to_u32(slot);
}
}
