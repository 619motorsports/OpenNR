#include "../platform/ptr32.h"
#include "layout_tiled_button.h"
#include "layout_text_methods.h"
#include "view_object_initialize.h"
#include "view_tables.h"

namespace nr2003::menus {
using pump_detail::field;
namespace {
std::uint32_t invalidate(void* object) {
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(field<void**>(object, 0)[2])(object);
}
void* load_font(const char* name) {
    return load_layout_font_00612040(resource_manager_00611db0(), nullptr, name);
}
void release_font(void* font) {
    resource_manager_00611db0()->release_00612950(font);
}
}
__declspec(noinline) std::uint32_t __fastcall set_tiled_sprite_text_0060a9b0(void* sprite, void*, std::uint32_t identifier) {
    void* output = nullptr;
    std::uint16_t text[4096];
    auto raw = translate_layout_text_005f9730(layout_text_catalog_00f72794, nullptr, identifier, text, 0xfff);
    if (raw == 1) {
        auto* old = field<std::uint16_t*>(sprite, 0x4f);
        raw = equal_layout_text_005faa90(text, old);
        if (!static_cast<std::uint8_t>(raw)) {
            if (old) mem_free_005cfccc(old);
            const auto bytes = layout_text_length_005fa9d0(text) * 2u + 2u;
            auto* allocated = mem_allocate_005cfce4(&output, bytes) ? output : nullptr;
            field<void*>(sprite, 0x4f) = allocated;
            raw = nr::platform::ptr_to_u32(allocated);
            if (allocated) {
                invalidate(sprite);
                copy_layout_text_005fa9f0(field<std::uint16_t*>(sprite, 0x4f), text);
                raw = invalidate(sprite);
            }
        }
    }
    return raw;
}
__declspec(noinline) void* __fastcall initialize_tiled_sprite_0060aa60(void* sprite, void*, std::uint32_t x,
    std::uint32_t y, std::uint32_t text_x, std::uint32_t text_y, std::uint32_t identifier, const char* font_name, void* bitmap) {
    const auto height = bitmap_height_0061a8d0(bitmap);
    const auto width = bitmap_width_0061a8c0(bitmap);
    initialize_view_resource_base_00614fd0(sprite, nullptr,
        static_cast<std::int32_t>(x), static_cast<std::int32_t>(y),
        static_cast<std::int32_t>(width), static_cast<std::int32_t>(height), 0, 0);
    field<void* const*>(sprite, 0) = layout_tiled_sprite_table_006f9c90;
    field<void*>(sprite, 0x57) = font_name ? load_font(font_name) : nullptr;
    field<std::uint32_t>(sprite, 0x5b) = 0;
    field<void*>(sprite, 0x4f) = nullptr;
    field<std::uint32_t>(sprite, 0x53) = 0;
    field<void*>(sprite, 0x5f) = bitmap;
    set_tiled_sprite_text_0060a9b0(sprite, nullptr, identifier);
    field<std::uint32_t>(sprite, 0x47) = text_x;
    field<std::uint32_t>(sprite, 0x4b) = text_y;
    return sprite;
}
void __fastcall dispose_tiled_sprite_0060ab00(void* sprite, void*) {
    auto* font = field<void*>(sprite, 0x57);
    field<void* const*>(sprite, 0) = layout_tiled_sprite_table_006f9c90;
    if (font) release_font(font);
    dispose_view_resource_base_00615080(sprite, nullptr);
}
__declspec(noinline) void* __fastcall destroy_tiled_sprite_0060d130(void* sprite, void*, std::uint32_t flags) {
    dispose_tiled_sprite_0060ab00(sprite, nullptr);
    if ((flags & 1u) && sprite) mem_free_005cfccc(sprite);
    return sprite;
}
__declspec(noinline) std::uint32_t __fastcall replace_tiled_sprite_bitmap_0060abd0(void* sprite, void*, void* replacement) {
    if (field<void*>(sprite, 0x5f) != replacement) {
        invalidate(sprite);
        auto* table = field<void**>(sprite, 0);
        field<void*>(sprite, 0x5f) = replacement;
        const auto height = bitmap_height_0061a8d0(replacement);
        const auto width = bitmap_width_0061a8c0(replacement);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t, std::uint32_t)>(table[0x24 / 4])(sprite, width, height);
        return invalidate(sprite);
    }
    return 0;
}
}
