#include "game_server_model_prepare.h"

namespace nr2003::core {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;

// NR2003.exe 004FEBE0, 32 bytes. Keep the signed bounds and extended return.
__declspec(naked) void __thiscall ModelWeightConfiguration::mean_004febe0(std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 4]
        test eax, eax
        jl invalid
        cmp eax, 15
        jge invalid
        fld dword ptr [ecx + eax * 4 + 011dh]
        ret 4
    invalid:
        fld dword ptr [track_one_006e97d8]
        ret 4
    }
}

// NR2003.exe 004FEC30, 32 bytes. The native field is unaligned.
__declspec(naked) void __thiscall ModelWeightConfiguration::spread_004fec30(std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 4]
        test eax, eax
        jl invalid
        cmp eax, 15
        jge invalid
        fld dword ptr [ecx + eax * 4 + 0159h]
        ret 4
    invalid:
        fld dword ptr [track_zero_006ea454]
        ret 4
    }
}

// NR2003.exe 004F7820, 500 bytes. The fifteen native pairs retain their call and store order.
void __thiscall ModelPreparationWeights::configure_004f7820(void* source) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    auto* configuration = static_cast<ModelWeightConfiguration*>(source);
    for (std::uint32_t index = 0; index < 15; ++index) {
        auto* output = model + 0x30 + index * 12;
        __asm {
            push index
            mov ecx, configuration
            call ModelWeightConfiguration::mean_004febe0
            mov eax, output
            fst dword ptr [eax]
            fstp dword ptr [eax + 8]
            push index
            mov ecx, configuration
            call ModelWeightConfiguration::spread_004fec30
            mov eax, output
            fstp dword ptr [eax + 4]
        }
    }
    finalize_004f6e90();
}

// NR2003.exe 004F7A20, 43 bytes. Only the first mean store passes through native ST0.
void __thiscall ModelPreparationWeights::set_component_004f7a20(std::uint32_t index, std::uint32_t mean, std::uint32_t spread) {
    auto* output = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(this) + index * 12u);
    __asm {
        fld mean
        mov eax, output
        fstp dword ptr [eax + 030h]
    }
    const auto original_mean = *reinterpret_cast<volatile std::uint32_t*>(&mean);
    server_packet_field<std::uint32_t>(output, 0x38) = original_mean;
    const auto original_spread = *reinterpret_cast<volatile std::uint32_t*>(&spread);
    server_packet_field<std::uint32_t>(output, 0x34) = original_spread;
    finalize_004f6e90();
}
}
