#include "short_model_decode.h"

namespace nr2003::core {
using nr::physics::track_zero_006ea454;
using nr::physics::normalize_track_vector_005f6a70;
// NR2003.exe 005F5A90, 47 bytes. The output pointer is read after construction.
__declspec(noinline) std::uint32_t __cdecl write_track_angles_005f5a90(void*, std::uint32_t, std::uint32_t, std::uint32_t) {
    volatile std::uint32_t* incoming;
    volatile std::uint32_t quaternion[4];
    std::uint32_t result;
    __asm {
        lea ecx, [ebp + 8]
        mov incoming, ecx
        mov eax, [ecx + 0ch]
        mov edx, [ecx + 4]
        mov ecx, [ecx + 8]
        push eax
        push ecx
        push edx
        lea eax, quaternion
        push eax
        call build_track_quaternion_005f7200
        mov eax, incoming
        mov edx, [eax]
        lea ecx, quaternion
        push ecx
        push edx
        call write_track_quaternion_005f5a60
        add esp, 018h
        mov result, eax
    }
    return result;
}

// NR2003.exe 005F5D60, 231 bytes. Unordered normals take the same path as nonzero normals.
__declspec(noinline) std::uint32_t __cdecl track_direction_angles_005f5d60(void*, void*, void*, void*, const void*) {
    struct Capture { volatile std::uint32_t* incoming; void* direction; const void* normal; } volatile saved;
    volatile std::uint32_t matrix[9];
    std::uint16_t status;
    __asm {
        lea eax, [ebp + 8]
        mov saved.incoming, eax
        mov edi, [eax + 010h]
        mov saved.normal, edi
        fld dword ptr [edi + 8]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw status
    }
    if ((status & 0x4400u) == 0x4400u || (status & 0x4400u) == 0) {
        __asm {
            mov eax, saved.incoming
            mov esi, [eax + 0ch]
            mov saved.direction, esi
            mov edi, saved.normal
            push esi
            fld dword ptr [esi]
            fmul dword ptr [edi]
            fld dword ptr [edi + 4]
            fmul dword ptr [esi + 4]
            faddp st(1), st(0)
            fdiv dword ptr [edi + 8]
            fchs
            fstp dword ptr [esi + 8]
            call normalize_track_vector_005f6a70
            mov esi, saved.direction
            mov edi, saved.normal
            fld dword ptr [edi]
            fmul dword ptr [esi + 4]
            fld dword ptr [edi + 4]
            fmul dword ptr [esi]
        }
        const auto direction_x = track_reset_field<std::uint32_t>(saved.direction, 0);
        const auto direction_y = track_reset_field<std::uint32_t>(saved.direction, 4);
        const auto direction_z = track_reset_field<std::uint32_t>(saved.direction, 8);
        matrix[0] = direction_x;
        __asm {
            mov esi, saved.direction
            mov edi, saved.normal
            fsubp st(1), st(0)
            fld dword ptr [esi + 8]
            fmul dword ptr [edi + 4]
            fld dword ptr [esi + 4]
            fmul dword ptr [edi + 8]
        }
        const auto normal_x = track_reset_field<std::uint32_t>(saved.normal, 0);
        matrix[3] = direction_y;
        const auto normal_y = track_reset_field<std::uint32_t>(saved.normal, 4);
        matrix[6] = direction_z;
        __asm {
            mov esi, saved.direction
            mov edi, saved.normal
            fsubp st(1), st(0)
            fld dword ptr [esi]
            fmul dword ptr [edi + 8]
            fld dword ptr [esi + 8]
            fmul dword ptr [edi]
        }
        const auto normal_z = track_reset_field<std::uint32_t>(saved.normal, 8);
        matrix[2] = normal_x;
        matrix[5] = normal_y;
        std::uint32_t result;
        __asm {
            mov eax, saved.incoming
            mov ecx, [eax + 8]
            fsubp st(1), st(0)
            fxch st(1)
            fstp dword ptr matrix[4]
            lea edx, matrix
            mov edi, normal_z
            mov dword ptr matrix[32], edi
            mov edx, [eax + 4]
            lea esi, matrix
            push esi
            fstp dword ptr matrix[16]
            mov eax, [eax]
            push ecx
            fstp dword ptr matrix[28]
            push edx
            push eax
            call extract_track_frame_angles_005f74c0
            add esp, 014h
            mov result, eax
        }
        return result;
    }
    auto* direction = reinterpret_cast<void*>(saved.incoming[3]);
    auto* first = reinterpret_cast<void*>(saved.incoming[0]);
    auto* second = reinterpret_cast<void*>(saved.incoming[1]);
    track_reset_field<std::uint32_t>(direction, 8) = 0;
    auto* third = reinterpret_cast<void*>(saved.incoming[2]);
    track_reset_field<std::uint32_t>(first, 0) = 0;
    track_reset_field<std::uint32_t>(second, 0) = 0;
    track_reset_field<std::uint32_t>(third, 0) = 0;
    return reinterpret_cast<std::uint32_t>(second);
}
}
