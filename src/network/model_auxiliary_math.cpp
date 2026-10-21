#include "model_auxiliary_math.h"
#include "physics/track_initialization.h"
#include "menus/audio_tick.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using nr::physics::track_constant_006e9808;

// NR2003.exe 005F5F10, 104 bytes.
void __cdecl rebuild_auxiliary_motion_005f5f10(void* object) {
    float angular[3];
    auto* bytes = static_cast<std::uint8_t*>(object);
    __asm {
        mov eax, bytes
        lea ecx, angular
        fld dword ptr [eax + 0178h]
        fld st(0)
        fmul dword ptr [eax + 0ch]
        fstp dword ptr [eax + 0130h]
        fld st(0)
        fmul dword ptr [eax + 010h]
        fstp dword ptr [eax + 0134h]
        fmul dword ptr [eax + 014h]
        fstp dword ptr [eax + 0138h]
        fld dword ptr [eax + 017ch]
        fmul dword ptr [eax + 08ch]
        fstp dword ptr [ecx]
        fld dword ptr [eax + 0180h]
        fmul dword ptr [eax + 090h]
        fstp dword ptr [ecx + 4]
        fld dword ptr [eax + 0184h]
        fmul dword ptr [eax + 094h]
        fstp dword ptr [ecx + 8]
    }
    menus::transform_audio_voice_vector_005f6d20(reinterpret_cast<float*>(bytes + 0x148),
        reinterpret_cast<float*>(bytes + 0x58), angular);
}

// NR2003.exe 005F6070, 71 bytes. The copy must retain forward overlap.
void __cdecl copy_auxiliary_frame_005f6070(void* destination, const void* source) {
    auto* output = static_cast<volatile std::uint32_t*>(destination);
    auto* input = static_cast<const volatile std::uint32_t*>(source);
    for (unsigned i = 0; i < 38; ++i) output[i] = input[i];
    rebuild_auxiliary_motion_005f5f10(const_cast<std::uint32_t*>(output));
    for (unsigned i = 0x58; i < 0x5e; ++i) output[i] = 0;
}

// NR2003.exe 005F7150, 173 bytes. Both input argument words are native scratch outputs.
void __cdecl auxiliary_quaternion_delta_005f7150(void*, const void*, const void*) {
    float cross[3];
    volatile std::uint32_t* incoming;
    void* output;
    const void* quaternion;
    const void* angular;
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
        mov edx, [eax]
        mov output, edx
        mov ecx, [eax + 4]
        mov quaternion, ecx
        mov eax, [eax + 8]
        mov angular, eax
        mov ebx, incoming
        fld dword ptr [ecx + 4]
        fmul dword ptr [eax + 4]
        fld dword ptr [ecx]
        fmul dword ptr [eax]
        faddp st(1), st(0)
        fld dword ptr [eax + 8]
        fmul dword ptr [ecx + 8]
        faddp st(1), st(0)
        fchs
        fstp dword ptr [ebx + 8]
        lea ebx, cross
        fld dword ptr [ecx]
        fmul dword ptr [eax + 4]
        fld dword ptr [ecx + 4]
        fmul dword ptr [eax]
        fsubp st(1), st(0)
        fstp dword ptr [ebx + 8]
        fld dword ptr [ecx + 4]
        fmul dword ptr [eax + 8]
        fld dword ptr [ecx + 8]
        fmul dword ptr [eax + 4]
        fsubp st(1), st(0)
        fstp dword ptr [ebx]
        fld dword ptr [eax]
        fmul dword ptr [ecx + 8]
        fld dword ptr [eax + 8]
        fmul dword ptr [ecx]
        fsubp st(1), st(0)
        fstp dword ptr [ebx + 4]
        fld dword ptr [ecx + 0ch]
        fld st(0)
        fmul dword ptr [eax]
        fstp dword ptr [edx]
        fld st(0)
        fmul dword ptr [eax + 4]
        fstp dword ptr [edx + 4]
        fmul dword ptr [eax + 8]
        mov ecx, incoming
        mov [ecx + 4], ebx
        fstp dword ptr [edx + 8]
        mov eax, [ecx]
        mov ebx, [ecx]
        mov ecx, [ecx + 4]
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
        mov ecx, incoming
        mov eax, [ecx + 8]
        mov [edx + 0ch], eax
    }
}

// NR2003.exe 005F6FF0, 82 bytes. Keep the extended reciprocal until every output store.
void __cdecl normalize_auxiliary_quaternion_005f6ff0(void* quaternion) {
    __asm {
        mov eax, quaternion
        fld dword ptr [eax + 0ch]
        fld dword ptr [eax + 8]
        fld dword ptr [eax + 4]
        fld dword ptr [eax]
        fld st(0)
        fmul st(0), st(1)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fld st(3)
        fmul st(0), st(4)
        faddp st(1), st(0)
        fld st(4)
        fmul st(0), st(5)
        faddp st(1), st(0)
        fsqrt
        fdivr qword ptr [track_constant_006e9808]
        fstp st(4)
        fstp st(0)
        fstp st(0)
        fstp st(0)
        fld st(0)
        fmul dword ptr [eax]
        fstp dword ptr [eax]
        fld st(0)
        fmul dword ptr [eax + 4]
        fstp dword ptr [eax + 4]
        fld st(0)
        fmul dword ptr [eax + 8]
        fstp dword ptr [eax + 8]
        fmul dword ptr [eax + 0ch]
        fstp dword ptr [eax + 0ch]
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
