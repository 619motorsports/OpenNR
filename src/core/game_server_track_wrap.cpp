#include "game_server_track_geometry.h"

namespace nr2003::core {
using nr::physics::track_zero_006ea454;
using nr::physics::track_length_value_00bad918;
using nr::physics::track_float_00bad934;
using nr::physics::track_float_00ba7218;

// NR2003.exe 00516D3A, 50 bytes. The native difference receives at most one correction.
void __cdecl track_pair_wrap_00516d3a(std::uint32_t first, std::uint32_t second) {
    std::uint16_t status;
    __asm {
        fld second
        fsub first
        fcom dword ptr [track_float_00ba7218]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm fadd dword ptr [track_length_value_00bad918]
        return;
    }
    __asm {
        fcom dword ptr [track_float_00bad934]
        fnstsw status
    }
    if ((status & 0x4100u) == 0) {
        __asm fsub dword ptr [track_length_value_00bad918]
    }
}

// NR2003.exe 00516DAA, 41 bytes. Keep every comparison and extended loop value.
void __cdecl track_pair_forward_wrap_00516daa(std::uint32_t first, std::uint32_t second) {
    std::uint16_t status;
    __asm {
        fld second
        fsub first
        fcom dword ptr [track_zero_006ea454]
        fnstsw status
    }
    while (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            fadd dword ptr [track_length_value_00bad918]
            fcom dword ptr [track_zero_006ea454]
            fnstsw status
        }
    }
}

// NR2003.exe 0051700A, 73 bytes. The upper endpoint remains inclusive.
void __cdecl track_position_wrap_0051700a(std::uint32_t position) {
    std::uint16_t status;
    __asm {
        fld position
        fcom dword ptr [track_zero_006ea454]
        fnstsw status
    }
    while (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            fadd dword ptr [track_length_value_00bad918]
            fcom dword ptr [track_zero_006ea454]
            fnstsw status
        }
    }
    __asm {
        fcom dword ptr [track_length_value_00bad918]
        fnstsw status
    }
    while ((status & 0x4100u) == 0) {
        __asm {
            fsub dword ptr [track_length_value_00bad918]
            fcom dword ptr [track_length_value_00bad918]
            fnstsw status
        }
    }
}
}

// Evidence: ev_5954bc0cab2ec0dbafe7324eb5f538b9240cd7f1c382bdc05ee72c7175bd0e6c.