#include "ogl_depth_atlas.h"

namespace nr::graphics {
// rend_ogl.dll 100435A0, 91 bytes. Copy each word before the next load.
__declspec(noinline) void __fastcall copy_ogl_curve_endpoints_100435a0(
    void* object, void*, void* vertices, void* parameters) {
    auto* points = static_cast<volatile std::uint32_t*>(vertices);
    auto* times = static_cast<volatile std::uint32_t*>(parameters);
    times[0] = 0;
    times[2] = 0x3F800000;
    for (unsigned i = 0; i != 4; ++i)
        points[i] = ogl_frame_field<std::uint32_t>(object, 0xA4 + i * 4);
    for (unsigned i = 0; i != 4; ++i)
        points[8 + i] = ogl_frame_field<std::uint32_t>(object, 0xB4 + i * 4);
}

// rend_ogl.dll 10043370, 271 bytes. Keep the phase in x87 through the loop.
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __fastcall sample_ogl_polynomial_curve_10043370(
    void* object, void*, std::int32_t count, volatile std::uint32_t step_word,
    void* vertices, void* volatile parameters) {
    auto* points = static_cast<volatile std::uint32_t*>(vertices);
    const auto samples = count;
    points[0] = ogl_frame_field<std::uint32_t>(object, 0xA4);
    points[1] = ogl_frame_field<std::uint32_t>(object, 0xA8);
    points[2] = ogl_frame_field<std::uint32_t>(object, 0xAC);
    const auto fourth = ogl_frame_field<std::uint32_t>(object, 0xB0);
    __asm fld dword ptr step_word
    points[3] = fourth;
    auto* times = static_cast<volatile std::uint32_t*>(parameters);
    times[0] = 0;
    points += 8;
    times += 2;
    for (std::int32_t remaining = samples; remaining > 1; --remaining) {
        __asm {
            mov ecx, object
            mov edx, points
            fld st(0)
            fmul dword ptr [ecx + 54h]
            fadd dword ptr [ecx + 58h]
            fmul st, st(1)
            fadd dword ptr [ecx + 5Ch]
            fmul st, st(1)
            fadd dword ptr [ecx + 60h]
            fmul st, st(1)
            fadd dword ptr [ecx + 64h]
            fstp dword ptr [edx]
            fld st(0)
            fmul dword ptr [ecx + 68h]
            fadd dword ptr [ecx + 6Ch]
            fmul st, st(1)
            fadd dword ptr [ecx + 70h]
            fmul st, st(1)
            fadd dword ptr [ecx + 74h]
            fmul st, st(1)
            fadd dword ptr [ecx + 78h]
            fstp dword ptr [edx + 4]
            fld st(0)
            fmul dword ptr [ecx + 7Ch]
            fadd dword ptr [ecx + 80h]
            fmul st, st(1)
            fadd dword ptr [ecx + 84h]
            fmul st, st(1)
            fadd dword ptr [ecx + 88h]
            fmul st, st(1)
            fadd dword ptr [ecx + 8Ch]
            fstp dword ptr [edx + 8]
            fld st(0)
            fmul dword ptr [ecx + 90h]
            fadd dword ptr [ecx + 94h]
            fmul st, st(1)
            fadd dword ptr [ecx + 98h]
            fmul st, st(1)
            fadd dword ptr [ecx + 9Ch]
            fmul st, st(1)
            fadd dword ptr [ecx + 0A0h]
            fstp dword ptr [edx + 0Ch]
            mov edx, times
            fst dword ptr [edx]
            fadd dword ptr step_word
        }
        points += 8;
        times += 2;
    }
    times[0] = 0x3F800000;
    __asm fstp st(0)
    for (unsigned i = 0; i != 4; ++i)
        points[i] = ogl_frame_field<std::uint32_t>(object, 0xB4 + i * 4);
    return static_cast<std::uint32_t>(samples) + 1;
}
#pragma optimize("", on)
// BEGIN CLIPPED ENDPOINT DRAFTS
// rend_ogl.dll 10043740, 362 bytes.
__declspec(noinline) void __fastcall clip_ogl_curve_endpoints_10043740(
    void* object, void*, void* volatile vertices, void* volatile parameters) {
    std::uint16_t status;
    __asm {
        mov ecx, object
        fld dword ptr [ecx + 289h]
        fcomp dword ptr ogl_timing_seconds_100661b4
        fnstsw ax
        mov status, ax
    }
    auto* points = static_cast<volatile std::uint32_t*>(vertices);
    volatile std::uint32_t* times;
    const auto lower_bits = status & 0x0500;
    if (lower_bits == 0x0100 || lower_bits == 0x0400) {
        const auto first = ogl_frame_field<std::uint32_t>(object, 0xA4);
        times = static_cast<volatile std::uint32_t*>(parameters);
        points[0] = first;
        const auto second = ogl_frame_field<std::uint32_t>(object, 0xA8);
        times[0] = 0;
        points[1] = second;
        points[2] = ogl_frame_field<std::uint32_t>(object, 0xAC);
        points[3] = ogl_frame_field<std::uint32_t>(object, 0xB0);
    } else {
        __asm {
            mov ecx, object
            fld dword ptr [ecx + 0B4h]
            fsub dword ptr [ecx + 0A4h]
        }
        times = static_cast<volatile std::uint32_t*>(parameters);
        const auto phase = ogl_frame_field<std::uint32_t>(object, 0x289);
        __asm {
            mov ecx, object
            fmul dword ptr [ecx + 289h]
        }
        times[0] = phase;
        __asm {
            mov ecx, object
            mov edx, points
            fadd dword ptr [ecx + 0A4h]
            fstp dword ptr [edx]
            fld dword ptr [ecx + 0B8h]
            fsub dword ptr [ecx + 0A8h]
            fmul dword ptr [ecx + 289h]
            fadd dword ptr [ecx + 0A8h]
            fstp dword ptr [edx + 4]
            fld dword ptr [ecx + 0BCh]
            fsub dword ptr [ecx + 0ACh]
            fmul dword ptr [ecx + 289h]
            fadd dword ptr [ecx + 0ACh]
            fstp dword ptr [edx + 8]
            fld dword ptr [ecx + 0C0h]
            fsub dword ptr [ecx + 0B0h]
            fmul dword ptr [ecx + 289h]
            fadd dword ptr [ecx + 0B0h]
            fstp dword ptr [edx + 12]
        }
    }
    __asm {
        mov ecx, object
        fld dword ptr [ecx + 28Dh]
        fcomp dword ptr ogl_depth_atlas_view_10066620
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100) == 0) {
        times[2] = 0x3F800000;
        for (unsigned i = 0; i != 4; ++i)
            points[8 + i] = ogl_frame_field<std::uint32_t>(object, 0xB4 + 4 * i);
    } else {
        __asm {
            mov ecx, object
            mov edx, points
            fld dword ptr [ecx + 0B4h]
            fsub dword ptr [ecx + 0A4h]
            fmul dword ptr [ecx + 28Dh]
            fadd dword ptr [ecx + 0A4h]
            fstp dword ptr [edx + 32]
            fld dword ptr [ecx + 0B8h]
            fsub dword ptr [ecx + 0A8h]
            fmul dword ptr [ecx + 28Dh]
            fadd dword ptr [ecx + 0A8h]
            fstp dword ptr [edx + 36]
            fld dword ptr [ecx + 0BCh]
            fsub dword ptr [ecx + 0ACh]
            fmul dword ptr [ecx + 28Dh]
            fadd dword ptr [ecx + 0ACh]
            fstp dword ptr [edx + 40]
            fld dword ptr [ecx + 0C0h]
            fsub dword ptr [ecx + 0B0h]
            fmul dword ptr [ecx + 28Dh]
            fadd dword ptr [ecx + 0B0h]
            fstp dword ptr [edx + 44]
        }
        times[2] = ogl_frame_field<std::uint32_t>(object, 0x28D);
    }
}

