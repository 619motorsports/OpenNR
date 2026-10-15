#include "ogl_float_conversion.h"

namespace nr::graphics {

// rend_ogl.dll 0x1005fce6 and 0x1005fd13, 45 bytes each. Keep partial parser output uninitialized.
std::int32_t __cdecl parse_ogl_double_1005fce6(void* output, const char* text) {
    OglExtended12 value;
    parse_ogl_extended_100626ca(&value, &text, text, 0, 0, 0, 0);
    return pack_ogl_double_1005fcba(&value, output);
}
std::int32_t __cdecl parse_ogl_single_1005fd13(void* output, const char* text) {
    OglExtended12 value;
    parse_ogl_extended_100626ca(&value, &text, text, 0, 0, 0, 0);
    return pack_ogl_single_1005fcd0(&value, output);
}

// rend_ogl.dll 0x1005fcba and 0x1005fcd0, 22 bytes each; preserve the backend status.
std::int32_t __cdecl pack_ogl_double_1005fcba(const OglExtended12* value, void* output) {
    return pack_ogl_extended_1005fb4e(value, output, &ogl_double_descriptor_10072ec8);
}
std::int32_t __cdecl pack_ogl_single_1005fcd0(const OglExtended12* value, void* output) {
    return pack_ogl_extended_1005fb4e(value, output, &ogl_single_descriptor_10072ee0);
}

}
