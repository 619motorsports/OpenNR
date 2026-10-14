#include "ogl_texture_runtime.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x10061572. See docs/graphics.md.
__declspec(naked) int __cdecl call_ogl_new_handler_10061572(std::uint32_t) {
    __asm {
        MOV EAX,dword ptr [ogl_new_handler_1017ab58]
        TEST EAX,EAX
        JZ loc_1006158a
        PUSH dword ptr [ESP + 04h]
        CALL EAX
        TEST EAX,EAX
        POP ECX
        JZ loc_1006158a
        PUSH 01h
        POP EAX
        _emit 0c3h
    loc_1006158a:
        XOR EAX,EAX
        _emit 0c3h
    }
}

}
