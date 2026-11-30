#include "short_model_decode.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "session_model_geometry.h"

namespace nr2003::server {
using core::track_reset_field;
#define QUATERNION_MULTIPLY multiply_track_quaternions_005f6b60
#define QUATERNION_BUILD build_track_quaternion_005f6d10
#define QUATERNION_HALF session_half_006e944c
#else
namespace nr2003::core {
using nr::physics::track_half_006ea44c;
#define QUATERNION_MULTIPLY multiply_track_quaternions_005f7050
#define QUATERNION_BUILD build_track_quaternion_005f7200
#define QUATERNION_HALF track_half_006ea44c
#endif

// Main 005F7050 / Server 005F6B60, 252 bytes. The scalar replaces the actual third incoming word.
__declspec(noinline) std::uint32_t __cdecl QUATERNION_MULTIPLY(void*, const void*, const void*) {
    struct Capture { volatile std::uint32_t* incoming; void* output; const void* left; const void* right; } volatile saved;
    volatile std::uint32_t partial[6];
    __asm {
        lea eax, [ebp + 8]
        mov saved.incoming, eax
        mov ecx, [eax + 8]
        mov saved.right, ecx
        mov edx, [eax]
        mov saved.output, edx
        mov eax, [eax + 4]
        mov saved.left, eax
        fld dword ptr [ecx + 0ch]
        fmul dword ptr [eax + 0ch]
        fld dword ptr [eax + 8]
        fmul dword ptr [ecx + 8]
        fld dword ptr [ecx + 4]
        fmul dword ptr [eax + 4]
        faddp st(1), st(0)
        fld dword ptr [eax]
        fmul dword ptr [ecx]
        faddp st(1), st(0)
        fsubp st(1), st(0)
        mov edx, saved.incoming
        fstp dword ptr [edx + 8]
        fld dword ptr [ecx + 0ch]
        fld st(0)
        fmul dword ptr [eax]
        fstp dword ptr partial[0]
        fld st(0)
        fmul dword ptr [eax + 4]
        fstp dword ptr partial[4]
        fmul dword ptr [eax + 8]
        fstp dword ptr partial[8]
        fld dword ptr [ecx + 4]
        fmul dword ptr [eax]
        fld dword ptr [eax + 4]
        fmul dword ptr [ecx]
        fsubp st(1), st(0)
        fstp dword ptr partial[20]
        fld dword ptr [eax + 4]
        fmul dword ptr [ecx + 8]
        fld dword ptr [eax + 8]
        fmul dword ptr [ecx + 4]
        fsubp st(1), st(0)
        fstp dword ptr partial[12]
        fld dword ptr [eax + 8]
        fmul dword ptr [ecx]
        fld dword ptr [eax]
        fmul dword ptr [ecx + 8]
        fsubp st(1), st(0)
        fstp dword ptr partial[16]
        fld dword ptr [eax + 0ch]
        fld st(0)
        fmul dword ptr [ecx]
    }
    saved.incoming[1] = reinterpret_cast<std::uint32_t>(&partial[0]);
    __asm {
        mov edx, saved.output
        mov ecx, saved.right
        fstp dword ptr [edx]
        fld st(0)
        fmul dword ptr [ecx + 4]
        fstp dword ptr [edx + 4]
        fmul dword ptr [ecx + 8]
        fstp dword ptr [edx + 8]
    }
    // Each vector pass reloads the actual first and second incoming words.
    for (std::uint32_t index = 0; index != 2; ++index) {
        if (index != 0) saved.incoming[1] = reinterpret_cast<std::uint32_t>(&partial[3]);
        __asm {
            mov edx, saved.incoming
            mov eax, [edx]
            mov ebx, [edx]
            mov ecx, [edx + 4]
            fld dword ptr [ebx]
            fadd dword ptr [ecx]
            fld dword ptr [ebx + 4]
            fadd dword ptr [ecx + 4]
            fld dword ptr [ebx + 8]
            fadd dword ptr [ecx + 8]
            fxch st(2)
            fstp dword ptr [eax]
            fstp dword ptr [eax + 4]
            fstp dword ptr [eax + 8]
        }
    }
    const auto result = saved.incoming[2];
    track_reset_field<std::uint32_t>(saved.output, 12) = result;
    return result;
}

// Main 005F7200 / Server 005F6D10, 223 bytes. Incoming words are the native half-angle scratch.
__declspec(noinline) std::uint32_t __cdecl QUATERNION_BUILD(void*, std::uint32_t, std::uint32_t, std::uint32_t) {
    volatile std::uint32_t* incoming;
    void* volatile output;
    volatile std::uint32_t scratch[10];
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
        fld dword ptr [eax + 4]
        fmul dword ptr [QUATERNION_HALF]
        fstp dword ptr [eax + 4]
        fld dword ptr [eax + 4]
        fsincos
        fstp dword ptr scratch[4]
        fstp dword ptr scratch[0]
        fld dword ptr scratch[0]
        mov esi, [eax]
        mov output, esi
        mov edx, scratch[4]
        fstp dword ptr [esi + 8]
        fld dword ptr [eax + 8]
        fmul dword ptr [QUATERNION_HALF]
        mov [esi + 0ch], edx
        fstp dword ptr [eax + 4]
        fld dword ptr [eax + 4]
        fsincos
        fstp dword ptr [eax + 8]
        fstp dword ptr [eax]
        fld dword ptr [eax + 0ch]
        fmul dword ptr [QUATERNION_HALF]
    }
    scratch[3] = incoming[0];
    scratch[5] = incoming[2];
    __asm {
        mov eax, incoming
        fstp dword ptr [eax + 4]
        fld dword ptr [eax + 4]
        fsincos
        fstp dword ptr [eax + 8]
        fstp dword ptr [eax]
    }
    scratch[6] = incoming[0];
    scratch[9] = incoming[2];
    __asm {
        lea edx, scratch[24]
        push edx
        lea eax, scratch[8]
        push eax
        push eax
    }
    scratch[7] = 0;
    scratch[8] = 0;
    scratch[2] = 0;
    scratch[4] = 0;
    track_reset_field<std::uint32_t>(output, 0) = 0;
    track_reset_field<std::uint32_t>(output, 4) = 0;
    std::uint32_t result;
    __asm {
        call QUATERNION_MULTIPLY
        lea edx, scratch[8]
        push edx
        mov esi, output
        push esi
        push esi
        call QUATERNION_MULTIPLY
        add esp, 018h
        mov result, eax
    }
    return result;
}
}
