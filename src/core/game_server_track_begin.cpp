#include "game_server_track_updates.h"
#include "x87_integer.h"
#include "x87_trig.h"
#include "physics/coefficient_table.h"

#pragma STDC FENV_ACCESS ON

namespace nr2003::core {
// NR2003.exe 0050F1C0, 275 bytes.
void __cdecl begin_session_track_0050f1c0() {
    *reinterpret_cast<volatile std::uint8_t*>(track_target_pending_00bd79b8) = 0;
    auto* configuration = static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
    const std::int32_t value = (server_packet_field<std::uint8_t>(configuration, 0x50) & 4) != 0
        ? server_packet_field<std::uint8_t>(configuration, 0x64) >> 1
        : server_packet_field<std::uint8_t>(configuration, 0x5F);
    const auto& percent_scale = reinterpret_cast<const volatile float&>(menus::audio_percent_scale_006ea4a4);
    const auto target = static_cast<long double>(value) * percent_scale;
    binding_copy_float(track_target_first_00748520, target);
    binding_store_float(track_target_second_0074851c, target);
    const auto mode = server_packet_field<std::uint32_t>(configuration, 0x4C);
    server_packet_field<std::uint32_t>(track_target_field_00bdaa2c, 0) = 0;
    server_packet_field<std::uint32_t>(track_target_field_00bdaa2c, 4) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(track_target_mode_00bdaa28) = (mode >> 30) & 1u;
    server_packet_field<std::uint32_t>(track_target_field_00bdaa2c, 8) = 0;
    if (nr::physics::race_mode_005099b0() == 7
        && server_packet_field<std::uint8_t>(static_cast<std::uint8_t*>(nr::physics::model_interface_00538ab0()), 0x10327) == 0)
        *reinterpret_cast<volatile std::uint32_t*>(track_target_count_00bdaa38) = static_cast<std::uint32_t>(server_session_laps_00509a00()) + 1u;
    else *reinterpret_cast<volatile std::uint32_t*>(track_target_count_00bdaa38) = 0;
    void* cursor = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&cursor)) {
        auto* model = *reinterpret_cast<SessionTrackModel* volatile*>(&cursor);
        model->prepare_00529c70(model);
    }
    if (*reinterpret_cast<volatile std::uint8_t*>(track_timer_initialized_00b9329c) == 0) {
        const auto& rate = static_cast<const volatile nr::physics::CoefficientRecord&>(
            nr::physics::coefficient_records_0074aa70[38]).value; // 0074AE10.
        const auto interval = static_cast<std::uint32_t>(binding_truncate_integer(binding_load_float(rate)));
        server_packet_field<std::uint32_t>(track_initial_timer_00b93038, 0) = interval;
        const auto previous = server_packet_field<std::uintptr_t>(track_timer_root_00b9300c, 8);
        server_packet_field<std::uintptr_t>(track_initial_timer_00b93038, 12) = previous;
        server_packet_field<std::uint8_t*>(track_secondary_timer_00b8fbe0, 12) = track_initial_timer_00b93038;
        server_packet_field<std::uint8_t*>(track_timer_root_00b9300c, 8) = track_secondary_timer_00b8fbe0;
        *reinterpret_cast<volatile std::uint8_t*>(track_timer_initialized_00b9329c) = 1;
    }
    [[clang::musttail]] return reset_track_controllers_004018d0();
}
}
