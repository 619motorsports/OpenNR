#include "layout_multiline_events.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 00609E20..00609E3D.
std::uint32_t __fastcall clear_layout_control_state_00609e20(void* control, void*) {
    using HideFn = std::uint32_t (__fastcall*)(void*, void*);

    const std::uint8_t state = field<std::uint8_t>(control, 0x90);
    if (state == 0) {
        return 0;
    }

    field<std::uint8_t>(control, 0x90) = 0;
    void* const child = field<void*>(control, 0x12);
    if (child == nullptr) {
        return state;
    }

    auto* const vtable = *static_cast<void* const* const*>(child);
    return reinterpret_cast<HideFn>(vtable[0x14 / 4])(child, nullptr);
}

// NR2003.exe 00609E40..00609E5D.
std::uint32_t __fastcall set_layout_control_state_00609e40(void* control, void*) {
    using ShowFn = std::uint32_t (__fastcall*)(void*, void*);

    const std::uint8_t state = field<std::uint8_t>(control, 0x90);
    if (state != 0) {
        return state;
    }

    field<std::uint8_t>(control, 0x90) = 1;
    void* const child = field<void*>(control, 0x12);
    if (child == nullptr) {
        return 0;
    }

    auto* const vtable = *static_cast<void* const* const*>(child);
    return reinterpret_cast<ShowFn>(vtable[0x18 / 4])(child, nullptr);
}

// NR2003.exe 0060A140..0060A168.
std::uint32_t __fastcall clear_layout_group_state_0060a140(void* group, void*) {
    using ClearStateFn = std::uint32_t (__fastcall*)(void*, void*);

    std::uint32_t result = clear_layout_control_state_00609e20(group, nullptr);
    const std::int32_t count = field<std::int32_t>(group, 0x5AD);
    if (count > 0) {
        auto* const children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(group) + 0x1AD);
        for (std::int32_t i = 0; i < count; ++i) {
            void* const child = children[i];
            auto* const vtable = *static_cast<void* const* const*>(child);
            result = reinterpret_cast<ClearStateFn>(vtable[0x4C / 4])(child, nullptr);
        }
    }
    return result;
}

// NR2003.exe 0060A170..0060A198.
std::uint32_t __fastcall set_layout_group_state_0060a170(void* group, void*) {
    using SetStateFn = std::uint32_t (__fastcall*)(void*, void*);

    std::uint32_t result = set_layout_control_state_00609e40(group, nullptr);
    const std::int32_t count = field<std::int32_t>(group, 0x5AD);
    if (count > 0) {
        auto* const children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(group) + 0x1AD);
        for (std::int32_t i = 0; i < count; ++i) {
            void* const child = children[i];
            auto* const vtable = *static_cast<void* const* const*>(child);
            result = reinterpret_cast<SetStateFn>(vtable[0x50 / 4])(child, nullptr);
        }
    }
    return result;
}

// NR2003.exe 0060A1A0..0060A1C8.
std::uint32_t __fastcall enable_layout_group_0060a1a0(void* group, void*) {
    using EnableFn = std::uint32_t (__fastcall*)(void*, void*);

    const std::int32_t count = field<std::int32_t>(group, 0x5AD);
    field<std::uint8_t>(group, 0x8F) = 1;
    std::uint32_t result = 0;
    if (count > 0) {
        auto* const children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(group) + 0x1AD);
        for (std::int32_t i = 0; i < count; ++i) {
            void* const child = children[i];
            auto* const vtable = *static_cast<void* const* const*>(child);
            result = reinterpret_cast<EnableFn>(vtable[0x44 / 4])(child, nullptr);
        }
    }
    return result;
}

// NR2003.exe 0060A1D0..0060A1F8.
std::uint32_t __fastcall disable_layout_group_0060a1d0(void* group, void*) {
    using DisableFn = std::uint32_t (__fastcall*)(void*, void*);

    const std::int32_t count = field<std::int32_t>(group, 0x5AD);
    field<std::uint8_t>(group, 0x8F) = 0;
    std::uint32_t result = 0;
    if (count > 0) {
        auto* const children = reinterpret_cast<void**>(static_cast<std::uint8_t*>(group) + 0x1AD);
        for (std::int32_t i = 0; i < count; ++i) {
            void* const child = children[i];
            auto* const vtable = *static_cast<void* const* const*>(child);
            result = reinterpret_cast<DisableFn>(vtable[0x48 / 4])(child, nullptr);
        }
    }
    return result;
}

// NR2003.exe 005FDAC0..005FDAC4.
std::uint32_t __fastcall forward_multiline_selection_005fdac0(
    void* control,
    void*,
    std::uint32_t row) {
    using SetScrollFn = std::uint32_t (__fastcall*)(void*, void*, std::uint32_t);

    auto* const vtable = *static_cast<void* const* const*>(control);
    return reinterpret_cast<SetScrollFn>(vtable[0x74 / 4])(control, nullptr, row);
}

// NR2003.exe 005FDAD0..005FDAE0.
std::uint32_t __fastcall read_multiline_selection_005fdad0(
    void* control,
    void*,
    std::uint32_t* output) {
    using GetSelectionFn = std::uint32_t (__fastcall*)(void*, void*);

    auto* const vtable = *static_cast<void* const* const*>(control);
    const std::uint32_t result = reinterpret_cast<GetSelectionFn>(vtable[0x80 / 4])(control, nullptr);
    *output = result;
    return result;
}

// NR2003.exe 005FDAF0..005FDAF7.
std::uint32_t __fastcall fix_multiline_selection_005fdaf0(void* control, void*) {
    using GetSelectionFn = std::uint32_t (__fastcall*)(void*, void*);

    auto* const vtable = *static_cast<void* const* const*>(control);
    return reinterpret_cast<GetSelectionFn>(vtable[0x80 / 4])(control, nullptr);
}

// NR2003.exe 005FD880..005FD882.
std::uint32_t __fastcall ignore_multiline_range_005fd880(
    void*,
    void*,
    std::uint32_t,
    std::uint32_t) {
    return 0;
}

// NR2003.exe 005FD9E0..005FD9E7.
std::uint32_t __fastcall enable_multiline_control_005fd9e0(void* control, void*) {
    field<std::uint8_t>(control, 0x8F) = 1;
    return 0;
}

// NR2003.exe 005FD9F0..005FD9F7.
std::uint32_t __fastcall disable_multiline_control_005fd9f0(void* control, void*) {
    field<std::uint8_t>(control, 0x8F) = 0;
    return 0;
}

// NR2003.exe 005FDA20..005FDA22.
std::uint32_t __fastcall multiline_has_focus_children_005fda20(void*, void*) {
    return 0;
}

// NR2003.exe 005FDA30..005FDA34.
std::uint32_t __fastcall multiline_focus_event_005fda30(void*, void*, std::uint32_t) {
    return 0;
}
}
