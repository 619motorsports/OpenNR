#include "game_server_model_prepare.h"
#include "../physics/coefficient_table.h"

namespace nr2003::core {
using nr::physics::coefficient_records_0074aa70;
using nr::physics::track_one_006e97d8;

// NR2003.exe 00529C70, 1339 bytes. The native stack argument is unused.
void __thiscall SessionTrackModel::prepare_00529c70(void*) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    reinterpret_cast<ModelPreparation*>(model)->set_state_005a1730();
    auto index = server_packet_field<std::uint32_t>(model, 0x5B2);
    auto* interface = static_cast<ModelPrepareInterface*>(nr::physics::model_interface_00538ab0());
    const auto row = interface->find_row_0053a590(index);
    if (row != -1) server_packet_field<std::uint32_t>(model, 0x139B) = static_cast<std::uint32_t>(row);
    index = server_packet_field<std::uint32_t>(model, 0x5B2);
    interface = static_cast<ModelPrepareInterface*>(nr::physics::model_interface_00538ab0());
    const auto rank = interface->rank_0053a580(index);
    if (rank != 0x7FFFFFFE) server_packet_field<std::uint32_t>(model, 0x1397) = static_cast<std::uint32_t>(rank);
    auto* table = server_packet_field<std::uint8_t*>(model, 0);
    using Prepare = void (__thiscall*)(void*);
    server_packet_field<Prepare>(table, 0x24)(model);
    server_packet_field<std::uint32_t>(model, 0x139F) = 0x10u;
    server_packet_field<std::uint32_t>(model, 0x13B7) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B91) = 0;
    server_packet_field<std::uint32_t>(model, 0x1862) = 0;
    server_packet_field<std::uint32_t>(model, 0x1866) = 0;
    server_packet_field<std::uint32_t>(model, 0x186A) = 0;
    server_packet_field<std::uint32_t>(model, 0x186E) = 0;
    server_packet_field<std::uint32_t>(model, 0x1872) = 0;
    server_packet_field<std::uint32_t>(model, 0x1876) = 0;
    server_packet_field<std::uint32_t>(model, 0x187A) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x1886) = 0;
    server_packet_field<std::uint32_t>(model, 0x188A) = 0;
    server_packet_field<std::uint32_t>(model, 0x188E) = 0;
    server_packet_field<std::uint32_t>(model, 0x1892) = 0;
    server_packet_field<std::uint32_t>(model, 0x1896) = 0;
    server_packet_field<std::uint32_t>(model, 0x18A6) = 0;
    server_packet_field<std::uint32_t>(model, 0x18AA) = 0;
    server_packet_field<std::uint32_t>(model, 0x18AE) = 0;
    server_packet_field<std::uint32_t>(model, 0x18B2) = 0;
    server_packet_field<std::uint32_t>(model, 0x18B6) = 0x3ee9e6efu;
    server_packet_field<std::uint32_t>(model, 0x18BA) = 0;
    server_packet_field<std::uint32_t>(model, 0x18BE) = 0;
    __asm {
        mov eax, model
        fld dword ptr [model_prepare_scalar_00b8f258]
        fmul dword ptr [coefficient_records_0074aa70 + 0a0h]
        fstp dword ptr [eax + 018c2h]
        fld dword ptr [model_prepare_scalar_00b8f258]
        fsqrt
        fmul dword ptr [coefficient_records_0074aa70 + 0b8h]
        mov dword ptr [eax + 01af6h], 03f800000h
        mov dword ptr [eax + 018cah], 0
        mov dword ptr [eax + 018ceh], 0
        mov dword ptr [eax + 018d2h], 0
        fchs
        fstp dword ptr [eax + 018c6h]
        fld dword ptr [model_prepare_numerator_006e9818]
        fdiv dword ptr [eax + 018c2h]
        mov dword ptr [eax + 018d6h], 0
        mov dword ptr [eax + 018dah], 03c8ce704h
        mov dword ptr [eax + 018deh], 0
        fadd dword ptr [model_prepare_bias_006f5148]
        fst dword ptr [eax + 01aeeh]
        fstp dword ptr [eax + 01af2h]
    }
    const auto direction = server_packet_field<std::int32_t>(model_prepare_direction_00bddde0, 0);
    server_packet_field<std::uint32_t>(model, 0x18E2) =
        direction > 0 ? 0xBC87FCB9u : direction < 0 ? 0x3C87FCB9u : 0u;
    server_packet_field<std::uint32_t>(model, 0x18E6) = 0;
    server_packet_field<std::uint32_t>(model, 0x18EA) = 0;
    server_packet_field<std::uint32_t>(model, 0x18EE) = 0;
    server_packet_field<std::uint32_t>(model, 0x18F2) = 0x3ff3a5e3u;
    server_packet_field<std::uint32_t>(model, 0x18F6) = 0x2u;
    server_packet_field<std::uint32_t>(model, 0x18FA) = 0;
    server_packet_field<std::uint32_t>(model, 0x18FE) = 0;
    server_packet_field<std::uint32_t>(model, 0x1906) = 0;
    server_packet_field<std::uint32_t>(model, 0x1902) = 0;
    server_packet_field<std::uint32_t>(model, 0x190A) = 0;
    server_packet_field<std::uint32_t>(model, 0x190E) = 0x440fc000u;
    __asm {
        mov eax, model
        mov edx, dword ptr [coefficient_records_0074aa70 + 0208h]
        mov dword ptr [eax + 01912h], edx
    }
    server_packet_field<std::uint32_t>(model, 0x196E) = 0x3C39D7FDu;
    server_packet_field<std::uint32_t>(model, 0x1972) = 0x3C39D7FDu;
    server_packet_field<std::uint32_t>(model, 0x1AE2) = 0x3fc00000u;
    server_packet_field<std::uint32_t>(model, 0x196A) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x197A) = 0;
    server_packet_field<std::uint32_t>(model, 0x197E) = 0;
    server_packet_field<std::uint32_t>(model, 0x1982) = 0;
    server_packet_field<std::uint32_t>(model, 0x198A) = 0x6u;
    server_packet_field<std::uint32_t>(model, 0x198E) = 0x3E2AAAABu;
    server_packet_field<std::uint32_t>(model, 0x1992) = 0;
    server_packet_field<std::uint32_t>(model, 0x1996) = 0x6u;
    server_packet_field<std::uint32_t>(model, 0x199A) = 0x3E2AAAABu;
    server_packet_field<std::uint32_t>(model, 0x199E) = 0;
    server_packet_field<std::uint32_t>(model, 0x19A2) = 0x6u;
    server_packet_field<std::uint32_t>(model, 0x19A6) = 0x3E2AAAABu;
    server_packet_field<std::uint32_t>(model, 0x19AA) = 0;
    server_packet_field<std::uint32_t>(model, 0x19AE) = 0x6u;
    server_packet_field<std::uint32_t>(model, 0x19B2) = 0x3E2AAAABu;
    server_packet_field<std::uint32_t>(model, 0x19B6) = 0;
    server_packet_field<std::uint32_t>(model, 0x19BA) = 0x3u;
    server_packet_field<std::uint32_t>(model, 0x19BE) = 0x3EAAAAABu;
    server_packet_field<std::uint32_t>(model, 0x19C2) = 0;
    server_packet_field<std::uint32_t>(model, 0x19C6) = 0x3u;
    server_packet_field<std::uint32_t>(model, 0x19CA) = 0x3EAAAAABu;
    server_packet_field<std::uint32_t>(model, 0x19CE) = 0;
    server_packet_field<std::uint32_t>(model, 0x19D2) = 0x4u;
    server_packet_field<std::uint32_t>(model, 0x19D6) = 0x3e800000u;
    server_packet_field<std::uint32_t>(model, 0x19DA) = 0;
    for (std::uint32_t offset = 0; offset < 0x98; offset += 4)
        server_packet_field<std::uint32_t>(model, 0x19DEu + offset) = 0;
    server_packet_field<std::uint32_t>(model, 0x1A76) = reinterpret_cast<std::uintptr_t>(model) + 0x19DEu;
    server_packet_field<std::uint32_t>(model, 0x1A7A) = 0;
    server_packet_field<std::uint32_t>(model, 0x1A7E) = 0;
    server_packet_field<std::uint32_t>(model, 0x1A82) = 0;
    server_packet_field<std::uint32_t>(model, 0x1A86) = 0x3f6147aeu;
    server_packet_field<std::uint32_t>(model, 0x1A8E) = 0;
    server_packet_field<std::uint32_t>(model, 0x1A92) = 0;
    server_packet_field<std::uint32_t>(model, 0x1A96) = 0;
    server_packet_field<std::uint32_t>(model, 0x1A9A) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x1A9E) = 0;
    server_packet_field<std::uint32_t>(model, 0x1AA2) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x1ABE) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x1AC2) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x1AC6) = 0;
    server_packet_field<std::uint32_t>(model, 0x1ACA) = 0;
    server_packet_field<std::uint32_t>(model, 0x1ACE) = 0;
    server_packet_field<std::uint32_t>(model, 0x1AD2) = 0;
    server_packet_field<std::uint32_t>(model, 0x1AD6) = 0;
    __asm {
        mov eax, model
        mov edx, dword ptr [coefficient_records_0074aa70 + 0238h]
        mov dword ptr [eax + 01adah], edx
        mov edx, dword ptr [coefficient_records_0074aa70 + 0238h]
        mov dword ptr [eax + 01adeh], edx
        mov edx, dword ptr [coefficient_records_0074aa70 + 0250h]
        mov dword ptr [eax + 01ae6h], edx
    }
    server_packet_field<std::uint32_t>(model, 0x1AEA) = 0;
    server_packet_field<std::uint32_t>(model, 0x59E) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x5A2) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x5A6) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x1AFA) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B06) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B0A) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B0E) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B12) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B16) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B1A) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B1E) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B26) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B2A) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B2E) = 0;
    server_packet_field<std::uint8_t>(model, 0x1B32) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B33) = 0;
    server_packet_field<std::uint8_t>(model, 0x1B37) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B38) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B3C) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B50) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B54) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B58) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B5C) = 0;
    server_packet_field<std::uint32_t>(model, 0x1986) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B71) = 0x3F419652u;
    server_packet_field<std::uint32_t>(model, 0x1B75) = 0x3F419652u;
    server_packet_field<std::uint32_t>(model, 0x1B79) = server_packet_field<std::uint32_t>(model, 0x1B71);
    server_packet_field<std::uint32_t>(model, 0x1B85) = 0;
    server_packet_field<std::uint32_t>(model, 0x1BAD) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B89) = 0;
    server_packet_field<std::uint32_t>(model, 0x1BB1) = 0;
    server_packet_field<std::uint32_t>(model, 0x1BD2) = server_packet_field<std::uint32_t>(model, 0x1BAD);
    server_packet_field<std::uint32_t>(model, 0x1BD6) = server_packet_field<std::uint32_t>(model, 0x1BB1);
    server_packet_field<std::uint32_t>(model, 0x1BCE) = 0;
    server_packet_field<std::uint32_t>(model, 0x1BB9) = server_packet_field<std::uint32_t>(model, 0x1BAD);
    server_packet_field<std::uint32_t>(model, 0x1BBD) = server_packet_field<std::uint32_t>(model, 0x1BB1);
    server_packet_field<std::uint32_t>(model, 0x1BC5) = 0x41A00000u;
    server_packet_field<std::uint32_t>(model, 0x1BC9) = 0x41A00000u;
    server_packet_field<std::uint32_t>(model, 0x1B95) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B99) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B9D) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B8D) = 0;
    server_packet_field<std::uint32_t>(model, 0x195E) = 0;
    server_packet_field<std::uint32_t>(model, 0x1962) = 0;
    server_packet_field<std::uint32_t>(model, 0x1966) = 0;
    server_packet_field<std::uint32_t>(model, 0x1BE6) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x1BEA) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x1BEE) = 0x3F800000u;
    reinterpret_cast<ModelPreparation*>(model)->reset_children_0052b4c0();
    server_packet_field<std::uint32_t>(model, 0x1B40) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B44) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B4C) = 0;
    server_packet_field<std::uint32_t>(model, 0x1B48) = 0;
    if (server_packet_field<std::uint8_t>(model, 0x59B) != 0) {
        reinterpret_cast<ModelPreparation*>(model)->send_damage_0052e4e0(3);
        const auto model_index = server_packet_field<std::int32_t>(model, 0x5B2);
        auto* damage = nr::physics::get_model_damage_00567610(model_index);
        nr::physics::apply_damage_conditions_0052e270(model, nullptr, 0, damage);
        reinterpret_cast<ModelPreparationWeights*>(model + 0x16BE)->reset_004f74b0();
    }
    server_packet_field<std::uint32_t>(model, 0x21F0) = 0;
    __asm {
        mov eax, model
        fld dword ptr [track_reference_00b8fa5c]
        fmul dword ptr [model_prepare_history_scale_006ed070]
        fst dword ptr [eax + 02208h]
        fld dword ptr [track_one_006e97d8]
        fdiv st(0), st(1)
        fstp dword ptr [eax + 0220ch]
        fstp st(0)
    }
    for (std::uint32_t offset = 0; offset < 20; offset += 4)
        server_packet_field<std::uint32_t>(model, 0x21F4u + offset) = server_packet_field<std::uint32_t>(model, 0x2208);
    server_packet_field<std::uint32_t>(model, 0x2210) = 0;
}
}
