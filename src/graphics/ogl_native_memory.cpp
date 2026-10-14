#include "ogl_texture_interface.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered import bridges require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x10057d0e: original six-byte native import JMP.
__declspec(naked) success __cdecl ogl_mem_allocate_10057d0e(void**, unsigned long) {
    __asm { JMP _memAlloc }
}

// rend_ogl.dll 0x10057d08: original six-byte native import JMP.
__declspec(naked) void __cdecl ogl_mem_free_10057d08(void*) {
    __asm { JMP _memFree }
}

}
