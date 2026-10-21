#include "window_dialog_events.h"
#include "application_profile.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 0060B8F0..0060B981 retains the image and table captures across callbacks.
void __fastcall apply_dialog_button_state_0060b8f0(void* button, void*, std::uint32_t mode) {
    auto current_mode = static_cast<volatile std::uint32_t&>(mode);
    void* image = nullptr;
    if (current_mode & 2) image = field<void*>(button, 0x1DE);
    if (current_mode & 4) image = field<void*>(button, 0x1E2);
    if (!field<std::uint8_t>(button, 0x8F)) image = field<void*>(button, 0x1E6);
    if (!image) image = field<void*>(button, 0x1DA);
    if (image) {
        auto* sprite = field<void*>(button, 0x202);
        auto* bitmap = field<void*>(image, 0xC);
        if (field<void*>(sprite, 0x47) != bitmap) {
            auto* first_table = field<const volatile std::uintptr_t*>(sprite, 0);
            reinterpret_cast<void(__thiscall*)(void*)>(first_table[2])(sprite);
            auto* size_table = field<const volatile std::uintptr_t*>(sprite, 0);
            field<void*>(sprite, 0x47) = bitmap;
            const auto height = bitmap_height_0061a8d0(bitmap);
            const auto width = bitmap_width_0061a8c0(bitmap);
            reinterpret_cast<void(__thiscall*)(void*, std::uint32_t, std::uint32_t)>(size_table[0x24 / 4])(sprite, width, height);
            auto* final_table = field<const volatile std::uintptr_t*>(sprite, 0);
            reinterpret_cast<void(__thiscall*)(void*)>(final_table[2])(sprite);
            current_mode = static_cast<volatile std::uint32_t&>(mode);
        }
    }
    auto* table = field<const volatile std::uintptr_t*>(button, 0);
    field<std::uint32_t>(button, 0x1B2) = current_mode;
    reinterpret_cast<void(__thiscall*)(void*)>(table[0x70 / 4])(button);
}
}
