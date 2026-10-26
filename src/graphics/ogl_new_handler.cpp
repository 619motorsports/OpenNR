#include "ogl_texture_runtime.h"

namespace nr::graphics {

// rend_ogl.dll 10061572..1006158C, 27 bytes. Load size only when the captured handler exists.
__declspec(noinline) int __cdecl call_ogl_new_handler_10061572(std::uint32_t volatile size_home) {
    const auto handler = *static_cast<OglNewHandler volatile*>(&ogl_new_handler_1017ab58);
    if (!handler) return 0;
    return handler(size_home) != 0 ? 1 : 0;
}

}
