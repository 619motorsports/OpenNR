#include "rts_native_float_conversion.h"

namespace nr::physics {

// rts.dll 0x10019f73, 78 bytes.
void __cdecl rts_cropzeros_10019f73(char* text) {
    const auto decimal = *reinterpret_cast<volatile char*>(&rts_decimal_point_1002c840);
    char current = rts_float_read(text);
    while (current != 0 && current != decimal) current = rts_float_read(++text);
    current = rts_float_read(text++);
    if (current == 0) return;
    current = rts_float_read(text);
    while (current != 0 && current != 'e' && current != 'E') current = rts_float_read(++text);
    char* tail = text;
    do { --text; } while (rts_float_read(text) == '0');
    if (rts_float_read(text) == decimal) --text;
    do {
        current = rts_float_read(tail++);
        rts_float_byte(++text) = current;
    } while (current != 0);
}

}
