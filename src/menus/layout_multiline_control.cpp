#include "layout_multiline.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FDC50..005FDC70. Only AL changes after the wrapped subtraction.
std::uint32_t __cdecl multiline_kind_005fdc50(std::uint32_t kind) {
    const std::uint32_t raw = (kind - 8u) & 0xFFFFFF00u;
    switch (kind) {
    case 8:
    case 12:
    case 13:
    case 16:
    case 19:
    case 26:
        return raw | 1u;
    default:
        return raw;
    }
}

// NR2003.exe 005FDC90..005FDCAC.
void* __cdecl multiline_child_005fdc90(void* child) {
    const std::uint32_t kind = layout_control_kind_00609e80(child, nullptr);
    return static_cast<std::uint8_t>(multiline_kind_005fdc50(kind)) != 0 ? child : nullptr;
}

// NR2003.exe 005FDD50..005FDDB4.
std::uint32_t __fastcall select_multiline_row_005fdd50(void* control, void*, std::uint32_t row) {
    using AcceptsRowFn = std::uint32_t (__fastcall*)(void*, void*, std::uint32_t);
    using SetRowFn = void (__fastcall*)(void*, void*, std::uint32_t);
    using UpdateSelectionFn = std::uint32_t (__fastcall*)(void*, void*);

    auto* const vtable = *static_cast<void* const* const*>(control);
    const std::uint32_t accepted =
        reinterpret_cast<AcceptsRowFn>(vtable[0x8C / 4])(control, nullptr, row);
    if (static_cast<std::uint8_t>(accepted) == 0 ||
        field<std::uint32_t>(control, 0x9C1) == row) {
        return accepted;
    }

    const std::int32_t count = field<std::int32_t>(control, 0x5AD);
    field<std::uint32_t>(control, 0x9C1) = row;
    if (count > 0) {
        auto* const children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(control) + 0x1AD);
        for (std::int32_t i = 0; i < count; ++i) {
            void* const child = multiline_child_005fdc90(children[i]);
            if (child != nullptr) {
                auto* const child_vtable = *static_cast<void* const* const*>(child);
                reinterpret_cast<SetRowFn>(child_vtable[0x74 / 4])(child, nullptr, row);
            }
        }
    }

    auto* const updated_vtable = *static_cast<void* const* const*>(control);
    return reinterpret_cast<UpdateSelectionFn>(updated_vtable[0x88 / 4])(control, nullptr);
}

// NR2003.exe 005FCF60..005FCFEC.
std::uint32_t __fastcall set_layout_text_005fcf60(void* control, void*, const std::uint16_t* text) {
    using GetRangeFn = std::uint32_t* (__fastcall*)(void*, void*, std::uint32_t*);
    using NotifyRangeFn = std::uint32_t (__fastcall*)(void*, void*, void*, std::uint32_t, std::uint32_t);

    void* const slot = field<void*>(control, 0x1B2);
    void* const sprite = field<void*>(slot, 0);
    if (sprite == nullptr) {
        return reinterpret_cast<std::uintptr_t>(slot);
    }

    const std::uint32_t row_count = multiline_row_count_005fccc0(sprite, nullptr);
    const std::uint32_t difference = row_count - field<std::uint32_t>(sprite, 0x6B);
    const std::uint32_t selected = multiline_scroll_row_005fccd0(sprite, nullptr);
    const bool at_end = (selected == difference);

    append_multiline_text_005fd1f0(sprite, nullptr, const_cast<std::uint16_t*>(text));

    if (field<void*>(control, 0x1AE) == nullptr) {
        return 0;
    }

    std::uint32_t origin[2];
    auto* const control_vtable = *static_cast<void* const* const*>(control);
    std::uint32_t* const coordinates =
        reinterpret_cast<GetRangeFn>(control_vtable[0x84 / 4])(control, nullptr, origin);

    void* const group = field<void*>(control, 0x1AE);
    const std::uint32_t y = coordinates[1];
    const std::uint32_t x = coordinates[0];
    auto* const group_vtable = *static_cast<void* const* const*>(group);
    std::uint32_t result =
        reinterpret_cast<NotifyRangeFn>(group_vtable[0x90 / 4])(group, nullptr, nullptr, x, y);

    if (at_end) {
        void* const updated_sprite = field<void*>(field<void*>(control, 0x1B2), 0);
        const std::uint32_t new_count = multiline_row_count_005fccc0(updated_sprite, nullptr);
        const std::uint32_t target_row = new_count - field<std::uint32_t>(updated_sprite, 0x6B);
        result = select_multiline_row_005fdd50(group, nullptr, target_row);
    }
    return result;
}
}
