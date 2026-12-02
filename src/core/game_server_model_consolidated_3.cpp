#include "game_server_model_activation.h"
#include "game_server_model_prepare.h"
#include "../physics/model_initialize.h"
#include "../physics/model_wear.h"
#include "../network/socket_startup.h"
#include <intrin.h>
#include "../menus/audio_buffer_layout.h"
#include "physics/coefficient_table.h"

// === src/core/game_server_model_activation.cpp ===
namespace nr2003::core {
namespace {
template<class T=std::uint32_t> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void activation_callback(void* object,std::uint32_t identity) {
    auto* table=field<std::uint8_t*>(object);
    using Callback=void (__fastcall*)(void*,void*,std::uint32_t);
    field<Callback>(table,0x14)(object,nullptr,identity);
}
}

// Main 004F5AB0..004F5BF4. Capture mode before the model; retain each late identity read.
#pragma runtime_checks("", off)
__declspec(noinline) void __cdecl activate_server_model_004f5ab0(void*, std::uint32_t) {
    using Word = std::uint32_t;
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto mode = *reinterpret_cast<const volatile std::uint8_t*>(home + 1);
    const Word model = home[0];
    auto* const serial = reinterpret_cast<volatile Word*>(server_model_serial_00b3c674);
    if (mode == 0) {
        const Word next = *serial + 1u;
        *serial = next;
        *reinterpret_cast<volatile Word*>(model + 0x122au) = next;
    } else {
        const Word saved = *reinterpret_cast<const volatile Word*>(model + 0x122au);
        const Word current = *serial;
        if (static_cast<std::int32_t>(current) < static_cast<std::int32_t>(saved)) *serial = saved;
    }
    const Word identity = *reinterpret_cast<const volatile Word*>(model + 0x5b2u);
    *reinterpret_cast<volatile Word*>(model + 0x122eu) = identity;
    unsigned long scratch[26];
    reinterpret_cast<ServerSessionPacket*>(scratch)->construct_0054b3c0(identity);
    __movsd(reinterpret_cast<unsigned long*>(model + 0x1327u), scratch, 26);
    const Word ticks = static_cast<Word>(network::interrupt_count_005f7cd0());
    *reinterpret_cast<volatile Word*>(model + 0x1323u) = ticks;
    *reinterpret_cast<volatile Word*>(model + 0x131bu) = 0;
    *reinterpret_cast<volatile Word*>(model + 0x131fu) = 0;
    *reinterpret_cast<volatile Word*>(model + 0x131bu) = 0xffffffffu;
    *reinterpret_cast<volatile Word*>(model + 0x131fu) = 0xffffffffu;
    const auto ready = *reinterpret_cast<const volatile std::uint8_t*>(model + 0x1232u);
    *reinterpret_cast<volatile std::uint8_t*>(model + 0x59au) = 1;
    *reinterpret_cast<volatile std::uint8_t*>(model + 0x59bu) = ready;
    *reinterpret_cast<volatile std::uint8_t*>(model + 0x1182u) = 1;
    *reinterpret_cast<volatile std::uint8_t*>(model + 0x1183u) = 0;
    *reinterpret_cast<volatile Word*>(model + 0x138fu) = 0;
    reinterpret_cast<ModelPreparation*>(model)->set_state_005a1730();
    const Word table = *reinterpret_cast<const volatile Word*>(model);
    const Word target = *reinterpret_cast<const volatile Word*>(table);
    using Activate = void (__fastcall*)(void*, void*);
    reinterpret_cast<Activate>(target)(reinterpret_cast<void*>(model), reinterpret_cast<void*>(table));
    const Word notification = *reinterpret_cast<const volatile Word*>(model + 0x5b2u);
    notify_model_activation_00538d70(notification);
    const Word index = *reinterpret_cast<const volatile Word*>(model + 0x5b2u);
    const Word auxiliary = reinterpret_cast<Word>(nr::physics::model_aux_records_00b32e20) + index * 0x32cu;
    nr::physics::initialize_model_aux_0059fa90(reinterpret_cast<void*>(auxiliary));
    *reinterpret_cast<volatile Word*>(auxiliary + 0x270u) = index;
    const Word current = *reinterpret_cast<const volatile Word*>(model + 0x5b2u);
    const Word data = reinterpret_cast<Word>(nr::physics::model_aux_records_00b32e20) + current * 0x32cu + 0xccu;
    copy_session_model_00433cb0(current, reinterpret_cast<void*>(model + 0x58eu), reinterpret_cast<void*>(data));
    if ((game_server_phase_00544e60() == 2 && game_server_phase_count_00544e90() >= 1) || game_server_phase_00544e60() >= 3)
        reinterpret_cast<SessionTrackModel*>(model)->prepare_00529c70(reinterpret_cast<void*>(model));
}
#pragma runtime_checks("", restore)

// Main 00538D70..00538DD9, 106 bytes. Sample the public identity only after the first interface query.
__declspec(noinline) void __cdecl notify_model_activation_00538d70(std::uint32_t) {
    auto* home=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    if (game_server_phase_00544e60()!=2 || game_server_phase_count_00544e90()<1) return;
    auto* first=nr::physics::model_interface_00538ab0();
    const auto identity=*home;
    activation_callback(first,identity);
    activation_callback(server_session_interface_00538ac0(),identity);
    activation_callback(nr::physics::race_interface_00538ae0(),identity);
    activation_callback(server_simulation_interface_00538ad0(),identity);
    for (std::uint32_t index=0;index<26;++index) activation_callback(server_named_interface_00538af0(index),identity);
}
}
#pragma runtime_checks("", restore)

