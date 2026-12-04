#include "ogl_noise_overlay.h"
#include "ogl_noise_overlay_internal.h"
#include <Windows.h>
#include <GL/gl.h>

#if defined(NR2003_OGL_NOISE_FINISH_ONLY)
#if !defined(__clang__) || !defined(__i386__)
#error The noise coordinate helper requires Clang i386 strict80.
#endif
#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

// Win32 stack words bind directly to the real GL import in COFF.
extern "C" __declspec(dllimport) void __stdcall ogl_noise_texcoord_words(
    std::uint32_t, std::uint32_t);

namespace nr::graphics {
namespace {
using Word = std::uint32_t;
using TextureCoordinate = void (APIENTRY*)(Word, Word);
using Vertex = void (APIENTRY*)(Word, Word);

__forceinline long double noise_float(Word word) {
    return static_cast<long double>(__builtin_bit_cast(float, word));
}

__forceinline Word noise_word(long double value) {
    return __builtin_bit_cast(Word, static_cast<float>(value));
}
}

// rend_ogl.dll 10013662..10013747. Public homes remain outside the 24-byte packet.
__declspec(noinline) void finish_noise_overlay(
    volatile OglNoisePacket* packet, volatile std::uint32_t* arguments) {
    auto* const q = packet->words;
    const Word cosine = q[3];
    const Word sine = q[2];
    q[4] = cosine;
    const long double first_second = noise_float(q[4]) + noise_float(q[0]);
    TextureCoordinate const volatile coordinate = &ogl_noise_texcoord_words;
    q[5] = sine;
    Word second = noise_word(first_second);
    Word first = noise_word(noise_float(q[1]) - noise_float(q[5]));
    coordinate(first, second);

    const Word y = arguments[1];
    const Word height = arguments[3];
    const Word x = arguments[0];
    Vertex const volatile vertex = reinterpret_cast<Vertex>(&glVertex2i);
    const Word bottom = y + height;
    vertex(x, bottom);

    const auto* const span = reinterpret_cast<const volatile float*>(&ogl_noise_span_10065e38);
    arguments[1] = noise_word(noise_float(q[2]) * *span);
    const long double rotated_x = noise_float(q[3]) * *span;
    arguments[3] = noise_word(rotated_x + noise_float(q[1]));
    const long double shifted_y = noise_float(arguments[1]) + noise_float(q[4]);
    second = noise_word(shifted_y + noise_float(q[0]));
    first = noise_word(noise_float(arguments[3]) - noise_float(q[5]));
    coordinate(first, second);

    const Word width = arguments[2];
    const Word late_x = arguments[0];
    const Word right = late_x + width;
    arguments[2] = right;
    vertex(right, bottom);

    second = noise_word(noise_float(arguments[1]) + noise_float(q[0]));
    const Word third_first = arguments[3];
    coordinate(third_first, second);
    const Word late_right = arguments[2];
    vertex(late_right, y);

    const Word fourth_second = q[0];
    const Word fourth_first = q[1];
    coordinate(fourth_first, fourth_second);
    const Word final_x = arguments[0];
    vertex(final_x, y);
    glEnd();

    decltype(&glEnable) const volatile enable = &glEnable;
    enable(GL_SCISSOR_TEST);
    enable(GL_BLEND);
}
}

#else
#if !defined(_MSC_VER) || !defined(_M_IX86) || defined(__clang__)
#error The noise root requires the MSVC x86 cos/sin intrinsic profile.
#endif
#if !defined(NR2003_OGL_NOISE_INTRINSIC_ROOT)
#error The noise root requires its dedicated intrinsic compiler rule.
#endif
#include "ogl_first_context.h"
#include <cmath>
#include <intrin.h>

#pragma intrinsic(cos, sin, _AddressOfReturnAddress)
#pragma float_control(precise, off, push)
#pragma fp_contract(off)
#pragma runtime_checks("", off)

namespace nr::graphics {
const std::uint32_t ogl_noise_span_10065e38 = 0x3ecccccd;
const std::uint64_t ogl_noise_turn_10065e40 = 0x401921fb54441c5f;

// rend_ogl.dll 100135E0..10013751. Requires an unspilled x87 angle through both intrinsics.
__declspec(noinline) void __thiscall OglNoiseOverlayView::draw_ogl_noise_overlay_100135e0(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    volatile OglNoisePacket packet;
    auto* const arguments = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<std::uint8_t*>(_AddressOfReturnAddress()) + sizeof(void*));
    glColor4ub(255, 255, 255, 255);
    const auto texture = *reinterpret_cast<const volatile std::uint32_t*>(
        reinterpret_cast<std::uintptr_t>(this) + 0x5fu);
    glBindTexture(GL_TEXTURE_2D, texture);
    decltype(&glDisable) const volatile disable = &glDisable;
    disable(GL_SCISSOR_TEST);
    disable(GL_BLEND);

    packet.values[1] = static_cast<float>(uniform_ogl_random_10059440(0));
    packet.values[0] = static_cast<float>(uniform_ogl_random_10059440(0));
    const double angle = uniform_ogl_random_10059440(0) *
        *reinterpret_cast<const volatile double*>(&ogl_noise_turn_10065e40);
    packet.values[3] = static_cast<float>(cos(angle));
    packet.values[2] = static_cast<float>(sin(angle));
    glBegin(GL_POLYGON);
    finish_noise_overlay(&packet, arguments);
}
}
#pragma float_control(pop)
#endif
