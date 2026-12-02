#include "layout_text_methods.h"
#include "view_tables.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 00615300..00615334.
__declspec(noinline) void __fastcall dispose_layout_text_00615300(void* sprite, void*) {
    auto* font = field<void*>(sprite, 0x4F);
    field<void* const*>(sprite, 0) = layout_text_sprite_table_006fa528;
    if (font) {
        resource_manager_00611db0()->release_00612950(font);
    }
    auto* text = field<void*>(sprite, 0x47);
    if (text) mem_free_005cfccc(text);
    dispose_view_resource_base_00615080(sprite, nullptr);
}

// NR2003.exe 00616F80..00616FA1.
__declspec(noinline) void* __fastcall destroy_layout_text_00616f80(void* sprite, void*, std::uint32_t flags) {
    dispose_layout_text_00615300(sprite, nullptr);
    if ((flags & 1u) && sprite) mem_free_005cfccc(sprite);
    return sprite;
}
}