// === src/core/game_server_model_prepare_weights.cpp ===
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

// NR2003.exe 004F74B0, 391 code bytes.
void __thiscall ModelPreparationWeights::reset_004f74b0() {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    auto coeff = [](unsigned offset) -> float {
        return *reinterpret_cast<const volatile float*>(
            reinterpret_cast<const std::uint8_t*>(coefficient_records_0074aa70) + offset);
    };
    for (std::int32_t row = 8; row >= 0; --row) {
        (void)sample_004f6e10(model_sample_indices_00748524[row], 1);
    }
    const auto mode = nr::physics::race_mode_005099b0();
    if (mode >= 5 && mode <= 6) {
        const double delta = static_cast<double>(server_packet_field<float>(model, 0x5c)) - track_one_006e97d8;
        server_packet_field<float>(model, 0x124) = static_cast<float>(delta * coeff(driver_qualifying_to_traction_circle) + track_one_006e97d8);
        server_packet_field<float>(model, 0x11c) = static_cast<float>(delta * coeff(driver_qualifying_to_aero_drag) + track_one_006e97d8);
        server_packet_field<float>(model, 0x120) = static_cast<float>(delta * coeff(driver_qualifying_to_engine_power) + track_one_006e97d8);
    } else {
        server_packet_field<std::uint32_t>(model, 0x124) = 0x3F800000u;
        server_packet_field<std::uint32_t>(model, 0x11C) = 0x3F800000u;
        server_packet_field<std::uint32_t>(model, 0x120) = 0x3F800000u;
    }
    switch (server_packet_field<std::uint32_t>(model_weight_selection_00bdbd00, 0)) {
    case 5:
        server_packet_field<float>(model, 0x128) = static_cast<float>(
            (static_cast<double>(server_packet_field<float>(model, 0x68)) - track_one_006e97d8)
            * coeff(driver_roadcourse_to_traction_circle) + track_one_006e97d8);
        break;
    case 0:
        server_packet_field<float>(model, 0x128) = static_cast<float>(
            (static_cast<double>(server_packet_field<float>(model, 0x74)) - track_one_006e97d8)
            * coeff(driver_shorttrack_to_traction_circle) + track_one_006e97d8);
        break;
    case 1: case 2: case 3:
        server_packet_field<float>(model, 0x128) = static_cast<float>(
            (static_cast<double>(server_packet_field<float>(model, 0x80)) - track_one_006e97d8)
            * coeff(driver_speedway_to_traction_circle) + track_one_006e97d8);
        break;
    case 4:
        server_packet_field<float>(model, 0x128) = static_cast<float>(
            (static_cast<double>(server_packet_field<float>(model, 0x8c)) - track_one_006e97d8)
            * coeff(driver_superspeedway_to_traction_circle) + track_one_006e97d8);
        break;
    default:
        server_packet_field<std::uint32_t>(model, 0x128) = 0x3F800000u;
    }
    server_packet_field<std::uint32_t>(model, 0x158) = 0;
    server_packet_field<std::uint32_t>(model, 0x15C) = 0;
    server_packet_field<std::uint32_t>(model, 0x160) = 0;
    server_packet_field<std::uint32_t>(model, 0x164) = 0;
    server_packet_field<std::uint32_t>(model, 0x168) = 0;
    const double base_factor = track_one_006e97d8
        - (static_cast<double>(server_packet_field<float>(model, 0xbc)) - track_one_006e97d8)
        * static_cast<double>(audio_fade_threshold_006f3e30);
    for (std::uint32_t row = 0; row < 13; ++row) {
        const float baseline = *reinterpret_cast<const volatile float*>(model_weight_baselines_00748554 + row);
        server_packet_field<float>(model, 0xE4u + row * 4u) = static_cast<float>(base_factor * baseline);
    }
    server_packet_field<std::uint32_t>(model, 0x198) = 0;
    finalize_004f6e90();
}
}
