#include "game_server_track_geometry.h"

namespace nr2003::core {
using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr::physics::track_half_006ea44c;
using nr::physics::track_length_00516e1a;
using nr::physics::track_edge_constant_006ecfc8;

// NR2003.exe 0052B070, 173 bytes. Both original FLOAT stores precede the raw absolute value.
void __cdecl track_pair_distance_0052b070(void* model, void* other) {
    std::uint32_t distance;
    std::uint16_t status;
    __asm call track_length_00516e1a
    struct Receivers { std::uint8_t* second; std::uint8_t* first; };
    volatile Receivers captured = {static_cast<std::uint8_t*>(*reinterpret_cast<void* volatile*>(&other)),
        static_cast<std::uint8_t*>(*reinterpret_cast<void* volatile*>(&model))};
    __asm {
        mov ecx, captured.second
        mov edx, captured.first
        mov eax, dword ptr [ecx + 01a8ah]
        sub eax, dword ptr [edx + 01a8ah]
        mov other, eax
        fimul other
        fadd dword ptr [ecx + 0186ah]
        fsub dword ptr [edx + 0186ah]
        fst distance
        fstp model
    }
    __asm {
        mov eax, model
        and eax, 07fffffffh
        mov other, eax
        fld other
        fcomp dword ptr [track_edge_constant_006ecfc8]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm fld dword ptr [track_zero_006ea454]
    } else {
        __asm {
            fld other
            fcomp dword ptr [track_pair_blend_upper_006f51a4]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) {
            __asm {
                fld other
                fsub dword ptr [track_edge_constant_006ecfc8]
                fmul dword ptr [track_pair_blend_scale_006f51a0]
            }
        } else {
            __asm fld dword ptr [track_one_006e97d8]
        }
    }
    __asm {
        mov edx, captured.first
        mov ecx, captured.second
        fld dword ptr [edx + 01ac2h]
        fadd dword ptr [ecx + 01ac2h]
        fld dword ptr [track_one_006e97d8]
        fsub st(0), st(2)
        fmulp st(1), st(0)
        fmul dword ptr [track_half_006ea44c]
        faddp st(1), st(0)
        fmul distance
    }
}
}
