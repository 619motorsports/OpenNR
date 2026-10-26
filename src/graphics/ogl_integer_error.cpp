#include "ogl_integer_runtime.h"

namespace nr::graphics {

// rend_ogl.dll 100626B5..100626BD, 9 bytes. Use the genuine module TLS producer.
__declspec(noinline) std::int32_t* __cdecl ogl_error_pointer_100626b5() {
    return reinterpret_cast<std::int32_t*>(
        reinterpret_cast<std::uintptr_t>(get_ogl_thread_state_1005ed6f()) + 8u);
}

}
