#include "ogl_integer_runtime.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x100626b5, actual thread state plus the error-field byte offset.
__declspec(naked) std::int32_t* __cdecl ogl_error_pointer_100626b5() {
    __asm {
        CALL get_ogl_thread_state_1005ed6f
        ADD EAX,08h
        _emit 0c3h
    }
}

}
