#include "game_server_discovery_advertisement.h"
#include "crt_formatted_output.h"
#include "game_main.h"
#include "game_server_configuration.h"
#include "game_server_discovery_storage.h"
#include "game_server_phases.h"
#include "game_server_track_controller.h"
#include "game_server_track_reactions.h"
#include "game_server_track_updates.h"
#include "game_server_transfer_dispatch.h"
#include "race_result_retirement.h"
#include "session_result_clock_view.h"
#include "../network/communication.h"
#include "../network/discovery_api.h"
#include "../network/discovery_startup.h"
#include "../network/discovery_ticks.h"
#include "../network/socket_port.h"
#include "../network/socket_service.h"
#include "../physics/model_lap_discovery_value.h"
#include "../physics/model_wear.h"

#include <cstdint>
#include <cstring>

namespace nr2003::core {
// Main 0074C8A4, 3 terminated bytes; no padding.
char advertisement_format_0074c8a4[3] = {0x25, 0x64, 0x00};
// Main 0074C8A8, 6 terminated bytes; no padding.
char advertisement_format_0074c8a8[6] = {0x25, 0x63, 0x25, 0x64, 0x4C, 0x00};
// Main 0074C8B0, 6 terminated bytes; no padding.
char advertisement_format_0074c8b0[6] = {0x25, 0x63, 0x25, 0x64, 0x53, 0x00};
// Main 0074C8B8, 25 terminated bytes; no padding.
char advertisement_format_0074c8b8[25] = {0x25, 0x64, 0x25, 0x63, 0x25, 0x63, 0x25, 0x63, 0x25, 0x63, 0x25, 0x63, 0x25, 0x63, 0x25, 0x63, 0x25, 0x63, 0x25, 0x63, 0x25, 0x63, 0x25, 0x63, 0x00};
// Main 0074C8D4, 9 terminated bytes; no padding.
char advertisement_format_0074c8d4[9] = {0x25, 0x30, 0x32, 0x78, 0x25, 0x30, 0x32, 0x78, 0x00};
// Main 0074C8E0, 5 terminated bytes; no padding.
char advertisement_format_0074c8e0[5] = {0x25, 0x30, 0x32, 0x78, 0x00};
// Main 0074C908, 65 terminated bytes; no padding.
char advertisement_format_0074c908[65] = {0x25, 0x73, 0x01, 0x25, 0x64, 0x01, 0x25, 0x64, 0x01, 0x25, 0x73, 0x01, 0x25, 0x73, 0x01, 0x25, 0x73, 0x01, 0x25, 0x73, 0x01, 0x25, 0x73, 0x01, 0x25, 0x64, 0x2F, 0x25, 0x64, 0x01, 0x25, 0x73, 0x01, 0x25, 0x73, 0x01, 0x25, 0x63, 0x01, 0x25, 0x64, 0x01, 0x25, 0x63, 0x25, 0x64, 0x01, 0x25, 0x63, 0x01, 0x25, 0x63, 0x01, 0x25, 0x63, 0x01, 0x25, 0x64, 0x01, 0x25, 0x73, 0x01, 0x25, 0x64, 0x00};

namespace {
double read_session_seconds() {
    return reinterpret_cast<double (__cdecl*)()>(session_seconds_005099e0)();
}

double read_model_time() {
    return reinterpret_cast<double (__cdecl*)()>(nr::physics::model_time_00509a20)();
}
} // namespace

// Main 00547360.
void __cdecl update_game_server_discovery_00547360() {
    if (network::discovery_socket_count_005cc7e0() <= 0 &&
        game_server_view_ready_0061d950() == 0) {
        return;
    }

    std::int32_t total_sockets = 0;
    std::int32_t active_mode_count = 0;
    std::int32_t connected_count = 0;
    std::uint8_t* socket_context = nullptr;
    while (network::next_socket_context_005c2d60(&socket_context)) {
        ++total_sockets;
        if (network::context_mode_005c2d20(socket_context) == 2) {
            ++active_mode_count;
        }
        if (network::context_state_005c2d40(socket_context) == 2) {
            ++connected_count;
        }
    }

    if (static_cast<std::uint8_t>(mode_0056e2b0()) != 0) {
        if (total_sockets > 0) {
            --total_sockets;
        }
        if (connected_count > 0) {
            --connected_count;
        }
    }

    if (active_mode_count <= 0) {
        return;
    }

    const std::uint16_t socket_port = network::socket_port_005c7ff0();
    const std::uint16_t discovery_port = network::discovery_port_005c6b20();

    const auto* const limits = static_cast<const std::uint8_t*>(race_result_limits_004f8f50());
    const bool has_password =
        limits[0] != '\0' && limits[0] != '/' && limits[0] != '=';
    const float difficulty_scale =
        *reinterpret_cast<const float*>(network::preparation_literal_006f0e78);
    const std::int32_t difficulty_pct = static_cast<std::int32_t>(
        *reinterpret_cast<const float*>(limits + 0x40) * difficulty_scale);

    const bool in_session =
        game_server_phase_00544e60() == 2 && game_server_phase_count_00544e90() >= 1;

    const char* track_name = nullptr;
    const char* track_dir = nullptr;
    char sessions_text[64] = {};
    char options_text[32] = {};
    std::uint32_t session_index = 0;
    char remaining_unit = ' ';
    std::int32_t remaining_value = 0;

    if (*reinterpret_cast<const std::int32_t*>(game_server_session_00bebd38 + 64) != 0) {
        track_name = reinterpret_cast<const char*>(game_server_session_00bebd38);
        track_dir = reinterpret_cast<const char*>(game_server_session_00bebd38 + 32);
        const std::int32_t session_count =
            *reinterpret_cast<const std::int32_t*>(game_server_session_00bebd38 + 103);
        format_server_discovery_sessions_005469c0(
            sessions_text, 64, session_count, game_server_session_00bebd38 + 107);
        format_server_discovery_options_00546c20(
            options_text, 32, game_server_session_00bebd38 + 68);

        if (in_session) {
            session_index = game_server_session_index_00509990();
            const std::int16_t lap_limit = *reinterpret_cast<const std::int16_t*>(
                game_server_session_00bebd38 + 109 + static_cast<std::ptrdiff_t>(session_index) * 8);
            bool used_laps = false;
            if (lap_limit != 0x7fff) {
                void* const iface = nr::physics::model_interface_00538ab0();
                using GetLapRecords = void*(__thiscall*)(void*);
                auto* const get_lap_records =
                    reinterpret_cast<GetLapRecords>((*reinterpret_cast<void***>(iface))[0x30 / 4]);
                if (get_lap_records(iface) != nullptr) {
                    remaining_unit = 'L';
                    void* const iface2 = nr::physics::model_interface_00538ab0();
                    auto* const get_lap_records2 =
                        reinterpret_cast<GetLapRecords>((*reinterpret_cast<void***>(iface2))[0x30 / 4]);
                    void* const lap_records = get_lap_records2(iface2);
                    std::uint32_t scratch = 0;
                    const auto completed = static_cast<std::int32_t>(
                        nr::physics::read_model_lap_value_005443e0(lap_records, nullptr, &scratch));
                    const std::int32_t clamped = completed < 0 ? 0 : completed;
                    remaining_value = static_cast<std::int32_t>(lap_limit) - clamped;
                    used_laps = true;
                }
            }
            if (!used_laps) {
                remaining_unit = 'S';
                const double seconds = read_session_seconds();
                const double elapsed = read_model_time();
                remaining_value = static_cast<std::int32_t>(seconds - elapsed);
                if (remaining_value < 0) {
                    remaining_value = 0;
                }
            }
        }
    } else {
        track_name = reinterpret_cast<const char*>(game_server_counter_00bef370 + 4);
        track_dir = reinterpret_cast<const char*>(game_server_counter_00bef370 + 5);
        sessions_text[0] = '\0';
        options_text[0] = '\0';
    }

    char limits_text[20] = {};
    format_server_discovery_limits_00546ea0(
        limits_text,
        0x13,
        race_result_limits_00bebdf9 + 68,
        race_result_limits_00bebdf9 + 72,
        race_result_limits_00bebdf9[76]);

    const char* host_name = reinterpret_cast<const char*>(server_model_options_00bebcc8);
    const std::int32_t host_index = network::context_index_005c2e10(game_server_context_00bef36c);
    const auto* const host_model = *reinterpret_cast<const std::uint8_t* const*>(
        game_server_records_00be11a7 + static_cast<std::ptrdiff_t>(host_index) * 1004);
    if (host_name[0] == '\0' && host_model != nullptr) {
        const auto* const alias = reinterpret_cast<const char*>(host_model + 0x11aa);
        host_name = alias[0] != '\0' ? alias : reinterpret_cast<const char*>(host_model + 0x1196);
    }

    const std::int32_t track_grip = static_cast<std::int32_t>(
        *reinterpret_cast<const float*>(track_reference_00b8fa5c) *
        *reinterpret_cast<const float*>(track_pair_grip_006f4164));

    const char limits_flag =
        static_cast<std::uint8_t>(server_configuration_limits_enabled_0056e130()) != 0 ? 'y' : 'n';
    const char dedicated_flag =
        static_cast<std::uint8_t>(mode_0056e2b0()) != 0 ? 'y' : 'n';

    char advertisement[256] = {};
    format_006c4f81(
        advertisement,
        advertisement_format_0074c908,
        product_version_005cfd92(),
        static_cast<std::uint32_t>(socket_port),
        static_cast<std::uint32_t>(discovery_port),
        host_name,
        reinterpret_cast<const char*>(server_model_options_00bebcc8 + 32),
        reinterpret_cast<const char*>(server_model_options_00bebcc8 + 16),
        track_name,
        track_dir,
        connected_count,
        total_sockets,
        sessions_text,
        options_text,
        in_session ? 'y' : 'n',
        session_index,
        remaining_unit,
        remaining_value,
        dedicated_flag,
        limits_flag,
        has_password ? 'y' : 'n',
        difficulty_pct,
        limits_text,
        track_grip);

    const auto payload_size = static_cast<std::uint32_t>(std::strlen(advertisement) + 1);
    if (network::discovery_socket_count_005cc7e0() > 0) {
        network::set_discovery_payload_005cd240(advertisement, payload_size);
    }

    if (game_server_view_ready_0061d950() != 0) {
        std::int32_t snapshot_header[3];
        snapshot_header[0] =
            *reinterpret_cast<const std::int32_t*>(game_server_session_00bebd38 + 64);
        snapshot_header[1] = in_session ? static_cast<std::int32_t>(session_index) : -1;
        snapshot_header[2] = connected_count;

        std::uint32_t locked = 0;
        if (in_session) {
            if (nr::physics::race_mode_005099b0() == 7 ||
                nr::physics::race_mode_005099b0() == 5 ||
                nr::physics::race_mode_005099b0() == 6) {
                locked = 1;
            }
        }
        publish_server_discovery_00624940(snapshot_header, advertisement, payload_size, locked);
    }
}
}
