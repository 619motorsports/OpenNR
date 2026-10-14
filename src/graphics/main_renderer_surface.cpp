#include "menus/view_registry_geometry.h"
#include "graphics/main_renderer.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) void* __cdecl get_renderer_surface_005d35f0() {
    __asm {
        mov eax, dword ptr [renderer_surface_00f5e85c]
        ret
    }
}

}

