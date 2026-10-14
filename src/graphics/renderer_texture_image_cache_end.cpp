#include "renderer_texture_image_lifetime.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005ea8b0. See docs/graphics.md.
__declspec(naked) void* __fastcall texture_image_cache_end_005ea8b0(void*, void*, void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        ADD ECX,04h
        MOV dword ptr [EAX],ECX
        RET 04h
    }
}

}

