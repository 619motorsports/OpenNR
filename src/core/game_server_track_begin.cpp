#include "game_server_track_updates.h"
#include "task_clock_math.h"

namespace nr2003::core {
// NR2003.exe 0050F1C0, 275 bytes.
void __cdecl begin_session_track_0050f1c0() {
    *reinterpret_cast<volatile std::uint8_t*>(track_target_pending_00bd79b8) = 0;
    auto* configuration = static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
    const std::int32_t value = (server_packet_field<std::uint8_t>(configuration, 0x50) & 4) != 0
        ? server_packet_field<std::uint8_t>(configuration, 0x64) >> 1
        : server_packet_field<std::uint8_t>(configuration, 0x5F);
    using nr2003::menus::audio_percent_scale_006ea4a4;
    __asm {
        fild value
        fmul dword ptr [audio_percent_scale_006ea4a4]
        fst dword ptr [track_target_first_00748520]
        fstp dword ptr [track_target_second_0074851c]
    }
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
        std::uint32_t interval;
        __asm {
            fld dword ptr [track_initial_rate_0074ae10]
            call ftol_006c5018
            mov interval, eax
        }
        server_packet_field<std::uint32_t>(track_initial_timer_00b93038, 0) = interval;
        const auto previous = server_packet_field<std::uintptr_t>(track_timer_root_00b9300c, 8);
        server_packet_field<std::uintptr_t>(track_initial_timer_00b93038, 12) = previous;
        server_packet_field<std::uint8_t*>(track_secondary_timer_00b8fbe0, 12) = track_initial_timer_00b93038;
        server_packet_field<std::uint8_t*>(track_timer_root_00b9300c, 8) = track_secondary_timer_00b8fbe0;
        *reinterpret_cast<volatile std::uint8_t*>(track_timer_initialized_00b9329c) = 1;
    }
    reset_track_controllers_004018d0();
}
}
