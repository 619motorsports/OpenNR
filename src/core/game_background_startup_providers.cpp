#include "background_configuration_file.h"
#include "game_background.h"
#include "game_telemetry_transport.h"
#include "game_recording_startup.h"
#include "embedded_car_interface.h"
#include "game_main.h"
#include "game_main_values.h"
#include "game_server_session_configure.h"
#include "game_server_session_initialize.h"
#include "game_server_session_transition.h"
#include "game_server_session_step.h"
#include "game_server_track_initialize.h"
#include "game_server.h"
#include "game_server_track_providers.h"
#include "game_server_track_reset_startup.h"
#include "game_server_track_updates.h"
#include "interface_startup.h"
#include "task_update_drain.h"
#include "network/loopback.h"
#include "network/record_bank_insertion.h"
#include "network/recording_lifecycle.h"
#include "network/socket_port.h"
#include "network/record_controller_phase.h"
#include "network/session_chat.h"
#include "network/session_protected_double.h"
#include "network/session_transition.h"
#include "network/socket_service.h"
#include "network/socket_startup.h"
#include "physics/rts_custom_memory.h"
#include "physics/track_coordinates.h"
#include "runtime/rts.h"

#include <charconv>

namespace nr2003::network {

// Main 0055A720. EAX retains the stored stage.
__declspec(noinline) std::int32_t __cdecl set_record_controller_stage_0055a720(std::int32_t stage) {
    static_cast<volatile std::int32_t&>(record_controller_stage_00c067e0) = stage;
    return stage;
}

} // namespace nr2003::network

