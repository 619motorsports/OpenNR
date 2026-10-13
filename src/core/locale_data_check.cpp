#include "crt_locale.h"

#include <cassert>

namespace nr2003::core {

void check_crt_locale_data() {
    assert(locale_identifier_00f9f3a8 == 0);
    assert(locale_writers_00faec8c == 0 && locale_readers_00faec90 == 0);
    assert(ctype_table_0075d250 == default_ctype_0075d258 + 1);
    assert(multibyte_width_0075d45c == 1);
    assert(ctype_table_0075d250[-1] == 0);
    assert(ctype_table_0075d250[0] == 0x20);
    assert(ctype_table_0075d250[' '] == 0x48);
    assert(ctype_table_0075d250['0'] == 0x84);
    assert(ctype_table_0075d250['A'] == 0x81);
    assert(ctype_table_0075d250['G'] == 1);
    assert(ctype_table_0075d250['a'] == 0x82);
    assert(ctype_table_0075d250['g'] == 2);
    for (unsigned value = 128; value != 256; ++value) assert(ctype_table_0075d250[value] == 0);
    const char text[] = "abcd";
    assert(locale_text_length_006d04e8(text, 0) == 0);
    assert(locale_text_length_006d04e8(text, 1) == 1);
    assert(locale_text_length_006d04e8(text, 3) == 3);
    assert(locale_text_length_006d04e8(text, 4) == 4);
    assert(locale_text_length_006d04e8(text, 5) == 4);
    assert(locale_text_length_006d04e8(text, -1) == 4);
    assert(locale_text_length_006d04e8("", 0) == 0);
}

}
