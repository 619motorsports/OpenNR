#include "ogl_crt_lowio.h"

namespace nr::graphics {

// rend_ogl.dll 100626BE, 9 bytes; the actual TLS producer stays unresolved.
volatile std::uint32_t* __cdecl ogl_os_error_pointer_100626be() {
    return reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(get_ogl_thread_state_1005ed6f()) + 12);
}

// rend_ogl.dll 10062642, 115 bytes.
void __cdecl ogl_map_os_error_10062642(std::uint32_t windows_error) {
    *ogl_os_error_pointer_100626be() = windows_error;
    for (unsigned index = 0; index < 45; ++index) {
        if (windows_error == ogl_win32_errors_10074f40[index].windows_error) {
            volatile auto* error = ogl_error_pointer_100626b5();
            *error = ogl_win32_errors_10074f40[index].runtime_error;
            return;
        }
    }
    if (windows_error >= 19 && windows_error <= 36) {
        *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 13;
        return;
    }
    if (windows_error >= 188 && windows_error <= 202) {
        *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 8;
        return;
    }
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 22;
}

}
