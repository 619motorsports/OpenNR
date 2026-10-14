#include "renderer_texture_cache_startup.h"
#include "core/crt_startup.h"

using nr2003::core::register_exit_006c4f40;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005e90c0. See docs/graphics.md.
__declspec(naked) void __cdecl start_texture_cache_005e90c0() {
    __asm {
        CALL initialize_texture_cache_005e90d0
        JMP register_texture_cache_cleanup_005e9100
    }
}

// NR2003.exe 0x005e9100. See docs/graphics.md.
__declspec(naked) void __cdecl register_texture_cache_cleanup_005e9100() {
    __asm {
        PUSH offset dispose_texture_cache_005e9110
        CALL register_exit_006c4f40
        POP ECX
        RET
    }
}

}

