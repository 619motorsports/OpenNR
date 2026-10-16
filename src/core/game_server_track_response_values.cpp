#include "game_server_track_response.h"
#include "task_clock_math.h"

namespace nr2003::core {
using nr::physics::track_half_006ea44c;

// NR2003.exe 005337E0, 46 bytes.
std::int32_t __cdecl track_response_index_005337e0(std::uint32_t value) {
    std::int32_t result;
    __asm {
        fld dword ptr [track_response_index_scale_006f5258]
        fmul value
        fadd dword ptr [track_half_006ea44c]
        call ftol_006c5018
        mov result, eax
    }
    const auto lower = *reinterpret_cast<volatile std::int32_t*>(track_response_lower_00bdaf64);
    if (result < lower) result = lower;
    const auto upper = *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214);
    if (result > upper) result = upper;
    return result;
}

// NR2003.exe 00533810, 11 bytes. The numerical result remains in ST0.
void __cdecl track_response_position_00533810(std::int32_t index) {
    __asm {
        fild index
        fdiv dword ptr [track_response_index_scale_006f5258]
    }
}

// NR2003.exe 00535410, 33 bytes. Only AL has a defined result on every path.
std::uint8_t __cdecl track_model_alternate_00535410(void* model) {
    auto* state = server_packet_field<std::uint8_t*>(static_cast<std::uint8_t*>(model), 0x5AE);
    if (!state) return 0;
    const auto kind = server_packet_field<std::uint32_t>(state, 0x50);
    return kind == 2 || kind == 4;
}
}
