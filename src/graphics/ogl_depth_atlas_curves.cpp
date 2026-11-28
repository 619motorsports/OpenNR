#include "ogl_depth_atlas.h"

namespace nr::graphics {

alignas(4) const std::uint8_t ogl_depth_atlas_view_10066620[] = {0x77, 0xbe, 0x7f, 0x3f};
alignas(8) const std::uint8_t ogl_depth_atlas_view_10066050[] = {0xfc, 0xa9, 0xf1, 0xd2, 0x4d, 0x62, 0x50, 0x3f};
alignas(4) const std::uint8_t ogl_depth_atlas_view_100670f4[] = {0x52, 0xb8, 0x7e, 0x3f};
alignas(4) const std::uint8_t ogl_depth_atlas_view_100670f8[] = {0xa4, 0x70, 0x7d, 0x3f};

// Raw float words keep the native bits in both C++ and x87 code.
alignas(4) const std::uint8_t ogl_depth_atlas_view_100656bc[4] = {0, 0, 0xc8, 0x42};
alignas(8) const std::uint8_t ogl_depth_atlas_view_10066058[8] = {0xf1, 0x68, 0xe3, 0x88, 0xb5, 0xf8, 0xe4, 0x3e};
alignas(4) const std::uint8_t ogl_depth_atlas_view_10066e6c[4] = {0, 0, 0, 0xbf};
alignas(4) const std::uint8_t ogl_depth_atlas_view_10067100[4] = {0xc3, 0xf5, 0xa8, 0x3e};
alignas(4) const std::uint8_t ogl_depth_atlas_view_10067104[4] = {0, 0, 0x78, 0x42};
alignas(8) const std::uint8_t ogl_depth_atlas_view_10067108[8] = {0x9a, 0x99, 0x99, 0x99, 0x99, 0x99, 0xb9, 0x3f};
alignas(8) const std::uint8_t ogl_depth_atlas_view_10067110[8] = {0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0xd6, 0x3f};
alignas(4) const std::uint8_t ogl_depth_atlas_view_10067118[4] = {0xf1, 0x40, 0xae, 0x3f};
alignas(4) const std::uint8_t ogl_depth_atlas_view_100671ac[4] = {0, 0, 0xa0, 0x40};

// Clipped curve sampling.
// rend_ogl.dll 100439b0, 1245 bytes. Keep extended phases through each branch.
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __fastcall sample_ogl_clipped_curve_100439b0(
    void* object, void*, std::uint32_t, volatile std::uint32_t step_word,
    void* volatile vertices, void* volatile parameters) {
    std::uint16_t status;
    volatile std::uint32_t* points = nullptr;
    volatile std::uint32_t* first = nullptr;
    volatile std::uint32_t* times = nullptr;
    std::uint32_t samples = 0, word = 0;
    __asm {
        mov ecx, object
        fld dword ptr ogl_image_zero_10065820
        fld dword ptr [ecx + 0289h]
        fcomp dword ptr ogl_timing_seconds_100661b4
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x0500) == 0x0100 || (status & 0x0500) == 0x0400) {
        points = static_cast<volatile std::uint32_t*>(vertices);
        first = points;
        samples = 1;
        points[0] = ogl_frame_field<std::uint32_t>(object, 0xA4);
        points[1] = ogl_frame_field<std::uint32_t>(object, 0xA8);
        points[2] = ogl_frame_field<std::uint32_t>(object, 0xAC);
        times = static_cast<volatile std::uint32_t*>(parameters);
        points[3] = ogl_frame_field<std::uint32_t>(object, 0xB0);
        times[0] = 0;
        goto next_phase;
    }
    __asm {
        mov ecx, object
        fld dword ptr [ecx + 0289h]
        fld dword ptr ogl_image_zero_10065820
        fcomp st(1)
        fnstsw ax
        mov status, ax
    }
    while ((status & 0x0500) == 0x0100 || (status & 0x0500) == 0x0400) {
        __asm {
            fxch st(1)
            fadd dword ptr step_word
            fxch st(1)
            fld st(1)
            fcomp st(1)
            fnstsw ax
            mov status, ax
        }
    }
    __asm {
        fstp st(0)
        fld dword ptr step_word
        fsubr st, st(1)
    }
    points = static_cast<volatile std::uint32_t*>(vertices);
    first = points;
    __asm {
        fcom dword ptr ogl_timing_seconds_100661b4
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x0500) == 0x0100 || (status & 0x0500) == 0x0400) {
        for (unsigned i=0;i!=4;++i)
            points[i] = ogl_frame_field<std::uint32_t>(object, 0xA4 + i*4);
    } else {
    __asm {
        mov ecx, object
        mov edx, points
        fld st(0)
        fmul dword ptr [ecx + 054h]
        fadd dword ptr [ecx + 058h]
        fmul st, st(1)
        fadd dword ptr [ecx + 05Ch]
        fmul st, st(1)
        fadd dword ptr [ecx + 060h]
        fmul st, st(1)
        fadd dword ptr [ecx + 064h]
        fstp dword ptr [edx + 0]
        fld st(0)
        fmul dword ptr [ecx + 068h]
        fadd dword ptr [ecx + 06Ch]
        fmul st, st(1)
        fadd dword ptr [ecx + 070h]
        fmul st, st(1)
        fadd dword ptr [ecx + 074h]
        fmul st, st(1)
        fadd dword ptr [ecx + 078h]
        fstp dword ptr [edx + 4]
        fld st(0)
        fmul dword ptr [ecx + 07Ch]
        fadd dword ptr [ecx + 080h]
        fmul st, st(1)
        fadd dword ptr [ecx + 084h]
        fmul st, st(1)
        fadd dword ptr [ecx + 088h]
        fmul st, st(1)
        fadd dword ptr [ecx + 08Ch]
        fstp dword ptr [edx + 8]
        fld st(0)
        fmul dword ptr [ecx + 090h]
        fadd dword ptr [ecx + 094h]
        fmul st, st(1)
        fadd dword ptr [ecx + 098h]
        fmul st, st(1)
        fadd dword ptr [ecx + 09Ch]
        fmul st, st(1)
        fadd dword ptr [ecx + 0A0h]
        fstp dword ptr [edx + 12]
    }

    }
    times = static_cast<volatile std::uint32_t*>(parameters);
    word = ogl_frame_field<std::uint32_t>(object, 0x289);
    __asm {
        fld st(1)
        fcomp dword ptr ogl_depth_atlas_view_100670f4
    }
    times[0] = word;
    points += 8;
    times += 2;
    __asm { fnstsw ax
            mov status, ax }
    if ((status & 0x4100) == 0) {
        times[0] = 0x3F800000;
        for (unsigned i=0;i!=4;++i)
            points[i] = ogl_frame_field<std::uint32_t>(object, 0xB4 + i*4);
    } else {
    __asm {
        mov ecx, object
        mov edx, points
        fld st(1)
        fmul dword ptr [ecx + 054h]
        fadd dword ptr [ecx + 058h]
        fmul st, st(2)
        fadd dword ptr [ecx + 05Ch]
        fmul st, st(2)
        fadd dword ptr [ecx + 060h]
        fmul st, st(2)
        fadd dword ptr [ecx + 064h]
        fstp dword ptr [edx + 0]
        fld st(1)
        fmul dword ptr [ecx + 068h]
        fadd dword ptr [ecx + 06Ch]
        fmul st, st(2)
        fadd dword ptr [ecx + 070h]
        fmul st, st(2)
        fadd dword ptr [ecx + 074h]
        fmul st, st(2)
        fadd dword ptr [ecx + 078h]
        fstp dword ptr [edx + 4]
        fld st(1)
        fmul dword ptr [ecx + 07Ch]
        fadd dword ptr [ecx + 080h]
        fmul st, st(2)
        fadd dword ptr [ecx + 084h]
        fmul st, st(2)
        fadd dword ptr [ecx + 088h]
        fmul st, st(2)
        fadd dword ptr [ecx + 08Ch]
        fstp dword ptr [edx + 8]
        fld st(1)
        fmul dword ptr [ecx + 090h]
        fadd dword ptr [ecx + 094h]
        fmul st, st(2)
        fadd dword ptr [ecx + 098h]
        fmul st, st(2)
        fadd dword ptr [ecx + 09Ch]
        fmul st, st(2)
        fadd dword ptr [ecx + 0A0h]
        fstp dword ptr [edx + 12]
    }

        __asm { mov edx, times
                fld st(1)
                fstp dword ptr [edx] }
    }
    __asm {
        mov ecx, object
        fld dword ptr [ecx + 0289h]
        fsub st, st(1)
        fld st(2)
        fsub st, st(2)
        fdivp st(1), st
        fstp st(1)
    }
    samples = 2;
    __asm {
        mov ecx, object
        mov edx, points
        mov esi, first
        fld dword ptr [edx + 0]
        fsub dword ptr [esi + 0]
        fmul st, st(1)
        fadd dword ptr [esi + 0]
        fstp dword ptr [esi + 0]
        fld dword ptr [edx + 4]
        fsub dword ptr [esi + 4]
        fmul st, st(1)
        fadd dword ptr [esi + 4]
        fstp dword ptr [esi + 4]
        fld dword ptr [edx + 8]
        fsub dword ptr [esi + 8]
        fmul st, st(1)
        fadd dword ptr [esi + 8]
        fstp dword ptr [esi + 8]
        fld dword ptr [edx + 12]
        fsub dword ptr [esi + 12]
        fmul st, st(1)
        fadd dword ptr [esi + 12]
        fstp dword ptr [esi + 12]
    }

    __asm {
        fstp st(0)
        mov ecx, object
        fcom dword ptr [ecx + 028Dh]
        fnstsw ax
        mov status, ax
    }
    if (status & 0x0100) goto next_phase;
    __asm {
        mov ecx, object
        fld dword ptr [ecx + 028Dh]
        fcomp dword ptr ogl_depth_atlas_view_10066620
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x0500) == 0x0100 || (status & 0x0500) == 0x0400) {
        __asm {
            mov ecx, object
            fld dword ptr [ecx + 028Dh]
            fsub dword ptr [ecx + 0289h]
            fxch st(1)
            fsub dword ptr [ecx + 0289h]
        }
        word = ogl_frame_field<std::uint32_t>(object, 0x28d);
        __asm fdivp st(1), st
        times[0] = word;
    __asm {
        mov ecx, object
        mov edx, points
        mov esi, first
        fld dword ptr [edx + 0]
        fsub dword ptr [esi + 0]
        fmul st, st(1)
        fadd dword ptr [esi + 0]
        fstp dword ptr [edx + 0]
        fld dword ptr [edx + 4]
        fsub dword ptr [esi + 4]
        fmul st, st(1)
        fadd dword ptr [esi + 4]
        fstp dword ptr [edx + 4]
        fld dword ptr [edx + 8]
        fsub dword ptr [esi + 8]
        fmul st, st(1)
        fadd dword ptr [esi + 8]
        fstp dword ptr [edx + 8]
        fld dword ptr [edx + 12]
        fsub dword ptr [esi + 12]
        fmul st, st(1)
        fadd dword ptr [esi + 12]
        fstp dword ptr [edx + 12]
    }

    }
    __asm fstp st(0)
    return 2;

