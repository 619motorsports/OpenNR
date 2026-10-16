#include "layout_group_create.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 0060A010..0060A045.
__declspec(noinline) void* __fastcall initialize_layout_group_0060a010(void* group, void*, LayoutCursor* cursor) {
    struct Capture { void* group; }; volatile Capture saved;
    saved.group = group;
    initialize_layout_base_00609880(saved.group, nullptr, cursor);
    field<void* const*>(saved.group, 0) = layout_group_table_006f9aa8;
    for (std::uint32_t index = 0; index != 256; ++index) field<std::uint32_t>(saved.group, 0x1ADu + index * 4u) = 0;
    field<std::uint32_t>(saved.group, 0x5AD) = 0;
    field<std::uint32_t>(saved.group, 0x9B1) = 0;
    return saved.group;
}

// NR2003.exe 0060A050..0060A0A0.
__declspec(noinline) void* __fastcall initialize_layout_group_values_0060a050(void* group, void*, const char* name, std::uint32_t kind, std::uint32_t flags, std::uint32_t x, std::uint32_t y, std::uint32_t message) {
    struct Capture { void* group; }; volatile Capture saved;
    saved.group = group;
    initialize_layout_values_00609af0(saved.group, nullptr, name, kind, flags, x, y, message);
    field<void* const*>(saved.group, 0) = layout_group_table_006f9aa8;
    for (std::uint32_t index = 0; index != 256; ++index) field<std::uint32_t>(saved.group, 0x1ADu + index * 4u) = 0;
    field<std::uint32_t>(saved.group, 0x5AD) = 0;
    field<std::uint32_t>(saved.group, 0x9B1) = 0;
    return saved.group;
}

// NR2003.exe 005FDCB0..005FDCF9.
__declspec(noinline) void* __fastcall initialize_multiline_group_005fdcb0(void* group, void*, LayoutCursor* cursor) {
    struct Capture { void* group; void* record; std::uint32_t primary, lower, upper; }; volatile Capture saved;
    saved.group = group;
    initialize_layout_group_0060a010(saved.group, nullptr, cursor);
    saved.record = field<void*>(saved.group, 0xE);
    saved.primary = field<std::uint32_t>(saved.record, 0x43D);
    saved.lower = field<std::uint32_t>(saved.record, 0x435);
    field<std::uint32_t>(saved.group, 0x9B5) = saved.primary;
    saved.upper = field<std::uint32_t>(saved.record, 0x439);
    field<std::uint32_t>(saved.group, 0x9B9) = saved.lower;
    field<std::uint32_t>(saved.group, 0x9BD) = saved.upper;
    field<void* const*>(saved.group, 0) = layout_multiline_group_table_006f90a0;
    field<std::uint32_t>(saved.group, 0x9C1) = 0;
    return saved.group;
}

// NR2003.exe 005FDD00..005FDD47.
__declspec(noinline) void* __fastcall initialize_multiline_group_values_005fdd00(void* group, void*, const char* name, std::uint32_t kind, std::uint32_t flags, std::uint32_t x, std::uint32_t y, std::uint32_t message) {
    struct Capture { void* group; }; volatile Capture saved;
    saved.group = group;
    initialize_layout_group_values_0060a050(saved.group, nullptr, name, kind, flags, x, y, message);
    field<std::uint32_t>(saved.group, 0x9B9) = 0;
    field<std::uint32_t>(saved.group, 0x9BD) = 0;
    field<std::uint32_t>(saved.group, 0x9C1) = 0;
    field<void* const*>(saved.group, 0) = layout_multiline_group_table_006f90a0;
    return saved.group;
}

// NR2003.exe 0060A480..0060A50F. The depth word remains in the public packet.
__declspec(noinline) void* __fastcall initialize_layout_control_0060a480(void* group, void*, LayoutCursor*) {
    struct Capture { void* group; LayoutCursor* cursor; void* record; void* child; volatile std::uint32_t* depth; }; volatile Capture saved;
    saved.group = group;
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.cursor, eax
        lea eax, [ebp+8]
        mov saved.depth, eax
    }
    initialize_layout_group_0060a010(saved.group, nullptr, saved.cursor);
    saved.record = field<void*>(saved.cursor, 4);
    field<void* const*>(saved.group, 0) = layout_record_group_table_006f9b28;
    saved.depth[0] = static_cast<std::int32_t>(field<std::int16_t>(saved.record, 0x45F));
    if (!field<std::uint8_t>(saved.record, 0)) return saved.group;
    saved.child = reinterpret_cast<void*>(reinterpret_cast<std::uint32_t>(saved.record) + 0x471u);
    if (!field<std::uint8_t>(saved.child, 0)) return saved.group;
    while (saved.child) {
        if (static_cast<std::int32_t>(field<std::int16_t>(saved.child, 0x45D)) != static_cast<std::int32_t>(saved.depth[0])) break;
        field<void*>(saved.cursor, 4) = saved.child;
        if (!create_layout_resource_0060d680(saved.cursor)) break;
        append_layout_group_child_0060a3c0(saved.group, nullptr, field<void*>(saved.child, 0x46D));
        saved.record = field<void*>(saved.cursor, 4);
        if (!field<std::uint8_t>(saved.record, 0)) break;
        saved.child = reinterpret_cast<void*>(reinterpret_cast<std::uint32_t>(saved.record) + 0x471u);
        if (!field<std::uint8_t>(saved.child, 0)) break;
    }
    return saved.group;
}
}
