#pragma once
#include <cstdint>

namespace nr::graphics {
std::uint32_t __fastcall set_ogl_texture_dimensions_100152dc(void*, void*, volatile std::uint32_t, volatile std::uint32_t);
std::uint32_t __fastcall set_ogl_texture_quantum_1001541f(void*, void*, volatile std::uint32_t);
}

namespace nr2003::menus {
std::uint32_t __cdecl set_renderer_texture_dimensions_005d5160(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl set_renderer_texture_quantum_005d5180(std::uint32_t);
}
