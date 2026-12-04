#include "ogl_perspective_apply.h"
#pragma runtime_checks("", off)
namespace nr::graphics {
// rend_ogl.dll 10058D50..10058DB6. Raw words move forward, including overlapping ranges.
void* __fastcall transfer_ogl_word_matrix_10058d50(void* destination, void*, const volatile std::uint32_t* volatile source) {
    const auto* input = source;
    auto* output = static_cast<volatile std::uint32_t*>(destination);
    for (std::uint32_t index = 0; index != 16; ++index) output[index] = input[index];
    return destination;
}
}
