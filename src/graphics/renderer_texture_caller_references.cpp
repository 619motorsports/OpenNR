#include "renderer_texture_callers.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005d3e50. See docs/graphics.md.
__declspec(naked) void __cdecl retain_graphics_object_005d3e50(void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        INC dword ptr [EAX + 04h]
        RET
    }
}

// NR2003.exe 0x005d3e80. See docs/graphics.md.
__declspec(naked) void __cdecl retain_graphics_object_005d3e80(void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        INC dword ptr [EAX + 04h]
        RET
    }
}

}

