#include "layout_layered_methods.h"
#include "bff_metrics.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 00616DD0..00616E96 replaces the layered text buffer and recomputes metrics.
__declspec(noinline) std::uint32_t __fastcall replace_layered_text_00616dd0(
    void* sprite, void*, const std::uint16_t* text) {
    const auto* old = field<const std::uint16_t*>(sprite, 0x7B);
    const auto equal = equal_layout_text_005faa90(text, old);
    if (static_cast<std::uint8_t>(equal)) return equal;
    auto* table = field<const volatile std::uintptr_t*>(sprite, 0);
    reinterpret_cast<void(__thiscall*)(void*)>(table[2])(sprite);
    auto* old_buffer = field<void*>(sprite, 0x7B);
    if (old_buffer) {
        mem_free_005cfccc(old_buffer);
        field<void*>(sprite, 0x7B) = nullptr;
    }
    if (text) {
        const auto size = layout_text_length_005fa9d0(text) * 2u + 2u;
        void* output = nullptr;
        void* allocated = mem_allocate_005cfce4(&output, size) ? output : nullptr;
        field<void*>(sprite, 0x7B) = allocated;
        if (allocated) {
            copy_layout_text_005fa9f0(static_cast<std::uint16_t*>(allocated), text);
        }
    }
    const auto count = field<std::int32_t>(sprite, 0x47);
    if (count > 0) {
        const auto fonts = field<std::uintptr_t>(sprite, 0x5F);
        for (std::uint32_t index = 0; index < static_cast<std::uint32_t>(count); ++index) {
            auto* font = field<BffResource*>(reinterpret_cast<void*>(fonts), index * 4u);
            if (!font) continue;
            const auto* stored_text = field<const std::uint16_t*>(sprite, 0x7B);
            const auto width = text_width_005fa4d0(font, nullptr, stored_text, 0, 0);
            const auto widths = field<std::uintptr_t>(sprite, 0x57);
            field<std::uint32_t>(reinterpret_cast<void*>(widths), index * 4u) = width;
            font = field<BffResource*>(reinterpret_cast<void*>(fonts), index * 4u);
            const auto descent = field<std::uint32_t>(font, 0x10);
            const auto ascent = field<std::uint32_t>(font, 0xC);
            const auto heights = field<std::uintptr_t>(sprite, 0x5B);
            field<std::uint32_t>(reinterpret_cast<void*>(heights), index * 4u) = descent + ascent + 1u;
        }
    }
    table = field<const volatile std::uintptr_t*>(sprite, 0);
    reinterpret_cast<void(__thiscall*)(void*)>(table[0x68 / 4])(sprite);
    table = field<const volatile std::uintptr_t*>(sprite, 0);
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[0x8 / 4])(sprite);
}

// Main 00616EA0..00616EE3 dispatches only catalog result one.
__declspec(noinline) std::uint32_t __fastcall set_layered_catalog_text_00616ea0(void* sprite, void*, std::uint32_t identifier) {
    std::uint16_t text[4096];
    auto result = translate_layout_text_005f9730(layout_text_catalog_00f72794, nullptr,
        static_cast<volatile std::uint32_t&>(identifier), text, 4095);
    if (result == 1) {
        auto* table = field<const volatile std::uintptr_t*>(sprite, 0);
        result = reinterpret_cast<std::uint32_t(__thiscall*)(void*, const std::uint16_t*)>(table[0x70 / 4])(sprite, text);
    }
    return result;
}

// Main 00616EF0..00616F27 always dispatches the widened temporary.
__declspec(noinline) std::uint32_t __fastcall set_layered_byte_text_00616ef0(void* sprite, void*, const std::uint8_t* input) {
    std::uint16_t text[4096];
    widen_font_bytes_005faa60(text, static_cast<const std::uint8_t* volatile&>(input));
    auto* table = field<const volatile std::uintptr_t*>(sprite, 0);
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*, const std::uint16_t*)>(table[0x70 / 4])(sprite, text);
}

// Main 006170D0..006170E5 captures the table between the two stores.
__declspec(noinline) std::uint32_t __fastcall move_layered_anchor_006170d0(void* sprite, void*, std::uint32_t x, std::uint32_t y) {
    const auto first = static_cast<volatile std::uint32_t&>(x);
    const auto second = static_cast<volatile std::uint32_t&>(y);
    field<std::uint32_t>(sprite, 0x6F) = first;
    auto* table = field<const volatile std::uintptr_t*>(sprite, 0);
    field<std::uint32_t>(sprite, 0x73) = second;
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[0x68 / 4])(sprite);
}
}
