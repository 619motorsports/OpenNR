#include "layout_multiline.h"
#include "view_tables.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FCA70..005FCABE.
__declspec(noinline) void __fastcall dispose_multiline_sprite_005fca70(void* sprite, void*) {
    struct Capture { void* sprite; void* font; } volatile saved;
    saved.sprite = sprite;
    field<void* const*>(saved.sprite, 0) = layout_multiline_sprite_table_006f8f10;
    clear_multiline_rows_005fcee0(saved.sprite, nullptr);
    saved.font = field<void*>(saved.sprite, 0x6F);
    if (saved.font) {
        __asm {
            push saved.font
            call resource_manager_00611db0
            mov ecx, eax
            call ResourceManager::release_00612950
        }
    }
    const auto rows = field<void*>(saved.sprite, 0x53);
    if (rows) {
        mem_free_005cfccc(rows);
        field<void*>(saved.sprite, 0x53) = nullptr;
        field<std::uint32_t>(saved.sprite, 0x47) = 0;
        field<std::uint32_t>(saved.sprite, 0x4B) = 0;
    }
    dispose_view_resource_base_00615080(saved.sprite, nullptr);
}

// NR2003.exe 005FD930..005FD951.
__declspec(noinline) void* __fastcall destroy_multiline_sprite_005fd930(void* sprite, void*, std::uint32_t) {
    struct Capture { void* sprite; std::uint32_t flags; } volatile saved;
    saved.sprite = sprite;
    dispose_multiline_sprite_005fca70(saved.sprite, nullptr);
    __asm {
        movzx eax, byte ptr [ebp + 8]
        mov saved.flags, eax
    }
    if ((saved.flags & 1u) && saved.sprite) mem_free_005cfccc(saved.sprite);
    return saved.sprite;
}
}