namespace nr2003::core {

extern std::uint8_t main_zero_state_00761000[0x84f000];
extern volatile std::int32_t background_session_row_value_00c067dc;
extern std::uint8_t primary_voice_state_00e7d280[];
extern std::uint8_t secondary_voice_state_00eab240[];
extern std::uint8_t record_telemetry_00c081ab;
extern std::uint32_t telemetry_masks_0074daec[3];
extern "C" std::uint8_t main_recording_prime_0071f908[];

void __cdecl initialize_game_foreground_ring_0055d1b7();
void __cdecl initialize_input_profiles_0057a470();
void __cdecl clear_input_profile_filters_0057ab90(std::uint32_t mask);
bool __cdecl attach_primary_voice_005b0370(const char* product, const char* instance);

// Main 0055A650 passes the background configuration to the shared initializer.
__declspec(noinline) void __cdecl initialize_background_configuration_0055a650() {
    initialize_game_server_session_0056e680(background_track_configuration_00c0692a);
}

// Main 0055A6D0. EAX retains the stored row.
__declspec(noinline) std::int32_t __cdecl set_background_session_row_0055a6d0(std::int32_t row) {
    background_session_row_value_00c067dc = row;
    return row;
}

// Main 00566E30 resets three separate session fields in this order.
__declspec(noinline) void __cdecl reset_background_session_selection_00566e30() {
    network::set_selected_session_mode_index_0055a6c0(0xffffffffu);
    set_background_session_row_0055a6d0(0);
    network::set_record_controller_stage_0055a720(0);
}

// Main 0055D0E8..0055D1A5. The foreground ring bind begins at 0055D1A6.
__declspec(noinline) void __cdecl initialize_game_background_core_0055d0e0() {
    constexpr auto base = 0x00761000;
    auto* const state = main_zero_state_00761000;
    const auto rate = network::task_rate_005f7c50();
    *reinterpret_cast<volatile std::int32_t*>(state + (0x00c07560 - base)) = rate;
    *reinterpret_cast<volatile std::int32_t*>(state + (0x00c074d0 - base)) = 8;
    const auto signedRate = *reinterpret_cast<volatile std::int32_t*>(state + (0x00c07560 - base));
    *reinterpret_cast<volatile std::int32_t*>(state + (0x00c08020 - base)) =
        static_cast<std::int32_t>(static_cast<std::uint32_t>(rate) << 3);
    const double one = nr::physics::track_one_006e97d8;
    *reinterpret_cast<volatile float*>(state + (0x00c074c4 - base)) = static_cast<float>(one / signedRate);
    const auto scaledRate = *reinterpret_cast<volatile std::int32_t*>(state + (0x00c08020 - base));
    *reinterpret_cast<volatile float*>(state + (0x00c06ef4 - base)) = static_cast<float>(one / scaledRate);

    initialize_game_task_updates_0056f380();
    network::begin_network_contexts_005c2560();
    network::configure_loopback_005ceeb0();
    game_background_context_00c08194 = nullptr;
    reset_game_control_word_00567704(1, 3);
    set_game_background_index_0055ab30(-1);
    set_game_background_phase_0055a4f0(0);
    initialize_background_configuration_0055a650();
    reset_background_session_selection_00566e30();

    // Main 005CFCD8 imports messageQueue::init: ECX is the queue, and RET 8 removes both arguments.
    reinterpret_cast<messageQueue*>(network::client_message_queue_00c067ec)->init(
        0x200, state + (0x00c071d8 - 0x00761000));
    reinterpret_cast<messageQueue*>(network::formatted_message_queue_00c06808)->init(
        0x200, state + (0x00c06578 - 0x00761000));
    reinterpret_cast<messageQueue*>(network::message_queue_00c06824)->init(
        0x200, state + (0x00c075a0 - 0x00761000));
    initialize_track_reset_descriptors_005a1d30();
}

namespace {
background_detail::TelemetryState& telemetry_state() {
    return *reinterpret_cast<background_detail::TelemetryState*>(secondary_voice_state_00eab240);
}

background_detail::TelemetryPeer& telemetry_peer() {
    return *reinterpret_cast<background_detail::TelemetryPeer*>(primary_voice_state_00e7d280);
}
}

// Main 005B7030 / 005B7630 / 005B75E0 / 005B76D0.
bool __cdecl start_telemetry_005b7030(const char* product, const char* instance) {
    return background_detail::start_telemetry(telemetry_state(), product, instance);
}

bool __cdecl publish_telemetry_fields_005b7630(std::int32_t count, const std::int32_t* indices) {
    return background_detail::publish_telemetry_fields(telemetry_state(), count, indices);
}

bool __cdecl set_telemetry_option_005b75e0(std::uint8_t value) {
    return background_detail::write_telemetry_command(telemetry_state(), 2, &value, 1);
}

bool __cdecl start_telemetry_stream_005b76d0(std::uint8_t value) {
    return background_detail::write_telemetry_command(telemetry_state(), 0, &value, 1);
}

void __cdecl poll_game_telemetry_005b05c0() {
    background_detail::receive_telemetry_commands(telemetry_peer());
}

bool __cdecl telemetry_field_enabled_005b0900(std::int32_t index) {
    return background_detail::telemetry_field_enabled(telemetry_peer(), index);
}

bool __cdecl publish_telemetry_record_005b0980(std::uint8_t field, std::int32_t size,
                                             const void* data, bool notify) {
    return background_detail::send_telemetry_record(telemetry_peer(), field, size, data, notify);
}

namespace {

constexpr auto main_state_start = 0x00761000;

template<class T>
volatile T& main_state(unsigned address) {
    return *reinterpret_cast<volatile T*>(main_zero_state_00761000 + (address - main_state_start));
}

// 0055D370 clears the first live telemetry record and its two pending marks.
void reset_telemetry_record_0055d370() {
    std::memset(main_zero_state_00761000 + (0x00c064d0 - main_state_start), 0, 0xa5);
    main_state<std::uint8_t>(0x00c077d2) = 0;
    main_state<std::uint8_t>(0x00c07558) = 0;
}

void configure_background_telemetry(const char* instance) {
    if (!static_cast<volatile std::uint8_t&>(record_telemetry_00c081ab) ||
        !start_telemetry_005b7030(product_name_005cfd98(), instance)) return;
    std::int32_t fields[96];
    const auto count = background_detail::collect_telemetry_fields(fields, telemetry_masks_0074daec);
    publish_telemetry_fields_005b7630(count, fields);
    set_telemetry_option_005b75e0(main_state<std::uint8_t>(0x00c081ac));
    start_telemetry_stream_005b76d0(1);
    reset_telemetry_record_0055d370();
}

void insert_startup_record(const std::uint8_t* source, std::uint32_t length, std::uint32_t copied) {
    auto* const recorder = static_cast<std::uint8_t*>(server_background_interface_00538b20());
    network::insert_outer_record_bank_00540b80(recorder, nullptr, 0, source, length, copied);
}

void prime_recording_banks_00410c50() {
    auto* const recorder = static_cast<std::uint8_t*>(server_background_interface_00538b20());
    background_detail::prime_recording_banks(main_recording_prime_0071f908,
        [recorder](const std::uint8_t* source, std::uint32_t bytes) {
            network::insert_outer_record_bank_00540b80(recorder, nullptr, 0, source, bytes, 0);
        });
}

std::uint32_t default_recording_capacity_005004a0() {
    const auto physical = ::memTotalPhysical();
    if (physical > 0x5a00000u) return ((physical - 0x5a00000u) >> 1) + 0x800000u;
    return ::memTotalPhysical() < 0x4800000u ? 0x100000u : 0x800000u;
}

std::uint32_t allocate_background_recording_00500430() {
    const auto available = nr::physics::rts_memory_available_1000c410(15, nullptr);
    const auto requested = static_cast<const volatile std::int32_t*>(game_main_value_00b8f160)[0];
    if (requested > 0)
        return network::initialize_recording_005004d0(static_cast<std::uint32_t>(requested) << 10, 0);
    const auto configured = static_cast<const volatile std::int32_t*>(game_main_value_00b8f164)[0];
    if (configured > 0)
        return network::initialize_recording_005004d0(static_cast<std::uint32_t>(configured) << 10, 0);
    // The fallback reads physical memory again when the first limit wins.
    const auto capacity = available > default_recording_capacity_005004a0()
        ? available : default_recording_capacity_005004a0();
    return network::initialize_recording_005004d0(capacity, 1);
}

#pragma pack(push, 1)
struct BackgroundInterfaceIndex { std::uint32_t value; };
#pragma pack(pop)

void initialize_background_interfaces_00539030() {
    const auto initialize = [](void* receiver) {
        auto* const table = *reinterpret_cast<void* const* volatile*>(receiver);
        reinterpret_cast<void (__fastcall*)(void*, const void*)>(table[0])(receiver, table);
    };
    initialize(background_first_object_00538b00());
    initialize(background_second_object_00538b10());
    initialize(*reinterpret_cast<void* const volatile*>(startup_interface_slot_00be0e44));
    initialize(background_model_interface_00538b40());
    initialize(*reinterpret_cast<void* const volatile*>(startup_interface_slot_00be0e4c));
    initialize(server_background_interface_00538b20());
    initialize(background_auxiliary_interface_00538b60());
    const auto initialize_list = [&](auto lookup, unsigned count) {
        for (unsigned index = 0; index != count; ++index) {
            auto* const object = static_cast<std::uint8_t*>(lookup(index));
            reinterpret_cast<volatile BackgroundInterfaceIndex*>(object + 0x24)->value = index;
            initialize(lookup(index));
        }
    };
    initialize_list(background_named_interface_00538b70, 2);
    initialize_list(background_player_interface_00538b80, 2);
    initialize_list(background_record_interface_00538b90, 26);
}

} // namespace

// Main 0055A830.
std::uint32_t __cdecl prepare_background_models_0055a830() {
    if (!allocate_background_recording_00500430()) {
        char text[0x20];
        network::format_network_message_00619640(text, sizeof text, 0x7d4, nullptr);
        network::client_local_queue_0055c800()->write(2, text);
        return 0;
    }

    reinterpret_cast<ServerSessionConfiguration*>(alternate_session_engine_00e0b728)
        ->apply_005a3c00(background_configuration_0055a680());
    auto* const transition = network::default_session_transition_0055a610();
    auto* model = server_model_interface_00562f70(static_cast<std::uint32_t>(selected_server_model_0055ab00()));
    transition->initialize_00568a20(background_configuration_view_00c08768, model, 1);
    model = server_model_interface_00562f70(static_cast<std::uint32_t>(selected_server_model_0055ab00()));
    transition->set_00568e20(0x11, 0, 0.0f, model);
    initialize_background_interfaces_00539030();
    // 0057DD80 is a bare return.
    return 1;
}

// Main 0055D0E0. Queue and input setup precede telemetry, then the recorder banks.
void __cdecl initialize_game_background_0055d0e0() {
    initialize_game_background_core_0055d0e0();
    initialize_game_foreground_ring_0055d1b7();
    initialize_input_profiles_0057a470();
    clear_input_profile_filters_0057ab90(0xffffffffu);

    auto* const instance = reinterpret_cast<char*>(main_zero_state_00761000 + (0x00c074d4 - main_state_start));
    const auto* const configured = reinterpret_cast<const char*>(
        main_zero_state_00761000 + (0x00c081b0 - main_state_start));
    std::memset(instance, 0, 32);
    if (configured[0] == '@' && configured[1] == '\0') {
        std::to_chars(instance, instance + 31, network::socket_port_005c7ff0());
    } else {
        std::strncpy(instance, configured, 31);
    }
    configure_background_telemetry(instance);
    attach_primary_voice_005b0370(product_name_005cfd98(), instance);

    for (unsigned index = 0; index != 26; ++index)
        insert_startup_record(track_initial_banks_00734368.records[index], 0x90, 1);
    const auto* const configuration = static_cast<volatile std::uint32_t*>(car_configuration_map_00725ab8);
    for (unsigned kind = 1; kind != 5; ++kind)
        for (unsigned index = 0; index != 6; ++index)
            insert_startup_record(reinterpret_cast<const std::uint8_t*>(configuration[kind * 6 + index]), 0x1bc, 1);
    const auto& templates = *reinterpret_cast<const std::uint8_t* const* volatile*>(car_template_head_00727280);
    for (unsigned index = 0; index != 16; ++index)
        insert_startup_record(templates[index], 0x6d, 1);
    prime_recording_banks_00410c50();
}

} // namespace nr2003::core
