#include "ogl_compiled_state.h"

namespace nr::graphics {

// rend_ogl.dll 10011EF0..10011F0E.
std::uint32_t __cdecl initialize_ogl_defaults_10011ef0(void* output) {
    std::memset(output, 0, 88);
    ogl_module_store(output, 0x24, std::uint32_t(0));
    ogl_module_store(output, 0x28, std::uint32_t(0));
    ogl_module_store(output, 0x2C, std::uint32_t(0x3F800000));
    return 0;
}

// rend_ogl.dll 10011F10..10011F80; the write order matters when output pointers overlap.
std::uint32_t __cdecl initialize_ogl_outputs_10011f10(std::uint32_t* a1, std::uint32_t* a2, std::uint32_t* a3,
    std::uint32_t* a4, std::uint32_t* a5, std::uint32_t* a6, std::uint32_t* a7, std::uint32_t* a8,
    std::uint32_t* a9, std::uint32_t* a10, std::uint32_t* a11) {
    *a1 = 0;
    *a2 = 0;
    *a4 = 0;
    *a3 = 0;
    *a5 = 0;
    *a7 = 0x3F800000;
    *a6 = 0;
    *a8 = 0;
    *a10 = 0;
    *a9 = 0x3F800000;
    *a11 = 0;
    return 0;
}

// rend_ogl.dll 10011F90..10012014.
std::uint32_t __cdecl initialize_ogl_outputs_10011f90(std::uint32_t* a1, std::uint32_t* a2, std::uint32_t* a3,
    std::uint32_t* a4, std::uint32_t* a5, std::uint32_t* a6, std::uint32_t* a7, std::uint32_t* a8,
    std::uint32_t* a9, std::uint32_t* a10, std::uint32_t* a11, std::uint32_t* a12, std::uint32_t* a13) {
    *a1 = 0;
    *a2 = 0;
    *a4 = 0;
    *a3 = 0;
    *a7 = 0;
    *a5 = 0;
    *a6 = 0;
    *a10 = 0;
    *a8 = 0;
    *a9 = 0x3F800000;
    *a13 = 0;
    *a11 = 0x3F800000;
    *a12 = 0;
    return 0;
}

}
