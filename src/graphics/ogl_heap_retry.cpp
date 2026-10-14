#include "ogl_texture_runtime.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x1005aea9. See docs/graphics.md.
__declspec(naked) void* __cdecl allocate_ogl_crt_heap_1005aea9(std::uint32_t) {
    __asm {
        PUSH dword ptr [ogl_malloc_retry_1017ab5c]
        PUSH dword ptr [ESP + 08h]
        CALL allocate_ogl_with_retry_1005aebb
        POP ECX
        POP ECX
        _emit 0c3h
    }
}

// rend_ogl.dll 0x1005aebb. See docs/graphics.md.
__declspec(naked) void* __cdecl allocate_ogl_with_retry_1005aebb(std::uint32_t, int) {
    __asm {
        CMP dword ptr [ESP + 04h],-020h
        JA loc_1005aee4
    loc_1005aec2:
        PUSH dword ptr [ESP + 04h]
        CALL allocate_ogl_heap_block_1005aee7
        TEST EAX,EAX
        POP ECX
        JNZ loc_1005aee6
        CMP dword ptr [ESP + 08h],EAX
        JZ loc_1005aee6
        PUSH dword ptr [ESP + 04h]
        CALL call_ogl_new_handler_10061572
        TEST EAX,EAX
        POP ECX
        JNZ loc_1005aec2
    loc_1005aee4:
        XOR EAX,EAX
    loc_1005aee6:
        _emit 0c3h
    }
}

}