next_phase:
    __asm {
        fadd dword ptr step_word
        mov ecx, object
        fld dword ptr [ecx + 028Dh]
        fsub qword ptr ogl_depth_atlas_view_10066050
        fld st(1)
    }
    points += 8;
    times += 2;
    __asm {
        fcomp st(1)
        fnstsw ax
        mov status, ax
    }
    while ((status & 0x0500) == 0x0100 || (status & 0x0500) == 0x0400) {
        ++samples;
    __asm {
        mov ecx, object
        mov edx, points
        fld st(1)
        fmul dword ptr [ecx + 054h]
        fadd dword ptr [ecx + 058h]
        fmul st, st(2)
        fadd dword ptr [ecx + 05Ch]
        fmul st, st(2)
        fadd dword ptr [ecx + 060h]
        fmul st, st(2)
        fadd dword ptr [ecx + 064h]
        fstp dword ptr [edx + 0]
        fld st(1)
        fmul dword ptr [ecx + 068h]
        fadd dword ptr [ecx + 06Ch]
        fmul st, st(2)
        fadd dword ptr [ecx + 070h]
        fmul st, st(2)
        fadd dword ptr [ecx + 074h]
        fmul st, st(2)
        fadd dword ptr [ecx + 078h]
        fstp dword ptr [edx + 4]
        fld st(1)
        fmul dword ptr [ecx + 07Ch]
        fadd dword ptr [ecx + 080h]
        fmul st, st(2)
        fadd dword ptr [ecx + 084h]
        fmul st, st(2)
        fadd dword ptr [ecx + 088h]
        fmul st, st(2)
        fadd dword ptr [ecx + 08Ch]
        fstp dword ptr [edx + 8]
        fld st(1)
        fmul dword ptr [ecx + 090h]
        fadd dword ptr [ecx + 094h]
        fmul st, st(2)
        fadd dword ptr [ecx + 098h]
        fmul st, st(2)
        fadd dword ptr [ecx + 09Ch]
        fmul st, st(2)
        fadd dword ptr [ecx + 0A0h]
        fstp dword ptr [edx + 12]
    }

        __asm {
            mov edx, times
            fld st(1)
            fstp dword ptr [edx]
            fxch st(1)
            fadd dword ptr step_word
            fxch st(1)
            fld st(1)
            fcomp st(1)
            fnstsw ax
            mov status, ax
        }
        points += 8;
        times += 2;
    }
    __asm {
        fstp st(0)
        fcom dword ptr ogl_depth_atlas_view_100670f8
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100) == 0) {
        __asm fstp st(0)
        points[0] = ogl_frame_field<std::uint32_t>(object, 0xB4);
        word = ogl_frame_field<std::uint32_t>(object, 0xB8);
        __asm fld dword ptr ogl_upload_one_100653d0
        points[1] = word;
        word = ogl_frame_field<std::uint32_t>(object, 0xBC);
        { const auto fourth = ogl_frame_field<std::uint32_t>(object, 0xC0);
          points[2] = word;
          points[3] = fourth; }
    } else {
    __asm {
        mov ecx, object
        mov edx, points
        fld st(0)
        fmul dword ptr [ecx + 054h]
        fadd dword ptr [ecx + 058h]
        fmul st, st(1)
        fadd dword ptr [ecx + 05Ch]
        fmul st, st(1)
        fadd dword ptr [ecx + 060h]
        fmul st, st(1)
        fadd dword ptr [ecx + 064h]
        fstp dword ptr [edx + 0]
        fld st(0)
        fmul dword ptr [ecx + 068h]
        fadd dword ptr [ecx + 06Ch]
        fmul st, st(1)
        fadd dword ptr [ecx + 070h]
        fmul st, st(1)
        fadd dword ptr [ecx + 074h]
        fmul st, st(1)
        fadd dword ptr [ecx + 078h]
        fstp dword ptr [edx + 4]
        fld st(0)
        fmul dword ptr [ecx + 07Ch]
        fadd dword ptr [ecx + 080h]
        fmul st, st(1)
        fadd dword ptr [ecx + 084h]
        fmul st, st(1)
        fadd dword ptr [ecx + 088h]
        fmul st, st(1)
        fadd dword ptr [ecx + 08Ch]
        fstp dword ptr [edx + 8]
        fld st(0)
        fmul dword ptr [ecx + 090h]
        fadd dword ptr [ecx + 094h]
        fmul st, st(1)
        fadd dword ptr [ecx + 098h]
        fmul st, st(1)
        fadd dword ptr [ecx + 09Ch]
        fmul st, st(1)
        fadd dword ptr [ecx + 0A0h]
        fstp dword ptr [edx + 12]
    }

    }
    __asm {
        mov ecx, object
        fld dword ptr [ecx + 028Dh]
        fcomp dword ptr ogl_depth_atlas_view_10066620
    }
    word = ogl_frame_field<std::uint32_t>(object, 0x28d);
    ++samples;
    times[0] = word;
    __asm { fnstsw ax
            mov status, ax }
    if ((status & 0x0500) == 0x0100 || (status & 0x0500) == 0x0400) {
        __asm {
            fld dword ptr step_word
            fsubr st, st(1)
            mov ecx, object
            fld dword ptr [ecx + 028Dh]
            fsub st, st(1)
            fxch st(2)
            fsub st, st(1)
            fdivp st(2), st
            fstp st(0)
        }
    __asm {
        mov ecx, object
        mov edx, points
        fld dword ptr [edx + 0]
        fsub dword ptr [edx - 32]
        fmul st, st(1)
        fadd dword ptr [edx - 32]
        fstp dword ptr [edx + 0]
        fld dword ptr [edx + 4]
        fsub dword ptr [edx - 28]
        fmul st, st(1)
        fadd dword ptr [edx - 28]
        fstp dword ptr [edx + 4]
        fld dword ptr [edx + 8]
        fsub dword ptr [edx - 24]
        fmul st, st(1)
        fadd dword ptr [edx - 24]
        fstp dword ptr [edx + 8]
        fld dword ptr [edx + 12]
        fsub dword ptr [edx - 20]
        fmul st, st(1)
        fadd dword ptr [edx - 20]
        fstp dword ptr [edx + 12]
    }

    }
    __asm fstp st(0)
    return samples;
}
#pragma optimize("", on)

