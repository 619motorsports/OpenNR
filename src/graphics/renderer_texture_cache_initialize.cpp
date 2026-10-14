#include "renderer_texture_cache_startup.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005e90d0. See docs/graphics.md.
__declspec(naked) void __cdecl initialize_texture_cache_005e90d0() {
    __asm {
        XOR EAX,EAX
        MOV dword ptr [texture_cache_state_00f6e468 + 08h],offset texture_cache_state_00f6e468 + 04h
        MOV [texture_cache_state_00f6e468],EAX
        MOV [texture_cache_state_00f6e468 + 04h],EAX
        MOV [texture_cache_state_00f6e468 + 0ch],EAX
        MOV [texture_cache_state_00f6e468 + 010h],EAX
        RET
    }
}

}

