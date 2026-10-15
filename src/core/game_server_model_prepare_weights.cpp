#include "game_server_model_prepare.h"
#include "../menus/audio_buffer_layout.h"

namespace nr2003::core {
using nr::physics::track_one_006e97d8;
using menus::audio_fade_threshold_006f3e30;

// NR2003.exe 004F74B0, 391 code bytes. The native case table occupies another 24 bytes.
void __thiscall ModelPreparationWeights::reset_004f74b0() {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    for (std::int32_t offset = 32; offset >= 0; offset -= 4) {
        sample_004f6e10(server_packet_field<std::uint32_t>(model_sample_indices_00748524, offset), 1);
        __asm fstp st(0)
    }
    const auto mode = nr::physics::race_mode_005099b0();
    if (mode >= 5 && mode <= 6) {
        __asm {
            mov eax, model
            fld dword ptr [eax + 05ch]
            fsub dword ptr [track_one_006e97d8]
            fld dword ptr [model_weight_scale_0074b3c8]
            fmul st(0), st(1)
            fadd dword ptr [track_one_006e97d8]
            fstp dword ptr [eax + 0124h]
            fld dword ptr [model_weight_scale_0074b3e0]
            fmul st(0), st(1)
            fadd dword ptr [track_one_006e97d8]
            fstp dword ptr [eax + 011ch]
            fmul dword ptr [model_weight_scale_0074b3f8]
            fadd dword ptr [track_one_006e97d8]
            fstp dword ptr [eax + 0120h]
        }
    } else {
        server_packet_field<std::uint32_t>(model, 0x124) = 0x3F800000u;
        server_packet_field<std::uint32_t>(model, 0x11C) = 0x3F800000u;
        server_packet_field<std::uint32_t>(model, 0x120) = 0x3F800000u;
    }
    switch (server_packet_field<std::uint32_t>(model_weight_selection_00bdbd00, 0)) {
    case 5:
        __asm {
            mov eax, model
            fld dword ptr [eax + 068h]
            fsub dword ptr [track_one_006e97d8]
            fmul dword ptr [model_weight_scale_0074b410]
            fadd dword ptr [track_one_006e97d8]
            fstp dword ptr [eax + 0128h]
        }
        break;
    case 0:
        __asm {
            mov eax, model
            fld dword ptr [eax + 074h]
            fsub dword ptr [track_one_006e97d8]
            fmul dword ptr [model_weight_scale_0074b428]
            fadd dword ptr [track_one_006e97d8]
            fstp dword ptr [eax + 0128h]
        }
        break;
    case 1: case 2: case 3:
        __asm {
            mov eax, model
            fld dword ptr [eax + 080h]
            fsub dword ptr [track_one_006e97d8]
            fmul dword ptr [model_weight_scale_0074b440]
            fadd dword ptr [track_one_006e97d8]
            fstp dword ptr [eax + 0128h]
        }
        break;
    case 4:
        __asm {
            mov eax, model
            fld dword ptr [eax + 08ch]
            fsub dword ptr [track_one_006e97d8]
            fmul dword ptr [model_weight_scale_0074b458]
            fadd dword ptr [track_one_006e97d8]
            fstp dword ptr [eax + 0128h]
        }
        break;
    default:
        server_packet_field<std::uint32_t>(model, 0x128) = 0x3F800000u;
    }
    server_packet_field<std::uint32_t>(model, 0x158) = 0;
    server_packet_field<std::uint32_t>(model, 0x15C) = 0;
    server_packet_field<std::uint32_t>(model, 0x160) = 0;
    server_packet_field<std::uint32_t>(model, 0x164) = 0;
    server_packet_field<std::uint32_t>(model, 0x168) = 0;
    for (std::uint32_t offset = 0; offset < 52; offset += 4) {
        auto* input = model_weight_baselines_00748554 + offset;
        auto* output = model + 0xE4u + offset;
        __asm {
            mov eax, model
            fld dword ptr [eax + 0bch]
            fsub dword ptr [track_one_006e97d8]
            fmul dword ptr [audio_fade_threshold_006f3e30]
            fsubr dword ptr [track_one_006e97d8]
            mov eax, input
            fmul dword ptr [eax]
            mov eax, output
            fstp dword ptr [eax]
        }
    }
    server_packet_field<std::uint32_t>(model, 0x198) = 0;
    finalize_004f6e90();
}
}
