#include "layout_multiline_events.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FDDC0..005FDE60.
std::uint32_t __fastcall bind_multiline_group_child_005fddc0(
    void* group,
    void*,
    void* input) {
    using SetRangeFn = std::uint32_t (__fastcall*)(void*, void*, std::uint32_t, std::uint32_t);
    using GetRangeFn = std::uint32_t* (__fastcall*)(void*, void*, std::uint32_t*);

    void* const child = multiline_child_005fdc90(input);
    if (child == nullptr) {
        return 0;
    }

    append_layout_group_child_0060a3c0(group, nullptr, input);
    const std::uint32_t upper = field<std::uint32_t>(group, 0x9BD);
    const std::uint32_t lower = field<std::uint32_t>(group, 0x9B9);
    auto* const vtable = *static_cast<void* const* const*>(child);
    field<void*>(child, 0x1AE) = group;

    if (upper != lower) {
        const std::uint32_t result = reinterpret_cast<SetRangeFn>(vtable[0x7C / 4])(
            child, nullptr, lower, field<std::uint32_t>(group, 0x9BD));
        return (result & 0xFFFFFF00u) | 1u;
    }

    std::uint32_t range[2];
    std::uint32_t* returned = reinterpret_cast<GetRangeFn>(vtable[0x84 / 4])(child, nullptr, range);
    if (static_cast<std::int32_t>(returned[1] - returned[0]) > 0) {
        auto* const current_vtable = *static_cast<void* const* const*>(child);
        returned = reinterpret_cast<GetRangeFn>(current_vtable[0x84 / 4])(child, nullptr, range);
        field<std::uint32_t>(group, 0x9B9) = returned[0];
        field<std::uint32_t>(group, 0x9BD) = returned[1];
    }
    return (static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(returned)) & 0xFFFFFF00u) | 1u;
}

// NR2003.exe 005FDF00..005FDF66.
std::uint32_t __fastcall propagate_multiline_range_005fdf00(
    void* group,
    void*,
    void* sender,
    std::uint32_t lower,
    std::uint32_t upper) {
    using SetRangeFn = std::uint32_t (__fastcall*)(void*, void*, std::uint32_t, std::uint32_t);
    using UpdateSelectionFn = std::uint32_t (__fastcall*)(void*, void*);

    field<std::uint32_t>(group, 0x9BD) = upper;
    const std::int32_t count = field<std::int32_t>(group, 0x5AD);
    field<std::uint32_t>(group, 0x9B9) = lower;

    if (count > 0) {
        auto* const children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(group) + 0x1AD);
        for (std::int32_t i = 0; i < count; ++i) {
            void* const entry = children[i];
            if (entry != sender) {
                void* const child = multiline_child_005fdc90(entry);
                if (child != nullptr) {
                    auto* const child_vtable = *static_cast<void* const* const*>(child);
                    reinterpret_cast<SetRangeFn>(child_vtable[0x7C / 4])(
                        child, nullptr, lower, upper);
                }
            }
        }
    }

    auto* const vtable = *static_cast<void* const* const*>(group);
    return reinterpret_cast<UpdateSelectionFn>(vtable[0x88 / 4])(group, nullptr);
}

// NR2003.exe 005FF950..005FF954.
std::uint32_t __fastcall forward_multiline_group_selection_005ff950(
    void* group,
    void*,
    std::uint32_t row) {
    return select_multiline_row_005fdd50(group, nullptr, row);
}

// NR2003.exe 005FF960..005FF96E.
std::uint32_t __fastcall read_multiline_group_selection_005ff960(
    void* group,
    void*,
    std::uint32_t* output) {
    const std::uint32_t result = field<std::uint32_t>(group, 0x9C1);
    *output = result;
    return result;
}

// NR2003.exe 005FF970..005FF976.
std::uint32_t __fastcall multiline_group_selection_005ff970(void* group, void*) {
    return field<std::uint32_t>(group, 0x9C1);
}

// NR2003.exe 005FF980..005FF9AC.
std::uint32_t __fastcall clamp_multiline_group_selection_005ff980(void* group, void*) {
    const std::uint32_t lower = field<std::uint32_t>(group, 0x9B9);
    if (static_cast<std::int32_t>(field<std::uint32_t>(group, 0x9C1)) < static_cast<std::int32_t>(lower)) {
        field<std::uint32_t>(group, 0x9C1) = lower;
    }
    const std::uint32_t upper = field<std::uint32_t>(group, 0x9BD);
    if (static_cast<std::int32_t>(field<std::uint32_t>(group, 0x9C1)) > static_cast<std::int32_t>(upper)) {
        field<std::uint32_t>(group, 0x9C1) = upper;
    }
    return upper;
}

// NR2003.exe 005FF9B0..005FF9D2.
std::uint32_t __fastcall compare_multiline_group_selection_005ff9b0(
    void* group,
    void*,
    std::uint32_t row) {
    const std::uint32_t lower = field<std::uint32_t>(group, 0x9B9);
    if (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(lower)) {
        return 0;
    }
    return static_cast<std::int32_t>(row) <= static_cast<std::int32_t>(field<std::uint32_t>(group, 0x9BD))
        ? 1u
        : 0u;
}
}
