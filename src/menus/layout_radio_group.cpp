#include "layout_radio_group.h"
#include "layout_control_lifetime.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
using pump_detail::field;

// Main 0060A520..0060A5CD retains the captured cursor and actual public depth word.
__declspec(noinline) void* __fastcall initialize_layout_control_0060a520(void* group, void*, LayoutCursor*) {
    struct Capture { void* group; LayoutCursor* cursor; void* record; void* child; volatile std::uint32_t* depth; }; volatile Capture saved;
    saved.group = group;
    __asm {
        mov eax, [ebp+8]
        mov saved.cursor, eax
        lea eax, [ebp+8]
        mov saved.depth, eax
    }
    initialize_layout_group_0060a010(saved.group, nullptr, saved.cursor);
    saved.record = field<void*>(saved.cursor, 4);
    field<void* const*>(saved.group, 0) = layout_radio_group_table_006f9ba8;
    field<std::uint32_t>(saved.group, 0x9B5) = 0xFFFFFFFF;
    saved.depth[0] = static_cast<std::int32_t>(field<std::int16_t>(saved.record, 0x45F));
    if (!field<std::uint8_t>(saved.record, 0)) return saved.group;
    saved.child = reinterpret_cast<void*>(reinterpret_cast<std::uint32_t>(saved.record) + 0x471u);
    if (!field<std::uint8_t>(saved.child, 0)) return saved.group;
    while (saved.child) {
        if (static_cast<std::int32_t>(field<std::int16_t>(saved.child, 0x45D)) != static_cast<std::int32_t>(saved.depth[0])) break;
        const auto kind = field<std::uint32_t>(saved.child, 0x100);
        field<void*>(saved.cursor, 4) = saved.child;
        if (kind != 2 && kind != 0 && kind != 3) break;
        if (!create_layout_resource_0060d680(saved.cursor)) break;
        append_radio_group_child_0060a5d0(saved.group, nullptr, field<void*>(saved.child, 0x46D));
        saved.record = field<void*>(saved.cursor, 4);
        if (!field<std::uint8_t>(saved.record, 0)) break;
        saved.child = reinterpret_cast<void*>(reinterpret_cast<std::uint32_t>(saved.record) + 0x471u);
        if (!field<std::uint8_t>(saved.child, 0)) break;
    }
    return saved.group;
}

// Main 0060A0B0..0060A0C8 resets only the two native counters before base disposal.
void __fastcall dispose_layout_group_0060a0b0(void* group, void*) {
    field<void* const*>(group, 0) = layout_group_table_006f9aa8;
    field<std::uint32_t>(group, 0x5AD) = 0;
    field<std::uint32_t>(group, 0x9B1) = 0;
    dispose_layout_control_base_00609c30(group, nullptr);
}

// Main 0060A0F0..0060A139 reads the public key after the name getter.
__declspec(noinline) std::uint32_t __fastcall bind_layout_group_event_0060a0f0(void* group, void*, void*, std::uint32_t) {
    struct Capture { void* group; void* child; volatile std::uint32_t* homes; }; volatile Capture saved;
    saved.group = group;
    __asm {
        lea eax, [ebp+8]
        mov saved.homes, eax
        mov eax, [ebp+8]
        mov saved.child, eax
    }
    WindowDialogBinding binding;
    binding.name = layout_resource_name_00609e90(saved.child, nullptr);
    binding.event = saved.homes[1];
    binding.mode = 0;
    binding.function = reinterpret_cast<void*>(radio_group_event_adapter_0060a0d0);
    binding.member = nullptr;
    binding.user = reinterpret_cast<std::uint32_t>(saved.group);
    return register_resource_event_0060e140(saved.child, &binding);
}
__declspec(noinline) std::uint32_t __fastcall append_radio_group_child_0060a5d0(void* group, void*, void* child) {
    struct Capture { void* group; void* child; }; volatile Capture saved;
    saved.group = group;
    saved.child = child;
    append_layout_group_child_0060a3c0(saved.group, nullptr, saved.child);
    return bind_layout_group_event_0060a0f0(saved.group, nullptr, saved.child, 0x0AAA1001);
}

namespace {
__declspec(noinline) void* delete_group_body(void* group, volatile std::uint32_t* flags, void* const* table, bool nullable) {
    auto* original = group;
    if (table) field<void* const*>(original, 0) = table;
    dispose_layout_group_0060a0b0(original, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(flags) & 1u) && (!nullable || original)) mem_free_005cfccc(original);
    return original;
}
}
__declspec(noinline) void* __fastcall destroy_layout_group_0060a6d0(void* group, void*, std::uint32_t) {
    volatile std::uint32_t* flags;
    __asm { lea eax, [ebp+8] }
    __asm { mov flags, eax }
    return delete_group_body(group, flags, nullptr, true);
}
__declspec(noinline) void* __fastcall destroy_layout_record_group_0060a700(void* group, void*, std::uint32_t) {
    volatile std::uint32_t* flags;
    __asm { lea eax, [ebp+8] }
    __asm { mov flags, eax }
    return delete_group_body(group, flags, layout_record_group_table_006f9b28, false);
}
__declspec(noinline) void* __fastcall destroy_layout_radio_group_0060a730(void* group, void*, std::uint32_t) {
    volatile std::uint32_t* flags;
    __asm { lea eax, [ebp+8] }
    __asm { mov flags, eax }
    return delete_group_body(group, flags, layout_radio_group_table_006f9ba8, false);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
