#include "layout_layered_state.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 00616C20..00616D16 computes signed maxima from wrapping coordinate sums.
__declspec(noinline) void __fastcall size_layered_text_00616c20(void* sprite, void*) {
    std::int32_t width = 0;
    std::int32_t height = 0;
    const auto count = field<std::int32_t>(sprite, 0x47);
    if (count > 0) {
        auto* xs = field<const volatile std::uint32_t*>(sprite, 0x4F);
        auto* heights = field<const volatile std::uint32_t*>(sprite, 0x5B);
        auto* ys = field<const volatile std::uint32_t*>(sprite, 0x53);
        auto* widths = field<const volatile std::uint32_t*>(sprite, 0x57);
        for (std::int32_t index = 0; index < count; ++index) {
            const auto extent = widths[index];
            const auto x = xs[index];
            const auto right = static_cast<std::int32_t>(extent + x);
            if (right > width) width = right;
            const auto y = ys[index];
            const auto layer_height = heights[index];
            const auto bottom = static_cast<std::int32_t>(y + layer_height);
            if (bottom > height) height = bottom;
        }
    }
    const auto old_width = field<std::int32_t>(sprite, 0x67);
    if (width > old_width || height > field<std::int32_t>(sprite, 0x6B)) {
        if (width > old_width) field<std::int32_t>(sprite, 0x67) = width;
        if (height > field<std::int32_t>(sprite, 0x6B)) field<std::int32_t>(sprite, 0x6B) = height;
        const auto current_height = field<std::uint32_t>(sprite, 0x6B);
        const auto current_width = field<std::uint32_t>(sprite, 0x67);
        auto* table = field<const volatile std::uintptr_t*>(sprite, 0);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t, std::uint32_t)>(table[0x24 / 4])(sprite, current_width, current_height);
    }
    const auto mode = field<std::uint32_t>(sprite, 0x77);
    if (mode == 2) {
        const auto y = field<std::uint32_t>(sprite, 0x73);
        const auto current_width = field<std::int32_t>(sprite, 0x67);
        const auto x = field<std::uint32_t>(sprite, 0x6F);
        auto* table = field<const volatile std::uintptr_t*>(sprite, 0);
        const auto aligned_x = x - static_cast<std::uint32_t>(current_width / 2);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t, std::uint32_t)>(table[0x1C / 4])(sprite, aligned_x, y);
    } else if (mode == 1) {
        const auto x = field<std::uint32_t>(sprite, 0x6F);
        const auto current_width = field<std::uint32_t>(sprite, 0x67);
        const auto y = field<std::uint32_t>(sprite, 0x73);
        auto* table = field<const volatile std::uintptr_t*>(sprite, 0);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t, std::uint32_t)>(table[0x1C / 4])(sprite, x - current_width, y);
    } else if (mode == 0) {
        const auto y = field<std::uint32_t>(sprite, 0x73);
        const auto x = field<std::uint32_t>(sprite, 0x6F);
        auto* table = field<const volatile std::uintptr_t*>(sprite, 0);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t, std::uint32_t)>(table[0x1C / 4])(sprite, x, y);
    }
}
}
