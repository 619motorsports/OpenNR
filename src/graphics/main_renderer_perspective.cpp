#include "ogl_perspective_view.h"
#include "menus/bff_input.h"
namespace nr2003::menus {
// NR2003.exe 005D4010..005D4023.
std::uint32_t __cdecl create_renderer_perspective_view_005d4010(void** output) {
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto table = *static_cast<void***>(renderer);
    using Create = std::uint32_t (__thiscall*)(void*, void**);
    return reinterpret_cast<Create>(table[0x94 / 4])(renderer, output);
}
}
