#include "ogl_heap_selector.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x10062f8f; four stack arguments enter the actual parser.
__declspec(naked) std::int32_t __cdecl parse_ogl_heap_integer_10062f8f(const char*, char**, int) {
    __asm {
        PUSH 00h
        PUSH dword ptr [ESP + 010h]
        PUSH dword ptr [ESP + 010h]
        PUSH dword ptr [ESP + 010h]
        CALL parse_ogl_integer_core_10062fa6
        ADD ESP,010h
        _emit 0c3h
    }
}

}
