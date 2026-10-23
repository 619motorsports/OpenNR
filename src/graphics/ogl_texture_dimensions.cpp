#include "ogl_texture_dimensions.h"

#pragma runtime_checks("", off)
namespace nr::graphics {
namespace {
volatile std::uint32_t& word(void* renderer, std::uint32_t offset) {
    return *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(renderer) + offset);
}
}

// rend_ogl.dll 100152DC..1001541E. Clamp the original public words before scanning.
std::uint32_t __fastcall set_ogl_texture_dimensions_100152dc(void* renderer, void*, volatile std::uint32_t width, volatile std::uint32_t height) {
    if (width > 0x400u) width = 0x400;
    if (height > 0x400u) height = 0x400;
    if (width < 0x40u) width = 0x40;
    if (height < 0x40u) height = 0x40;

    std::int32_t bit = 31;
    while (bit >= 0 && (width & (1u << (static_cast<std::uint32_t>(bit) & 31u))) == 0) --bit;
    word(renderer, 0x6da) = bit < 0 ? 0x80u : 1u << (static_cast<std::uint32_t>(bit) & 31u);

    bit = 31;
    while (bit >= 0 && (height & (1u << (static_cast<std::uint32_t>(bit) & 31u))) == 0) --bit;
    word(renderer, 0x6de) = bit < 0 ? 0x80u : 1u << (static_cast<std::uint32_t>(bit) & 31u);

    auto selected = word(renderer, 0x6e2);
    auto bound = word(renderer, 0x6da);
    if (selected > bound) word(renderer, 0x6e2) = word(renderer, 0x6da);
    selected = word(renderer, 0x6e2);
    bound = word(renderer, 0x6de);
    if (selected > bound) word(renderer, 0x6e2) = word(renderer, 0x6de);
    return reinterpret_cast<std::uintptr_t>(renderer);
}

// rend_ogl.dll 1001541F..100154B8. Zero takes the native 64 fallback and EAX=1.
std::uint32_t __fastcall set_ogl_texture_quantum_1001541f(void* renderer, void*, volatile std::uint32_t requested) {
    auto current = requested;
    auto bound = word(renderer, 0x6da);
    if (current > bound) requested = word(renderer, 0x6da);
    current = requested;
    bound = word(renderer, 0x6de);
    if (current > bound) requested = word(renderer, 0x6de);

    std::int32_t bit = 31;
    while (bit >= 0 && (requested & (1u << (static_cast<std::uint32_t>(bit) & 31u))) == 0) --bit;
    if (bit < 0) {
        word(renderer, 0x6e2) = 0x40;
        return 1;
    }
    word(renderer, 0x6e2) = 1u << (static_cast<std::uint32_t>(bit) & 31u);
    return reinterpret_cast<std::uintptr_t>(renderer);
}
}
