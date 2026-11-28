#include "view_registry_renderer.h"
#include "bff_input.h"
#include "graphics/main_bitmap.h"

namespace nr2003::menus {

void __cdecl draw_registry_renderer_text_005d4340(std::int32_t x, std::int32_t y, const char* text, std::uint32_t color, std::uint32_t last) {
    auto last_value = static_cast<volatile std::uint32_t&>(last);
    auto* initial_receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(initial_receiver);
    struct ColorPacket { std::uint32_t color, last; };
    volatile ColorPacket packet{last_value, last_value};
    reinterpret_cast<BitmapColorView*>(const_cast<std::uint32_t*>(&packet.color))->copy_bitmap_color_00446e70(&color);
    auto* text_value = static_cast<const char* volatile&>(text);
    auto y_value = static_cast<volatile std::int32_t&>(y);
    auto x_value = static_cast<volatile std::int32_t&>(x);
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    using Callback = void(__thiscall*)(void*, std::int32_t, std::int32_t, const char*, std::uint32_t, std::uint32_t);
    reinterpret_cast<Callback>(table[35])(receiver, x_value, y_value, text_value, packet.color, packet.last);
}

std::uint8_t* __cdecl construct_registry_color_0047aa90(std::uint8_t* output, std::uint32_t red, std::uint32_t green, std::uint32_t blue) {
    auto* destination = static_cast<std::uint8_t* volatile&>(output);
    auto blue_value = *reinterpret_cast<volatile std::uint8_t*>(&blue);
    auto green_value = *reinterpret_cast<volatile std::uint8_t*>(&green);
    auto* fields = static_cast<volatile std::uint8_t*>(destination);
    fields[0] = blue_value;
    auto red_value = *reinterpret_cast<volatile std::uint8_t*>(&red);
    fields[1] = green_value;
    fields[2] = red_value;
    fields[3] = 0xFF;
    return destination;
}

}
