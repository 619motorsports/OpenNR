#include "ogl_float_conversion.h"

namespace nr::graphics {

// rend_ogl.dll 0x1005a6c0, 78 bytes.
void __cdecl trim_ogl_float_1005a6c0(char* text) {
    const auto decimal = *reinterpret_cast<volatile char*>(&ogl_decimal_point_10072bb0);
    char current = ogl_float_read(text);
    while (current != 0 && current != decimal) current = ogl_float_read(++text);
    current = ogl_float_read(text++);
    if (current == 0) return;
    current = ogl_float_read(text);
    while (current != 0 && current != 'e' && current != 'E') current = ogl_float_read(++text);
    char* tail = text;
    do { --text; } while (ogl_float_read(text) == '0');
    if (ogl_float_read(text) == decimal) --text;
    do {
        current = ogl_float_read(tail++);
        ogl_float_byte(++text) = current;
    } while (current != 0);
}

}
