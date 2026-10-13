#include "renderer_texture_cache.h"
#include "core/crt_startup.h"

using nr2003::core::register_exit_006c4f40;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005e4990. See docs/graphics.md.
__declspec(naked) void* __cdecl texture_node_allocator_005e4990() {
    __asm {
        MOV CL,byte ptr [texture_node_allocator_guard_00fae605]
        MOV AL,01h
        TEST AL,CL
        JNZ loc_005e49b3
        MOV DL,CL
        PUSH offset cleanup_texture_node_allocator_005e49c0
        OR DL,AL
        MOV byte ptr [texture_node_allocator_guard_00fae605],DL
        CALL register_exit_006c4f40
        ADD ESP,04h
    loc_005e49b3:
        MOV EAX,offset texture_node_allocator_anchor_00fae620
        RET
    }
}

// NR2003.exe 0x005e49c0. See docs/graphics.md.
__declspec(naked) void __cdecl cleanup_texture_node_allocator_005e49c0() {
    __asm {
        RET
    }
}

}

