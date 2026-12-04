#include "main_renderer.h"
#include "menus/bff_input.h"

namespace nr2003::menus {

// Main 005D44F0..005D4503, 20 bytes.
std::uint32_t __cdecl create_session_renderer_resource_005d44f0(void** output) {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<void** volatile*>(receiver);
    auto target = reinterpret_cast<void* volatile*>(table)[0xa4 / 4];
    using Create = std::uint32_t (__thiscall*)(void*, void**);
    return reinterpret_cast<Create>(target)(receiver, output);
}

}
