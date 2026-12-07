#include "../platform/ptr32.h"
#include "layout_radio_group.h"
#include "layout_control_lifetime.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 0060A520..0060A5CD.
__declspec(noinline) void* __fastcall initialize_layout_control_0060a520(void* group, void*, LayoutCursor* cursor) {
    initialize_layout_group_0060a010(group, nullptr, cursor);
    auto* record = field<void*>(cursor, 4);
    field<void* const*>(group, 0) = layout_radio_group_table_006f9ba8;
    field<std::uint32_t>(group, 0x9B5) = 0xFFFFFFFF;
    const auto depth = static_cast<std::int32_t>(field<std::int16_t>(record, 0x45F));
    if (!field<std::uint8_t>(record, 0)) return group;
    auto* child = reinterpret_cast<void*>(nr::platform::ptr_to_u32(record) + 0x471u);
    if (!field<std::uint8_t>(child, 0)) return group;
    while (child) {
        if (static_cast<std::int32_t>(field<std::int16_t>(child, 0x45D)) != depth) break;
        const auto kind = field<std::uint32_t>(child, 0x100);
        field<void*>(cursor, 4) = child;
        if (kind != 2 && kind != 0 && kind != 3) break;
        if (!create_layout_resource_0060d680(cursor)) break;
        append_radio_group_child_0060a5d0(group, nullptr, field<void*>(child, 0x46D));
        record = field<void*>(cursor, 4);
        if (!field<std::uint8_t>(record, 0)) break;
        child = reinterpret_cast<void*>(nr::platform::ptr_to_u32(record) + 0x471u);
        if (!field<std::uint8_t>(child, 0)) break;
    }
    return group;
}

// Main 0060A0B0..0060A0C8 resets only the two native counters before base disposal.
void __fastcall dispose_layout_group_0060a0b0(void* group, void*) {
    field<void* const*>(group, 0) = layout_group_table_006f9aa8;
    field<std::uint32_t>(group, 0x5AD) = 0;
    field<std::uint32_t>(group, 0x9B1) = 0;
    dispose_layout_control_base_00609c30(group, nullptr);
}

// Main 0060A0F0..0060A139.
__declspec(noinline) std::uint32_t __fastcall bind_layout_group_event_0060a0f0(void* group, void*, void* child, std::uint32_t event_id) {
    WindowDialogBinding binding;
    binding.name = layout_resource_name_00609e90(child, nullptr);
    binding.event = event_id;
    binding.mode = 0;
    binding.function = reinterpret_cast<void*>(radio_group_event_adapter_0060a0d0);
    binding.member = nullptr;
    binding.user = nr::platform::ptr_to_u32(group);
    return register_resource_event_0060e140(child, &binding);
}
__declspec(noinline) std::uint32_t __fastcall append_radio_group_child_0060a5d0(void* group, void*, void* child) {
    append_layout_group_child_0060a3c0(group, nullptr, child);
    return bind_layout_group_event_0060a0f0(group, nullptr, child, 0x0AAA1001);
}

namespace {
__declspec(noinline) void* delete_group_body(void* group, std::uint32_t flags, void* const* table, bool nullable) {
    if (table) field<void* const*>(group, 0) = table;
    dispose_layout_group_0060a0b0(group, nullptr);
    if ((flags & 1u) && (!nullable || group)) mem_free_005cfccc(group);
    return group;
}
}
__declspec(noinline) void* __fastcall destroy_layout_group_0060a6d0(void* group, void*, std::uint32_t flags) {
    return delete_group_body(group, flags, nullptr, true);
}
__declspec(noinline) void* __fastcall destroy_layout_record_group_0060a700(void* group, void*, std::uint32_t flags) {
    return delete_group_body(group, flags, layout_record_group_table_006f9b28, false);
}
__declspec(noinline) void* __fastcall destroy_layout_radio_group_0060a730(void* group, void*, std::uint32_t flags) {
    return delete_group_body(group, flags, layout_radio_group_table_006f9ba8, false);
}
}
