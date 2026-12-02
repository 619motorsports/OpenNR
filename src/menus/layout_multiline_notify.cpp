#include "layout_multiline_interaction.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FD810..005FD82F.
std::uint32_t __fastcall set_multiline_child_scroll_005fd810(
    void* control,
    void*,
    std::uint32_t row) {
    set_multiline_scroll_005fccf0(field<void*>(field<void*>(control, 0x1B2), 0), nullptr, row);
    return notify_multiline_scroll_005fd8e0(control, nullptr);
}

// NR2003.exe 005FD830..005FD870.
std::uint32_t __fastcall offset_multiline_child_scroll_005fd830(
    void* control,
    void*,
    std::uint32_t offset) {
    void* const sprite = field<void*>(field<void*>(control, 0x1B2), 0);
    if (static_cast<std::int32_t>(offset) < 0) {
        scroll_multiline_backward_005fcd30(sprite, nullptr, 0u - offset);
    } else if (static_cast<std::int32_t>(offset) > 0) {
        scroll_multiline_forward_005fcd90(sprite, nullptr, offset);
    }
    return notify_multiline_scroll_005fd8e0(control, nullptr);
}

// NR2003.exe 005FD890..005FD89C.
std::uint32_t __fastcall multiline_child_selection_005fd890(void* control, void*) {
    return multiline_scroll_row_005fccd0(field<void*>(field<void*>(control, 0x1B2), 0), nullptr);
}

// NR2003.exe 005FD8A0..005FD8BE.
std::uint32_t* __fastcall multiline_scroll_range_005fd8a0(
    void* control,
    void*,
    std::uint32_t* output) {
    void* const sprite = field<void*>(field<void*>(control, 0x1B2), 0);
    output[0] = 0;
    output[1] = multiline_max_scroll_005fcce0(sprite, nullptr);
    return output;
}

// NR2003.exe 005FD8C0..005FD8DC. Only AL changes after the count query.
std::uint32_t __fastcall compare_multiline_row_005fd8c0(
    void* control,
    void*,
    std::uint32_t row) {
    const std::uint32_t count =
        multiline_row_count_005fccc0(field<void*>(field<void*>(control, 0x1B2), 0), nullptr);
    return (count & 0xFFFFFF00u) |
           static_cast<std::uint32_t>(static_cast<std::int32_t>(row) < static_cast<std::int32_t>(count));
}

// NR2003.exe 005FD8E0..005FD920.
std::uint32_t __fastcall notify_multiline_scroll_005fd8e0(void* control, void*) {
    using GetRangeFn = std::uint32_t* (__fastcall*)(void*, void*, std::uint32_t*);
    using GetSelectionFn = std::uint32_t (__fastcall*)(void*, void*);

    const std::uint32_t view = field<std::uint32_t>(control, 0xA);
    if (view == 0) {
        return 0;
    }

    std::uint32_t range[2];
    auto* const vtable = *static_cast<void* const* const*>(control);
    const std::uint32_t* const returned =
        reinterpret_cast<GetRangeFn>(vtable[0x84 / 4])(control, nullptr, range);
    notify_multiline_range_005fdc20(control, nullptr, returned[0], returned[1]);

    auto* const updated_vtable = *static_cast<void* const* const*>(control);
    const std::uint32_t selection =
        reinterpret_cast<GetSelectionFn>(updated_vtable[0x80 / 4])(control, nullptr);
    return notify_multiline_selection_005fdc00(control, nullptr, selection);
}

// NR2003.exe 005FDA00..005FDA0D.
std::uint32_t __fastcall multiline_state_005fda00(void* control, void*) {
    return field<std::uint8_t>(control, 0x90) == 0 ? 1u : 0u;
}

// NR2003.exe 005FDC00..005FDC19.
std::uint32_t __fastcall notify_multiline_selection_005fdc00(
    void* control,
    void*,
    std::uint32_t row) {
    void* const parent = field<void*>(control, 0x1AE);
    if (parent == nullptr) {
        return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(control));
    }
    return propagate_multiline_selection_005fde70(parent, nullptr, control, row);
}

// NR2003.exe 005FDC20..005FDC43.
std::uint32_t __fastcall notify_multiline_range_005fdc20(
    void* control,
    void*,
    std::uint32_t first,
    std::uint32_t last) {
    using NotifyRangeFn = std::uint32_t (__fastcall*)(void*, void*, void*, std::uint32_t, std::uint32_t);

    void* const parent = field<void*>(control, 0x1AE);
    if (parent == nullptr) {
        return 0;
    }

    auto* const vtable = *static_cast<void* const* const*>(parent);
    return reinterpret_cast<NotifyRangeFn>(vtable[0x90 / 4])(parent, nullptr, control, first, last);
}

// NR2003.exe 005FDE70..005FDEF1.
std::uint32_t __fastcall propagate_multiline_selection_005fde70(
    void* control,
    void*,
    void* sender,
    std::uint32_t row) {
    using AcceptsRowFn = std::uint32_t (__fastcall*)(void*, void*, std::uint32_t);
    using SetRowFn = void (__fastcall*)(void*, void*, std::uint32_t);
    using UpdateSelectionFn = void (__fastcall*)(void*, void*);
    using NotifyViewFn = std::uint32_t (__fastcall*)(void*, void*, void*, std::uint32_t, std::uint32_t);

    auto* const vtable = *static_cast<void* const* const*>(control);
    const std::uint32_t accepted =
        reinterpret_cast<AcceptsRowFn>(vtable[0x8C / 4])(control, nullptr, row);
    if (static_cast<std::uint8_t>(accepted) == 0) {
        return accepted;
    }

    const std::int32_t count = field<std::int32_t>(control, 0x5AD);
    field<std::uint32_t>(control, 0x9C1) = row;
    if (count > 0) {
        auto* const children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(control) + 0x1AD);
        for (std::int32_t i = 0; i < count; ++i) {
            void* const entry = children[i];
            if (entry != sender) {
                void* const child = multiline_child_005fdc90(entry);
                if (child != nullptr) {
                    auto* const child_vtable = *static_cast<void* const* const*>(child);
                    reinterpret_cast<SetRowFn>(child_vtable[0x74 / 4])(child, nullptr, row);
                }
            }
        }
    }

    if (sender != nullptr) {
        auto* const updated_vtable = *static_cast<void* const* const*>(control);
        reinterpret_cast<UpdateSelectionFn>(updated_vtable[0x88 / 4])(control, nullptr);
    }

    const std::uint32_t selected = field<std::uint32_t>(control, 0x9C1);
    void* const view = field<void*>(control, 0xA);
    auto* const view_vtable = *static_cast<void* const* const*>(view);
    return reinterpret_cast<NotifyViewFn>(view_vtable[0x40 / 4])(
        view, nullptr, control, 0x0AAA2000u, selected);
}
}
