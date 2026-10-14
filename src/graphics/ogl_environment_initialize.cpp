#include "ogl_environment.h"

namespace nr::graphics {
// rend_ogl.dll 1005EE76, 185 bytes.
void __cdecl initialize_ogl_environment_1005ee76() {
    if (ogl_multibyte_initialized_10195528 == 0) initialize_ogl_multibyte_10062f73();
    auto cursor = reinterpret_cast<std::uintptr_t>(ogl_environment_block_1017a9cc);
    std::uint32_t count = 0;
    for (;;) {
        const auto first = ogl_small_byte(cursor);
        if (!first) break;
        if (first != '=') ++count;
        cursor += ogl_strlen_1005d2d0(reinterpret_cast<const char*>(cursor)) + 1;
    }
    auto slots = reinterpret_cast<std::uintptr_t>(allocate_ogl_crt_heap_1005aea9(count * 4 + 4));
    ogl_environment_vector_1017a9a0 = reinterpret_cast<char**>(slots);
    if (!slots) ogl_amsg_exit_1005a5ba(9);
    cursor = reinterpret_cast<std::uintptr_t>(ogl_environment_block_1017a9cc);
    while (ogl_small_byte(cursor) != 0) {
        const auto bytes = ogl_strlen_1005d2d0(reinterpret_cast<const char*>(cursor)) + 1;
        if (ogl_small_byte(cursor) != '=') {
            auto* entry = static_cast<char*>(allocate_ogl_crt_heap_1005aea9(bytes));
            ogl_heap_field<char*>(reinterpret_cast<void*>(slots), 0) = entry;
            if (!entry) ogl_amsg_exit_1005a5ba(9);
            ogl_strcpy_1005fed0(ogl_heap_field<char*>(reinterpret_cast<void*>(slots), 0), reinterpret_cast<const char*>(cursor));
            slots += 4;
        }
        cursor += bytes;
    }
    free_ogl_crt_heap_100618c5(ogl_environment_block_1017a9cc);
    ogl_environment_block_1017a9cc = nullptr;
    ogl_small_word(slots) = 0;
    ogl_environment_initialized_10195524 = 1;
}

// rend_ogl.dll 10062F73, 28 bytes.
void __cdecl initialize_ogl_multibyte_10062f73() {
    if (ogl_multibyte_initialized_10195528 == 0) {
        set_ogl_multibyte_codepage_10062b9b(-3);
        ogl_multibyte_initialized_10195528 = 1;
    }
}
}
