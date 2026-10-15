#include "ogl_texture_interface.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This native callback requires MSVC x86 inline assembly.
#endif

namespace nr::graphics {
// rend_ogl.dll 10057A30, one byte.
__declspec(naked) void __cdecl ogl_shared_exit_callback_10057a30() {
    __asm { _emit 0c3h }
}
}
