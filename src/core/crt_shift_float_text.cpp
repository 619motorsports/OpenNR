#include "crt_float_backends.h"

namespace nr2003::core {

void __cdecl crt_shift_float_text_006cc06a(char* text, std::int32_t offset) {
    if (offset == 0) {
        return;
    }

    const auto size = crt_strlen_006cbb00(text) + 1u;
    crt_move_006c5390(text + offset, text, size);
}

}