// rend_ogl.dll 100446a0, 1245 bytes. Keep extended phases through each branch.
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __fastcall sample_ogl_clipped_curve_100446a0(
    void* object, void*, std::uint32_t, volatile std::uint32_t step_word,
    void* volatile vertices, void* volatile parameters) {
    std::uint16_t status;
    volatile std::uint32_t* points = nullptr;
    volatile std::uint32_t* first = nullptr;
    volatile std::uint32_t* times = nullptr;
    std::uint32_t samples = 0, word = 0;
    __asm {
        mov ecx, object
        fld dword ptr ogl_image_zero_10065820
        fld dword ptr [ecx + 025Bh]
        fcomp dword ptr ogl_timing_seconds_100661b4
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x0500) == 0x0100 || (status & 0x0500) == 0x0400) {
        points = static_cast<volatile std::uint32_t*>(vertices);
        first = points;
        samples = 1;
        points[0] = ogl_frame_field<std::uint32_t>(object, 0xA4);
        points[1] = ogl_frame_field<std::uint32_t>(object, 0xA8);
        points[2] = ogl_frame_field<std::uint32_t>(object, 0xAC);
        times = static_cast<volatile std::uint32_t*>(parameters);
        points[3] = ogl_frame_field<std::uint32_t>(object, 0xB0);
        times[0] = 0;
        goto next_phase;
    }
    __asm {
        mov ecx, object
        fld dword ptr [ecx + 025Bh]
        fld dword ptr ogl_image_zero_10065820
        fcomp st(1)
        fnstsw ax
        mov status, ax
    }
    while ((status & 0x0500) == 0x0100 || (status & 0x0500) == 0x0400) {
        __asm {
            fxch st(1)
            fadd dword ptr step_word
            fxch st(1)
            fld st(1)
            fcomp st(1)
            fnstsw ax
            mov status, ax
        }
    }
    __asm {
        fstp st(0)
        fld dword ptr step_word
        fsubr st, st(1)
    }
    points = static_cast<volatile std::uint32_t*>(vertices);
    first = points;
    __asm {
        fcom dword ptr ogl_timing_seconds_100661b4
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x0500) == 0x0100 || (status & 0x0500) == 0x0400) {
        for (unsigned i=0;i!=4;++i)
            points[i] = ogl_frame_field<std::uint32_t>(object, 0xA4 + i*4);
    } else {
    __asm {
        mov ecx, object
        mov edx, points
        fld st(0)
        fmul dword ptr [ecx + 054h]
        fadd dword ptr [ecx + 058h]
        fmul st, st(1)
        fadd dword ptr [ecx + 05Ch]
        fmul st, st(1)
        fadd dword ptr [ecx + 060h]
        fmul st, st(1)
        fadd dword ptr [ecx + 064h]
        fstp dword ptr [edx + 0]
        fld st(0)
        fmul dword ptr [ecx + 068h]
        fadd dword ptr [ecx + 06Ch]
        fmul st, st(1)
        fadd dword ptr [ecx + 070h]
        fmul st, st(1)
        fadd dword ptr [ecx + 074h]
        fmul st, st(1)
        fadd dword ptr [ecx + 078h]
        fstp dword ptr [edx + 4]
        fld st(0)
        fmul dword ptr [ecx + 07Ch]
        fadd dword ptr [ecx + 080h]
        fmul st, st(1)
        fadd dword ptr [ecx + 084h]
        fmul st, st(1)
        fadd dword ptr [ecx + 088h]
        fmul st, st(1)
        fadd dword ptr [ecx + 08Ch]
        fstp dword ptr [edx + 8]
        fld st(0)
        fmul dword ptr [ecx + 090h]
        fadd dword ptr [ecx + 094h]
        fmul st, st(1)
        fadd dword ptr [ecx + 098h]
        fmul st, st(1)
        fadd dword ptr [ecx + 09Ch]
        fmul st, st(1)
        fadd dword ptr [ecx + 0A0h]
        fstp dword ptr [edx + 12]
    }

    }
    times = static_cast<volatile std::uint32_t*>(parameters);
    word = ogl_frame_field<std::uint32_t>(object, 0x25b);
    __asm {
        fld st(1)
        fcomp dword ptr ogl_depth_atlas_view_100670f4
    }
    times[0] = word;
    points += 8;
    times += 2;
    __asm { fnstsw ax
            mov status, ax }
    if ((status & 0x4100) == 0) {
        times[0] = 0x3F800000;
        for (unsigned i=0;i!=4;++i)
            points[i] = ogl_frame_field<std::uint32_t>(object, 0xB4 + i*4);
    } else {
    __asm {
        mov ecx, object
        mov edx, points
        fld st(1)
        fmul dword ptr [ecx + 054h]
        fadd dword ptr [ecx + 058h]
        fmul st, st(2)
        fadd dword ptr [ecx + 05Ch]
        fmul st, st(2)
        fadd dword ptr [ecx + 060h]
        fmul st, st(2)
        fadd dword ptr [ecx + 064h]
        fstp dword ptr [edx + 0]
        fld st(1)
        fmul dword ptr [ecx + 068h]
        fadd dword ptr [ecx + 06Ch]
        fmul st, st(2)
        fadd dword ptr [ecx + 070h]
        fmul st, st(2)
        fadd dword ptr [ecx + 074h]
        fmul st, st(2)
        fadd dword ptr [ecx + 078h]
        fstp dword ptr [edx + 4]
        fld st(1)
        fmul dword ptr [ecx + 07Ch]
        fadd dword ptr [ecx + 080h]
        fmul st, st(2)
        fadd dword ptr [ecx + 084h]
        fmul st, st(2)
        fadd dword ptr [ecx + 088h]
        fmul st, st(2)
        fadd dword ptr [ecx + 08Ch]
        fstp dword ptr [edx + 8]
        fld st(1)
        fmul dword ptr [ecx + 090h]
        fadd dword ptr [ecx + 094h]
        fmul st, st(2)
        fadd dword ptr [ecx + 098h]
        fmul st, st(2)
        fadd dword ptr [ecx + 09Ch]
        fmul st, st(2)
        fadd dword ptr [ecx + 0A0h]
        fstp dword ptr [edx + 12]
    }

        __asm { mov edx, times
                fld st(1)
                fstp dword ptr [edx] }
    }
    __asm {
        mov ecx, object
        fld dword ptr [ecx + 025Bh]
        fsub st, st(1)
        fld st(2)
        fsub st, st(2)
        fdivp st(1), st
        fstp st(1)
    }
    samples = 2;
    __asm {
        mov ecx, object
        mov edx, points
        mov esi, first
        fld dword ptr [edx + 0]
        fsub dword ptr [esi + 0]
        fmul st, st(1)
        fadd dword ptr [esi + 0]
        fstp dword ptr [esi + 0]
        fld dword ptr [edx + 4]
        fsub dword ptr [esi + 4]
        fmul st, st(1)
        fadd dword ptr [esi + 4]
        fstp dword ptr [esi + 4]
        fld dword ptr [edx + 8]
        fsub dword ptr [esi + 8]
        fmul st, st(1)
        fadd dword ptr [esi + 8]
        fstp dword ptr [esi + 8]
        fld dword ptr [edx + 12]
        fsub dword ptr [esi + 12]
        fmul st, st(1)
        fadd dword ptr [esi + 12]
        fstp dword ptr [esi + 12]
    }

    __asm {
        fstp st(0)
        mov ecx, object
        fcom dword ptr [ecx + 025Fh]
        fnstsw ax
        mov status, ax
    }
    if (status & 0x0100) goto next_phase;
    __asm {
        mov ecx, object
        fld dword ptr [ecx + 025Fh]
        fcomp dword ptr ogl_depth_atlas_view_10066620
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x0500) == 0x0100 || (status & 0x0500) == 0x0400) {
        __asm {
            mov ecx, object
            fld dword ptr [ecx + 025Fh]
            fsub dword ptr [ecx + 025Bh]
            fxch st(1)
            fsub dword ptr [ecx + 025Bh]
        }
        word = ogl_frame_field<std::uint32_t>(object, 0x25f);
        __asm fdivp st(1), st
        times[0] = word;
    __asm {
        mov ecx, object
        mov edx, points
        mov esi, first
        fld dword ptr [edx + 0]
        fsub dword ptr [esi + 0]
        fmul st, st(1)
        fadd dword ptr [esi + 0]
        fstp dword ptr [edx + 0]
        fld dword ptr [edx + 4]
        fsub dword ptr [esi + 4]
        fmul st, st(1)
        fadd dword ptr [esi + 4]
        fstp dword ptr [edx + 4]
        fld dword ptr [edx + 8]
        fsub dword ptr [esi + 8]
        fmul st, st(1)
        fadd dword ptr [esi + 8]
        fstp dword ptr [edx + 8]
        fld dword ptr [edx + 12]
        fsub dword ptr [esi + 12]
        fmul st, st(1)
        fadd dword ptr [esi + 12]
        fstp dword ptr [edx + 12]
    }

    }
    __asm fstp st(0)
    return 2;

