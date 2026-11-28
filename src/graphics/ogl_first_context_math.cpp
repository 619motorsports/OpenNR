#include "ogl_first_context.h"
#include "../core/random_sampling.h"
#include "../core/x87_vector_normalize.h"

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)

namespace nr::graphics {
namespace renderer_random = nr2003::core::random_sampling;
namespace {
constexpr float vector_threshold_100673bc = 0x1.79ca1p-67f;
constexpr float vector_one_100653d0 = 1.0f;
}

// rend_ogl.dll 10057E50..10057EB4.
void __cdecl normalize_ogl_vector_10057e50(float* values) {
    nr2003::core::normalize_vector_x87(values, vector_threshold_100673bc, vector_one_100653d0);
}

// rend_ogl.dll 10059400
std::uint32_t __cdecl next_ogl_random_10059400(std::uint32_t index) {
    return renderer_random::next(ogl_random_seeds_1017a970, index);
}

// rend_ogl.dll 10059440
double __cdecl uniform_ogl_random_10059440(std::uint32_t index) {
    return renderer_random::uniform(ogl_random_seeds_1017a970, index);
}

// rend_ogl.dll 10059470: return the extended result in ST(0).
long double __cdecl normal_ogl_random_10059470(std::uint32_t index) {
    return renderer_random::normal(ogl_random_seeds_1017a970, index);
}

// rend_ogl.dll 10059614, 39 bytes. Input is ST0, output is EDX:EAX.
__declspec(naked) std::int64_t __cdecl truncate_ogl_x87_10059614() {
    __asm {
        PUSH EBP
        MOV EBP, ESP
        ADD ESP, -12
        FSTCW WORD PTR [EBP - 2]
        WAIT
        MOV AX, WORD PTR [EBP - 2]
        OR AH, 0Ch
        MOV WORD PTR [EBP - 4], AX
        FLDCW WORD PTR [EBP - 4]
        FISTP QWORD PTR [EBP - 12]
        FLDCW WORD PTR [EBP - 2]
        MOV EAX, DWORD PTR [EBP - 12]
        MOV EDX, DWORD PTR [EBP - 8]
        LEAVE
        RET
    }
}

// 10013795..100137B5. Keep the multiply and conversion in x87 precision.
void fill_ogl_noise_pixels(std::uint8_t* pixels) {
    for (std::uint32_t i = 0; i != 0x10000; ++i) {
        const auto value = normal_ogl_random_10059470(0) * ogl_initial_math_10065e48;
        std::uint32_t low, high;
        __asm__ volatile("call *%2" : "=&a"(low), "=&d"(high)
                         : "r"(&truncate_ogl_x87_10059614), "t"(value) : "ecx", "cc", "memory", "st");
        static_cast<volatile std::uint8_t*>(pixels)[i] = static_cast<std::uint8_t>(low);
    }
}
}
