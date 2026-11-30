#include "game_server_model_prepare.h"
#include "../menus/audio_buffer_layout.h"
#include "physics/coefficient_table.h"

namespace nr2003::core {
using nr::physics::track_one_006e97d8;
using menus::audio_fade_threshold_006f3e30;
using nr::physics::coefficient_records_0074aa70;

// Main 004F74B4/004F74C8 and 004F7654/004F7668 traverse these adjacent DWORD groups in reverse.
volatile std::uint32_t model_sample_indices_00748524[12] = {
    0, 1, 2, 8, 9, 10, 11, 12, 13,
    8, 9, 10,
};

// Main 004F75D4 and 004F770B read all 13 FLOATs in 00748554–00748587.
volatile std::uint32_t model_weight_baselines_00748554[13] = {
    0x3e800000u, 0x3e800000u, 0x3e800000u, 0x3e800000u, 0x3e800000u,
    0x3e800000u, 0x3e800000u, 0x3e800000u, 0x3e800000u, 0x3e800000u,
    0x3e800000u, 0x3e800000u, 0x3e800000u,
};

namespace {

constexpr unsigned profile_value(unsigned record) {
    return record - 0x0074aa70 + offsetof(nr::physics::CoefficientRecord, value);
}

enum : unsigned {
    driver_qualifying_to_traction_circle = profile_value(0x0074b3b8), // 004F74EF
    driver_qualifying_to_aero_drag = profile_value(0x0074b3d0), // 004F7503
    driver_qualifying_to_engine_power = profile_value(0x0074b3e8), // 004F7517
    driver_roadcourse_to_traction_circle = profile_value(0x0074b400), // 004F755B
    driver_shorttrack_to_traction_circle = profile_value(0x0074b418), // 004F7578
    driver_speedway_to_traction_circle = profile_value(0x0074b430), // 004F7598
    driver_superspeedway_to_traction_circle = profile_value(0x0074b448), // 004F75B8
};

} // namespace

// NR2003.exe 004F74B0, 391 code bytes. The native case table occupies another 24 bytes.
void __thiscall ModelPreparationWeights::reset_004f74b0() {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    for (std::int32_t row = 8; row >= 0; --row) {
        sample_004f6e10(model_sample_indices_00748524[row], 1);
        __asm fstp st(0)
    }
    const auto mode = nr::physics::race_mode_005099b0();
    if (mode >= 5 && mode <= 6) {
        __asm {
            mov eax, model
            fld dword ptr [eax + 05ch]
            fsub dword ptr [track_one_006e97d8]
            fld dword ptr [coefficient_records_0074aa70 + driver_qualifying_to_traction_circle]
            fmul st(0), st(1)
            fadd dword ptr [track_one_006e97d8]
            fstp dword ptr [eax + 0124h]
            fld dword ptr [coefficient_records_0074aa70 + driver_qualifying_to_aero_drag]
            fmul st(0), st(1)
            fadd dword ptr [track_one_006e97d8]
            fstp dword ptr [eax + 011ch]
            fmul dword ptr [coefficient_records_0074aa70 + driver_qualifying_to_engine_power]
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
            fmul dword ptr [coefficient_records_0074aa70 + driver_roadcourse_to_traction_circle]
            fadd dword ptr [track_one_006e97d8]
            fstp dword ptr [eax + 0128h]
        }
        break;
    case 0:
        __asm {
            mov eax, model
            fld dword ptr [eax + 074h]
            fsub dword ptr [track_one_006e97d8]
            fmul dword ptr [coefficient_records_0074aa70 + driver_shorttrack_to_traction_circle]
            fadd dword ptr [track_one_006e97d8]
            fstp dword ptr [eax + 0128h]
        }
        break;
    case 1: case 2: case 3:
        __asm {
            mov eax, model
            fld dword ptr [eax + 080h]
            fsub dword ptr [track_one_006e97d8]
            fmul dword ptr [coefficient_records_0074aa70 + driver_speedway_to_traction_circle]
            fadd dword ptr [track_one_006e97d8]
            fstp dword ptr [eax + 0128h]
        }
        break;
    case 4:
        __asm {
            mov eax, model
            fld dword ptr [eax + 08ch]
            fsub dword ptr [track_one_006e97d8]
            fmul dword ptr [coefficient_records_0074aa70 + driver_superspeedway_to_traction_circle]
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
    for (std::uint32_t row = 0; row < 13; ++row) {
        const auto* input = model_weight_baselines_00748554 + row;
        auto* output = model + 0xE4u + row * 4u;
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
