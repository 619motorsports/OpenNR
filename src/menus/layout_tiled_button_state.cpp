#include "layout_tiled_button.h"
#include <intrin.h>

namespace nr2003::menus {
using pump_detail::field;
__declspec(noinline) std::uint32_t __fastcall apply_tiled_button_state_0060cd60(void* button, void*, std::uint32_t) {
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* original = button;
    auto* record = field<void*>(original, 0xe);
    auto* sprite = field<void*>(original, 0x20e);
    std::uint32_t color = 0;
    void* font = nullptr;
    void* bitmap = nullptr;
    const auto y = field<std::uint32_t>(record, 0x439);
    const auto x = field<std::uint32_t>(record, 0x435);
    field<std::uint32_t>(sprite, 0x4b) = y;
    const auto mode = *reinterpret_cast<volatile std::uint8_t*>(incoming);
    field<std::uint32_t>(sprite, 0x47) = x;
    if (mode & 2) {
        color = field<std::uint32_t>(original, 0x1fa);
        font = field<void*>(original, 0x1f6);
        bitmap = field<void*>(original, 0x1de);
    }
    if (mode & 4) {
        color = field<std::uint32_t>(original, 0x202);
        const auto pressed_x = field<std::uint32_t>(record, 0x435);
        font = field<void*>(original, 0x1fe);
        bitmap = field<void*>(original, 0x1e2);
        const auto pressed_y = field<std::uint32_t>(record, 0x439);
        field<std::uint32_t>(sprite, 0x47) = pressed_x + 2u;
        field<std::uint32_t>(sprite, 0x4b) = pressed_y + 2u;
    }
    if (!field<std::uint8_t>(original, 0x8f)) {
        color = field<std::uint32_t>(original, 0x20a);
        font = field<void*>(original, 0x206);
        bitmap = field<void*>(original, 0x1e6);
    }
    if (!font) font = field<void*>(original, 0x1ee);
    if (!bitmap) bitmap = field<void*>(original, 0x1da);
    if (field<void*>(sprite, 0x57) != font) {
        reinterpret_cast<void(__thiscall*)(void*)>(field<void**>(sprite, 0)[2])(sprite);
        auto* table = field<void**>(sprite, 0);
        field<void*>(sprite, 0x57) = font;
        reinterpret_cast<void(__thiscall*)(void*)>(table[2])(sprite);
    }
    if (field<std::uint32_t>(sprite, 0x5b) != color) {
        field<std::uint32_t>(sprite, 0x5b) = color;
        reinterpret_cast<void(__thiscall*)(void*)>(field<void**>(sprite, 0)[2])(sprite);
    }
    replace_tiled_sprite_bitmap_0060abd0(sprite, nullptr, bitmap);
    std::uint32_t raw;
    __asm {
        mov eax, incoming
        mov eax, [eax]
        mov ecx, original
        mov edx, [ecx]
        mov [ecx+1B2h], eax
        call dword ptr [edx+70h]
        mov raw, eax
    }
    return raw;
}
__declspec(naked) std::uint32_t __fastcall set_tiled_button_text_0060ceb0(void*, void*, std::uint32_t) {
    __asm {
       mov ecx, [ecx+20Eh]
        jmp set_tiled_sprite_text_0060a9b0
    }
}
}
