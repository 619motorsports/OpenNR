#include "layout_text_methods.h"
#include "view_tables.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 00615300..00615334.
__declspec(noinline) void __fastcall dispose_layout_text_00615300(void* sprite, void*) {
    struct Capture { void* sprite; void* font; }; volatile Capture saved;
    saved.sprite = sprite;
    saved.font = field<void*>(saved.sprite, 0x4F);
    field<void* const*>(saved.sprite, 0) = layout_text_sprite_table_006fa528;
    if (saved.font) {
        __asm {
            mov eax, saved.font
            push eax
            call resource_manager_00611db0
            mov ecx, eax
            call ResourceManager::release_00612950
        }
    }
    auto text = field<void*>(saved.sprite, 0x47);
    if (text) mem_free_005cfccc(text);
    dispose_view_resource_base_00615080(saved.sprite, nullptr);
}

// NR2003.exe 00616F80..00616FA1.
__declspec(noinline) void* __fastcall destroy_layout_text_00616f80(void* sprite, void*, std::uint32_t) {
    struct Capture { void* sprite; std::uint32_t flags; }; volatile Capture saved;
    saved.sprite = sprite;
    dispose_layout_text_00615300(saved.sprite, nullptr);
    __asm {
        movzx eax, byte ptr [ebp+8]
        mov saved.flags, eax
    }
    if ((saved.flags & 1u) && saved.sprite) mem_free_005cfccc(saved.sprite);
    return saved.sprite;
}
}
