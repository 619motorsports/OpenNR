#include "layout_text_methods.h"
#include "bff_draw.h"
#include "../graphics/main_bitmap.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FDB50..005FDB53.
__declspec(noinline) void* __fastcall layout_draw_origin_005fdb50(void* sprite, void*) {
    return static_cast<std::uint8_t*>(sprite) + 8;
}

// NR2003.exe 006029C0..006029C3.
__declspec(noinline) std::uint32_t __fastcall layout_font_top_006029c0(void* font, void*) {
    return field<std::uint32_t>(font, 0xC);
}

// NR2003.exe 006029F0..00602A04.
__declspec(noinline) std::uint32_t __fastcall get_layout_text_origin_006029f0(void* sprite, void*, std::uint32_t* x, std::uint32_t* y) {
    *x = field<std::uint32_t>(sprite, 0x57);
    const auto value = field<std::uint32_t>(sprite, 0x5B);
    *y = value;
    return value;
}

// NR2003.exe 00602A10..00602A20.
__declspec(noinline) std::uint32_t __fastcall set_layout_text_origin_00602a10(void* sprite, void*, std::uint32_t x, std::uint32_t y) {
    field<std::uint32_t>(sprite, 0x57) = x;
    field<std::uint32_t>(sprite, 0x5B) = y;
    return x;
}

// NR2003.exe 00602A30..00602A59.
__declspec(noinline) std::uint32_t __fastcall move_layout_text_origin_00602a30(void* sprite, void*, std::uint32_t x, std::uint32_t y) {
    reinterpret_cast<std::uint32_t(__thiscall*)(void*, std::uint32_t, std::uint32_t)>(
        field<void**>(sprite, 0)[0x1C / 4])(sprite, x, y);
    auto* table = field<void**>(sprite, 0);
    field<std::uint32_t>(sprite, 0x57) = x;
    field<std::uint32_t>(sprite, 0x5B) = y;
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[0x90 / 4])(sprite);
}

// NR2003.exe 00602A60..00602A69.
__declspec(noinline) std::uint32_t __fastcall set_layout_text_width_00602a60(void* sprite, void*, std::uint32_t width) {
    field<std::uint32_t>(sprite, 0x67) = width;
    return width;
}

// NR2003.exe 00602A70..00602A7A.
__declspec(noinline) std::uint32_t __fastcall layout_text_ready_00602a70(void* sprite, void*) {
    return field<void*>(sprite, 0x4F) != nullptr;
}

// NR2003.exe 00615340..006153AA.
__declspec(noinline) void __fastcall draw_layout_text_00615340(void* sprite, void*, std::uint32_t x, std::uint32_t y) {
    const auto* text = field<const std::uint16_t*>(sprite, 0x47);
    if (!text || !*text || !field<void*>(sprite, 0x4F)) return;
    auto* first = layout_draw_origin_005fdb50(sprite, nullptr);
    std::uint32_t color = 0;
    reinterpret_cast<BitmapColorView*>(&color)->copy_bitmap_color_00446e70(
        static_cast<const std::uint8_t*>(sprite) + 0x53);
    auto* second = layout_draw_origin_005fdb50(sprite, nullptr);
    const auto top = layout_font_top_006029c0(field<void*>(sprite, 0x4F), nullptr);
    const auto draw_y = field<std::uint32_t>(second, 4) + top + field<std::uint32_t>(sprite, 0x3A) + y;
    const auto draw_x = field<std::uint32_t>(sprite, 0x36) + field<std::uint32_t>(first, 0) + x;
    using DrawBffTextFn = void(__fastcall*)(BffResource*, void*, std::int32_t, std::int32_t, std::uint32_t, const std::uint16_t*);
    reinterpret_cast<DrawBffTextFn>(&draw_bff_text_005fa340)(
        field<BffResource*>(sprite, 0x4F), nullptr,
        static_cast<std::int32_t>(draw_x), static_cast<std::int32_t>(draw_y),
        color, text);
}
}
