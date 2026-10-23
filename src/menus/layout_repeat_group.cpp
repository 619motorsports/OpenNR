#pragma runtime_checks("", off)
#include "layout_repeat_group.h"
#include <intrin.h>

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FF710..005FF7BC.
__declspec(noinline) void* __fastcall initialize_layout_control_005ff710(void* group, void*, LayoutCursor*) {
    struct Capture { void* group; LayoutCursor* cursor; void* record; void* child; }; volatile Capture saved;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    saved.group = group;
    saved.cursor = reinterpret_cast<LayoutCursor*>(incoming[0]);
    initialize_multiline_group_005fdcb0(saved.group, nullptr, saved.cursor);
    saved.record = field<void*>(saved.cursor, 4);
    field<void* const*>(saved.group, 0) = layout_repeat_group_table_006f9330;
    field<std::uint32_t>(saved.group, 0x9C5) = 0;
    incoming[0] = static_cast<std::uint32_t>(static_cast<std::int32_t>(field<std::int16_t>(saved.record, 0x45F)));
    for (;;) {
        if (field<std::uint8_t>(saved.record, 0) == 0) break;
        saved.record = reinterpret_cast<void*>(reinterpret_cast<std::uint32_t>(saved.record) + 0x471u);
        if (field<std::uint8_t>(saved.record, 0) == 0 || saved.record == nullptr) break;
        if (static_cast<std::int32_t>(field<std::int16_t>(saved.record, 0x45D)) != static_cast<std::int32_t>(incoming[0])) break;
        field<void*>(saved.cursor, 4) = saved.record;
        if (create_layout_resource_0060d680(saved.cursor) == 0) break;
        saved.child = field<void*>(saved.record, 0x46D);
        if ((bind_repeat_group_child_005ff880(saved.group, nullptr, saved.child) & 0xFFu) == 0)
            bind_repeat_group_label_005ff850(saved.group, nullptr, saved.child);
        saved.record = field<void*>(saved.cursor, 4);
    }
    refresh_repeat_group_label_005ff7e0(saved.group, nullptr);
    return saved.group;
}

// NR2003.exe 005FF850..005FF876.
__declspec(noinline) std::uint32_t __fastcall bind_repeat_group_label_005ff850(void* group, void*, void* child) {
    struct Capture { void* group; void* child; std::uint32_t result; }; volatile Capture saved;
    saved.group = group;
    saved.child = child;
    saved.result = layout_control_kind_00609e80(saved.child, nullptr);
    if (saved.result != 5) return saved.result;
    field<void*>(saved.group, 0x9C5) = saved.child;
    return append_layout_group_child_0060a3c0(saved.group, nullptr, saved.child);
}
}
