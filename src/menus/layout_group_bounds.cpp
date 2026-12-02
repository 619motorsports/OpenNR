#include "layout_radio_group.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 0060A200..0060A33F captures the child count and refreshes each table after callbacks.
void* __fastcall layout_group_bounds_0060a200(void* group, void*) {
    auto& initialized = static_cast<volatile std::uint8_t&>(layout_group_bounds_initialized_00f7280c);
    const auto previous = initialized;
    if (!(previous & 1u)) {
        initialized = previous | 1u;
        for (std::uint32_t i = 0; i != 4; ++i) field<std::uint32_t>(layout_group_bounds_00f727fc, i * 4u) = 0;
        core::register_exit_006c4f40(finalize_layout_group_bounds_0060a340);
    }
    const auto count = field<std::int32_t>(group, 0x5AD);
    bool found = false;
    if (count > 0) {
        for (std::int32_t index = 0; index < count; ++index) {
            auto* child = field<void*>(group, 0x1ADu + static_cast<std::uint32_t>(index) * 4u);
            auto* table = field<const volatile std::uintptr_t*>(child, 0);
            if (static_cast<std::uint8_t>(reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[0x58 / 4])(child))) {
                table = field<const volatile std::uintptr_t*>(child, 0);
                auto* rectangle = reinterpret_cast<void*(__thiscall*)(void*)>(table[0x68 / 4])(child);
                if (!found) {
                    const auto x1 = field<std::uint32_t>(rectangle, 0);
                    const auto y1 = field<std::uint32_t>(rectangle, 4);
                    const auto x2 = field<std::uint32_t>(rectangle, 8);
                    const auto y2 = field<std::uint32_t>(rectangle, 12);
                    field<std::uint32_t>(layout_group_bounds_00f727fc, 0) = x1;
                    field<std::uint32_t>(layout_group_bounds_00f727fc, 4) = y1;
                    field<std::uint32_t>(layout_group_bounds_00f727fc, 8) = x2;
                    found = true;
                    field<std::uint32_t>(layout_group_bounds_00f727fc, 12) = y2;
                } else {
                    for (std::uint32_t offset = 0; offset != 16; offset += 4) {
                        const auto value = field<std::int32_t>(rectangle, offset);
                        const auto current = field<std::int32_t>(layout_group_bounds_00f727fc, offset);
                        if (offset < 8 ? value < current : value > current) field<std::int32_t>(layout_group_bounds_00f727fc, offset) = value;
                    }
                }
            }
        }
    }
    if (!found) {
        auto* table = field<const volatile std::uintptr_t*>(group, 0);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t*)>(table[0x64 / 4])(group, layout_group_bounds_00f727fc);
    }
    return layout_group_bounds_00f727fc;
}

// Main 0060A340.
void __cdecl finalize_layout_group_bounds_0060a340() {}

// Main 0060A350..0060A381.
std::uint32_t __fastcall offset_layout_group_0060a350(void* group, void*, std::uint32_t dx, std::uint32_t dy) {
    const auto count = field<std::int32_t>(group, 0x5AD);
    std::uint32_t result = 0;
    for (std::int32_t index = 0; index < count; ++index) {
        auto* child = field<void*>(group, 0x1ADu + static_cast<std::uint32_t>(index) * 4u);
        auto* table = field<const volatile std::uintptr_t*>(child, 0);
        result = reinterpret_cast<std::uint32_t(__thiscall*)(void*, std::uint32_t, std::uint32_t)>(table[0x6C / 4])(child, dx, dy);
    }
    return result;
}
}
