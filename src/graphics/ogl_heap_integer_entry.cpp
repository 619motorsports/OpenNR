#include "ogl_heap_selector.h"

namespace nr::graphics {

// rend_ogl.dll 10062F8F..10062FA5, 23 bytes. Capture radix, end, then text.
__declspec(noinline) std::int32_t __cdecl parse_ogl_heap_integer_10062f8f(
    const char* volatile text_home, char** volatile end_home, int volatile radix_home) {
    const auto radix = radix_home;
    auto* end = end_home;
    const auto text = text_home;
    return parse_ogl_integer_core_10062fa6(text, end, radix, 0);
}

}