// rend_ogl.dll 10044430, 362 bytes.
__declspec(noinline) void __fastcall clip_ogl_curve_endpoints_10044430(
    void* object, void*, void* volatile vertices, void* volatile parameters) {
    std::uint16_t status;
    __asm {
        mov ecx, object
        fld dword ptr [ecx + 25Bh]
        fcomp dword ptr ogl_timing_seconds_100661b4
        fnstsw ax
        mov status, ax
    }
    auto* points = static_cast<volatile std::uint32_t*>(vertices);
    volatile std::uint32_t* times;
    const auto lower_bits = status & 0x0500;
    if (lower_bits == 0x0100 || lower_bits == 0x0400) {
        const auto first = ogl_frame_field<std::uint32_t>(object, 0xA4);
        times = static_cast<volatile std::uint32_t*>(parameters);
        points[0] = first;
        const auto second = ogl_frame_field<std::uint32_t>(object, 0xA8);
        times[0] = 0;
        points[1] = second;
        points[2] = ogl_frame_field<std::uint32_t>(object, 0xAC);
        points[3] = ogl_frame_field<std::uint32_t>(object, 0xB0);
    } else {
        __asm {
            mov ecx, object
            fld dword ptr [ecx + 0B4h]
            fsub dword ptr [ecx + 0A4h]
        }
        times = static_cast<volatile std::uint32_t*>(parameters);
        const auto phase = ogl_frame_field<std::uint32_t>(object, 0x25B);
        __asm {
            mov ecx, object
            fmul dword ptr [ecx + 25Bh]
        }
        times[0] = phase;
        __asm {
            mov ecx, object
            mov edx, points
            fadd dword ptr [ecx + 0A4h]
            fstp dword ptr [edx]
            fld dword ptr [ecx + 0B8h]
            fsub dword ptr [ecx + 0A8h]
            fmul dword ptr [ecx + 25Bh]
            fadd dword ptr [ecx + 0A8h]
            fstp dword ptr [edx + 4]
            fld dword ptr [ecx + 0BCh]
            fsub dword ptr [ecx + 0ACh]
            fmul dword ptr [ecx + 25Bh]
            fadd dword ptr [ecx + 0ACh]
            fstp dword ptr [edx + 8]
            fld dword ptr [ecx + 0C0h]
            fsub dword ptr [ecx + 0B0h]
            fmul dword ptr [ecx + 25Bh]
            fadd dword ptr [ecx + 0B0h]
            fstp dword ptr [edx + 12]
        }
    }
    __asm {
        mov ecx, object
        fld dword ptr [ecx + 25Fh]
        fcomp dword ptr ogl_depth_atlas_view_10066620
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100) == 0) {
        times[2] = 0x3F800000;
        for (unsigned i = 0; i != 4; ++i)
            points[8 + i] = ogl_frame_field<std::uint32_t>(object, 0xB4 + 4 * i);
    } else {
        __asm {
            mov ecx, object
            mov edx, points
            fld dword ptr [ecx + 0B4h]
            fsub dword ptr [ecx + 0A4h]
            fmul dword ptr [ecx + 25Fh]
            fadd dword ptr [ecx + 0A4h]
            fstp dword ptr [edx + 32]
            fld dword ptr [ecx + 0B8h]
            fsub dword ptr [ecx + 0A8h]
            fmul dword ptr [ecx + 25Fh]
            fadd dword ptr [ecx + 0A8h]
            fstp dword ptr [edx + 36]
            fld dword ptr [ecx + 0BCh]
            fsub dword ptr [ecx + 0ACh]
            fmul dword ptr [ecx + 25Fh]
            fadd dword ptr [ecx + 0ACh]
            fstp dword ptr [edx + 40]
            fld dword ptr [ecx + 0C0h]
            fsub dword ptr [ecx + 0B0h]
            fmul dword ptr [ecx + 25Fh]
            fadd dword ptr [ecx + 0B0h]
            fstp dword ptr [edx + 44]
        }
        times[2] = ogl_frame_field<std::uint32_t>(object, 0x25F);
    }
}
// BEGIN CLIPPED SAMPLE DRAFTS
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
