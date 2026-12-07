#include "../platform/ptr32.h"
#include "layout_group_create.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 0060A010..0060A045.
void* __fastcall initialize_layout_group_0060a010(void* group, void*, LayoutCursor* cursor) {
    initialize_layout_base_00609880(group, nullptr, cursor);
    field<void* const*>(group, 0) = layout_group_table_006f9aa8;
    for (std::uint32_t index = 0; index != 256; ++index) field<std::uint32_t>(group, 0x1ADu + index * 4u) = 0;
    field<std::uint32_t>(group, 0x5AD) = 0;
    field<std::uint32_t>(group, 0x9B1) = 0;
    return group;
}

// NR2003.exe 0060A050..0060A0A0.
void* __fastcall initialize_layout_group_values_0060a050(void* group, void*, const char* name, std::uint32_t kind, std::uint32_t flags, std::uint32_t x, std::uint32_t y, std::uint32_t message) {
    initialize_layout_values_00609af0(group, nullptr, name, kind, flags, x, y, message);
    field<void* const*>(group, 0) = layout_group_table_006f9aa8;
    for (std::uint32_t index = 0; index != 256; ++index) field<std::uint32_t>(group, 0x1ADu + index * 4u) = 0;
    field<std::uint32_t>(group, 0x5AD) = 0;
    field<std::uint32_t>(group, 0x9B1) = 0;
    return group;
}

// NR2003.exe 005FDCB0..005FDCF9.
void* __fastcall initialize_multiline_group_005fdcb0(void* group, void*, LayoutCursor* cursor) {
    initialize_layout_group_0060a010(group, nullptr, cursor);
    auto* record = field<void*>(group, 0xE);
    const auto primary = field<std::uint32_t>(record, 0x43D);
    const auto lower = field<std::uint32_t>(record, 0x435);
    field<std::uint32_t>(group, 0x9B5) = primary;
    const auto upper = field<std::uint32_t>(record, 0x439);
    field<std::uint32_t>(group, 0x9B9) = lower;
    field<std::uint32_t>(group, 0x9BD) = upper;
    field<void* const*>(group, 0) = layout_multiline_group_table_006f90a0;
    field<std::uint32_t>(group, 0x9C1) = 0;
    return group;
}

// NR2003.exe 005FDD00..005FDD47.
void* __fastcall initialize_multiline_group_values_005fdd00(void* group, void*, const char* name, std::uint32_t kind, std::uint32_t flags, std::uint32_t x, std::uint32_t y, std::uint32_t message) {
    initialize_layout_group_values_0060a050(group, nullptr, name, kind, flags, x, y, message);
    field<std::uint32_t>(group, 0x9B9) = 0;
    field<std::uint32_t>(group, 0x9BD) = 0;
    field<std::uint32_t>(group, 0x9C1) = 0;
    field<void* const*>(group, 0) = layout_multiline_group_table_006f90a0;
    return group;
}

// NR2003.exe 0060A480..0060A50F.
void* __fastcall initialize_layout_control_0060a480(void* group, void*, LayoutCursor* cursor) {
    initialize_layout_group_0060a010(group, nullptr, cursor);
    auto* record = field<void*>(cursor, 4);
    field<void* const*>(group, 0) = layout_record_group_table_006f9b28;
    const std::int32_t depth = static_cast<std::int32_t>(field<std::int16_t>(record, 0x45F));
    if (!field<std::uint8_t>(record, 0)) return group;
    auto* child = reinterpret_cast<void*>(nr::platform::ptr_to_u32(record) + 0x471u);
    if (!field<std::uint8_t>(child, 0)) return group;
    while (child) {
        if (static_cast<std::int32_t>(field<std::int16_t>(child, 0x45D)) != depth) break;
        field<void*>(cursor, 4) = child;
        if (!create_layout_resource_0060d680(cursor)) break;
        append_layout_group_child_0060a3c0(group, nullptr, field<void*>(child, 0x46D));
        record = field<void*>(cursor, 4);
        if (!field<std::uint8_t>(record, 0)) break;
        child = reinterpret_cast<void*>(nr::platform::ptr_to_u32(record) + 0x471u);
        if (!field<std::uint8_t>(child, 0)) break;
    }
    return group;
}
}
