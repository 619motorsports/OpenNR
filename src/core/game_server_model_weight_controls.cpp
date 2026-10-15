#include "game_server_model_weight_response.h"
#include "../physics/track_coordinates.h"

namespace nr2003::core {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;

// NR2003.exe 004F6E00, 14 bytes.
void __thiscall ModelPreparationWeights::bind_004f6e00(void* owner) {
    server_packet_field<std::uint32_t>(reinterpret_cast<std::uint8_t*>(this), 0) = reinterpret_cast<std::uintptr_t>(owner);
    finalize_004f6e90();
}

// NR2003.exe 004F71B0, 76 bytes. Store the original argument bits between the comparison and status read.
void __thiscall ModelPreparationWeights::set_blend_004f71b0(float value) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    std::uint16_t status;
    __asm {
        mov ecx, model
        fld dword ptr value
        fcomp dword ptr [track_zero_006ea454]
        mov eax, value
        mov dword ptr [ecx + 0198h], eax
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0)
        server_packet_field<std::uint32_t>(model, 0x198) = 0;
    __asm {
        mov ecx, model
        fld dword ptr [ecx + 0198h]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw status
    }
    if ((status & 0x4100u) == 0)
        server_packet_field<std::uint32_t>(model, 0x198) = 0x3F800000u;
    finalize_004f6e90();
}

// NR2003.exe 004F7650, 43 bytes. Three reverse table entries retain their extended samples until the native pop.
void __thiscall ModelPreparationWeights::sample_secondary_004f7650() {
    for (std::int32_t offset = 0x2C; offset >= 0x24; offset -= 4) {
        sample_004f6e10(server_packet_field<std::uint32_t>(model_sample_indices_00748524, offset), 1);
        __asm fstp st(0)
    }
    finalize_004f6e90();
}
}