next_phase:
    __asm {
        fadd dword ptr step_word
        mov ecx, object
        fld dword ptr [ecx + 025Fh]
        fsub qword ptr ogl_depth_atlas_view_10066050
        fld st(1)
    }
    points += 8;
    times += 2;
    __asm {
        fcomp st(1)
        fnstsw ax
        mov status, ax
    }
    while ((status & 0x0500) == 0x0100 || (status & 0x0500) == 0x0400) {
        ++samples;
    __asm {
        mov ecx, object
        mov edx, points
        fld st(1)
        fmul dword ptr [ecx + 054h]
        fadd dword ptr [ecx + 058h]
        fmul st, st(2)
        fadd dword ptr [ecx + 05Ch]
        fmul st, st(2)
        fadd dword ptr [ecx + 060h]
        fmul st, st(2)
        fadd dword ptr [ecx + 064h]
        fstp dword ptr [edx + 0]
        fld st(1)
        fmul dword ptr [ecx + 068h]
        fadd dword ptr [ecx + 06Ch]
        fmul st, st(2)
        fadd dword ptr [ecx + 070h]
        fmul st, st(2)
        fadd dword ptr [ecx + 074h]
        fmul st, st(2)
        fadd dword ptr [ecx + 078h]
        fstp dword ptr [edx + 4]
        fld st(1)
        fmul dword ptr [ecx + 07Ch]
        fadd dword ptr [ecx + 080h]
        fmul st, st(2)
        fadd dword ptr [ecx + 084h]
        fmul st, st(2)
        fadd dword ptr [ecx + 088h]
        fmul st, st(2)
        fadd dword ptr [ecx + 08Ch]
        fstp dword ptr [edx + 8]
        fld st(1)
        fmul dword ptr [ecx + 090h]
        fadd dword ptr [ecx + 094h]
        fmul st, st(2)
        fadd dword ptr [ecx + 098h]
        fmul st, st(2)
        fadd dword ptr [ecx + 09Ch]
        fmul st, st(2)
        fadd dword ptr [ecx + 0A0h]
        fstp dword ptr [edx + 12]
    }

        __asm {
            mov edx, times
            fld st(1)
            fstp dword ptr [edx]
            fxch st(1)
            fadd dword ptr step_word
            fxch st(1)
            fld st(1)
            fcomp st(1)
            fnstsw ax
            mov status, ax
        }
        points += 8;
        times += 2;
    }
    __asm {
        fstp st(0)
        fcom dword ptr ogl_depth_atlas_view_100670f8
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100) == 0) {
        __asm fstp st(0)
        points[0] = ogl_frame_field<std::uint32_t>(object, 0xB4);
        word = ogl_frame_field<std::uint32_t>(object, 0xB8);
        __asm fld dword ptr ogl_upload_one_100653d0
        points[1] = word;
        word = ogl_frame_field<std::uint32_t>(object, 0xBC);
        { const auto fourth = ogl_frame_field<std::uint32_t>(object, 0xC0);
          points[2] = word;
          points[3] = fourth; }
    } else {
    __asm {
        mov ecx, object
        mov edx, points
        fld st(0)
        fmul dword ptr [ecx + 054h]
        fadd dword ptr [ecx + 058h]
        fmul st, st(1)
        fadd dword ptr [ecx + 05Ch]
        fmul st, st(1)
        fadd dword ptr [ecx + 060h]
        fmul st, st(1)
        fadd dword ptr [ecx + 064h]
        fstp dword ptr [edx + 0]
        fld st(0)
        fmul dword ptr [ecx + 068h]
        fadd dword ptr [ecx + 06Ch]
        fmul st, st(1)
        fadd dword ptr [ecx + 070h]
        fmul st, st(1)
        fadd dword ptr [ecx + 074h]
        fmul st, st(1)
        fadd dword ptr [ecx + 078h]
        fstp dword ptr [edx + 4]
        fld st(0)
        fmul dword ptr [ecx + 07Ch]
        fadd dword ptr [ecx + 080h]
        fmul st, st(1)
        fadd dword ptr [ecx + 084h]
        fmul st, st(1)
        fadd dword ptr [ecx + 088h]
        fmul st, st(1)
        fadd dword ptr [ecx + 08Ch]
        fstp dword ptr [edx + 8]
        fld st(0)
        fmul dword ptr [ecx + 090h]
        fadd dword ptr [ecx + 094h]
        fmul st, st(1)
        fadd dword ptr [ecx + 098h]
        fmul st, st(1)
        fadd dword ptr [ecx + 09Ch]
        fmul st, st(1)
        fadd dword ptr [ecx + 0A0h]
        fstp dword ptr [edx + 12]
    }

    }
    __asm {
        mov ecx, object
        fld dword ptr [ecx + 025Fh]
        fcomp dword ptr ogl_depth_atlas_view_10066620
    }
    word = ogl_frame_field<std::uint32_t>(object, 0x25f);
    ++samples;
    times[0] = word;
    __asm { fnstsw ax
            mov status, ax }
    if ((status & 0x0500) == 0x0100 || (status & 0x0500) == 0x0400) {
        __asm {
            fld dword ptr step_word
            fsubr st, st(1)
            mov ecx, object
            fld dword ptr [ecx + 025Fh]
            fsub st, st(1)
            fxch st(2)
            fsub st, st(1)
            fdivp st(2), st
            fstp st(0)
        }
    __asm {
        mov ecx, object
        mov edx, points
        fld dword ptr [edx + 0]
        fsub dword ptr [edx - 32]
        fmul st, st(1)
        fadd dword ptr [edx - 32]
        fstp dword ptr [edx + 0]
        fld dword ptr [edx + 4]
        fsub dword ptr [edx - 28]
        fmul st, st(1)
        fadd dword ptr [edx - 28]
        fstp dword ptr [edx + 4]
        fld dword ptr [edx + 8]
        fsub dword ptr [edx - 24]
        fmul st, st(1)
        fadd dword ptr [edx - 24]
        fstp dword ptr [edx + 8]
        fld dword ptr [edx + 12]
        fsub dword ptr [edx - 20]
        fmul st, st(1)
        fadd dword ptr [edx - 20]
        fstp dword ptr [edx + 12]
    }

    }
    __asm fstp st(0)
    return samples;
}
#pragma optimize("", on)
}
