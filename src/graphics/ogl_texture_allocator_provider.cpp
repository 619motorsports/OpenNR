#include "ogl_texture_interface.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x10037200. See docs/graphics.md.
__declspec(naked) void* __cdecl get_ogl_cache_allocator_10037200() {
    __asm {
        MOV CL,byte ptr [ogl_cache_allocator_guard_1018ee5d]
        MOV AL,01h
        // TEST AL,CL: retain the original register encoding.
        _emit 084h
        _emit 0c8h
        JNZ loc_10037223
        MOV DL,CL
        PUSH offset ogl_shared_exit_callback_10057a30
        OR DL,AL
        MOV byte ptr [ogl_cache_allocator_guard_1018ee5d],DL
        CALL register_ogl_exit_callback_100595d3
        ADD ESP,04h
    loc_10037223:
        MOV EAX,offset ogl_cache_allocator_anchor_1018ee40
        RET
    }
}

// rend_ogl.dll 0x10057a30. See docs/graphics.md.
__declspec(naked) void __cdecl ogl_shared_exit_callback_10057a30() {
    __asm {
        _emit 0c3h
    }
}

// rend_ogl.dll 0x100595d3. See docs/graphics.md.
__declspec(naked) int __cdecl register_ogl_exit_callback_100595d3(void (__cdecl*)()) {
    __asm {
        PUSH dword ptr [ESP + 04h]
        CALL append_ogl_exit_callback_10059555
        NEG EAX
        SBB EAX,EAX
        POP ECX
        NEG EAX
        DEC EAX
        RET
    }
}

}
