#include "ogl_gamma_control.h"
#include "ogl_first_context.h"
#include "ogl_texture_refresh.h"
#include "ogl_window_display_state.h"
#include <cmath>
#include <cstring>

namespace nr::graphics {
namespace {
using Word = std::uint32_t;
template<class T> volatile T& field(void* p, Word offset = 0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(p) + offset);
}
}

// rend_ogl.dll 1001497B, 346 bytes.
std::uint32_t __fastcall apply_ogl_gamma_1001497b(void* renderer) {
    using IsActive = std::uint32_t (__thiscall*)(void*);
    auto* vtable = field<void*>(renderer, 0);
    if ((field<IsActive>(vtable, 0x15c)(renderer) & 0xffu) == 0) return 0;
    HDC dc = GetDC(ogl_configuration_window_10079e8c);
    const float inv_gamma = static_cast<float>(
        static_cast<double>(ogl_upload_one_100653d0) / field<float>(renderer, 0x73));
    const float brightness = field<float>(renderer, 0x77);
    double gamma_multiplier = 0.0;
    std::memcpy(&gamma_multiplier, ogl_gamma_multiplier_10065f40, sizeof(gamma_multiplier));
    float gamma_divisor = 0.0f;
    std::memcpy(&gamma_divisor, &ogl_gamma_divisor_100653d4, sizeof(gamma_divisor));
    float gamma_maximum = 0.0f;
    std::memcpy(&gamma_maximum, &ogl_gamma_maximum_10065f3c, sizeof(gamma_maximum));
    std::uint16_t ramp[3][256];
    for (int i = 0; i < 256; ++i) {
        const double normalized = static_cast<double>(i) / static_cast<double>(gamma_divisor);
        const double curved = std::pow(normalized, static_cast<double>(inv_gamma));
        float scaled = static_cast<float>((curved + brightness) * gamma_multiplier);
        if (scaled < ogl_image_zero_10065820) scaled = 0.0f;
        else if (scaled > gamma_maximum) scaled = 65535.0f;
        const auto entry = static_cast<std::uint16_t>(static_cast<std::int32_t>(scaled));
        ramp[0][i] = entry;
        ramp[1][i] = entry;
        ramp[2][i] = entry;
    }
    return static_cast<std::uint32_t>(SetDeviceGammaRamp(dc, ramp));
}

// rend_ogl.dll 100157E0, four bytes. Return the float directly through ST0.
double __fastcall get_ogl_gamma_100157e0(void* renderer) {
    return field<float>(renderer, 0x73);
}

// rend_ogl.dll 100157F0, 15 bytes. Preserve the original full incoming float word.
std::uint32_t __fastcall set_ogl_gamma_100157f0(void* renderer, void*, std::uint32_t value) {
    field<Word>(renderer, 0x73) = value;
    return apply_ogl_gamma_1001497b(renderer);
}

// rend_ogl.dll 10015800, four bytes.
double __fastcall get_ogl_brightness_10015800(void* renderer) {
    return field<float>(renderer, 0x77);
}

// rend_ogl.dll 10015810, 15 bytes.
std::uint32_t __fastcall set_ogl_brightness_10015810(void* renderer, void*, std::uint32_t value) {
    field<Word>(renderer, 0x77) = value;
    return apply_ogl_gamma_1001497b(renderer);
}

// rend_ogl.dll 10059640, 25 bytes. ST1 is base; ST0 is exponent.
__declspec(naked) void __cdecl ogl_x87_power_10059640() {
    __asm {
        sub esp, 0x10
        fxch st(1)
        fstp qword ptr [esp]
        fst qword ptr [esp + 8]
        mov eax, dword ptr [esp + 0xc]
        call ogl_x87_power_kernel_10059662
        add esp, 0x10
        ret
    }
}
}
