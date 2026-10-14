#include "ogl_text_wrappers.h"

#include <cassert>
#include <cstring>

namespace nr::graphics {

void check_ogl_text_length() {
    const char* cases[] = {"", "a", "abc", "abcdef"};
    for (const char* value : cases) {
        const auto length = static_cast<std::uint32_t>(std::strlen(value));
        for (std::uint32_t bound = 0; bound != 9; ++bound) {
            const auto expected = bound < length ? bound : length;
            assert(ogl_text_length_10063458(value, bound) == expected);
        }
    }
    // The original routine reads one byte at the limit; provide that byte.
    const char bounded[] = {'a', 'b', 'c', 'x'};
    assert(ogl_text_length_10063458(bounded, 0) == 0);
    assert(ogl_text_length_10063458(bounded, 3) == 3);
    const char interior[] = {'a', '\0', 'x'};
    assert(ogl_text_length_10063458(interior, 2) == 1);
}

}
