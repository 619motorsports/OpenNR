#include "game_background.h"
#include "game_recording_startup.h"
#include "game_server_session_configure.h"
#include "game_server_track_initialize.h"
#include "game_server_track_reset_startup.h"
#include "game_telemetry_transport.h"
#include "graphics/main_model_render_selection.h"
#include "network/record_bank_insertion.h"
#include "physics/rts_custom_memory.h"
#include "network/session_transition.h"
#include "runtime/rts.h"

#include <charconv>
#include <cstdint>

namespace nr2003::server {

struct StartupBackground;
struct StartupRecords;
struct StartupInterface76a1b0;
struct StartupInterface86aea0;
struct StartupInterface7a5a08;
struct StartupInterface86ae78;
struct StartupInterface7a5968;
struct StartupPairRecord7a5830;
struct StartupPairRecord7a5cd0;
struct StartupNamedRecord7bd4a0;

extern StartupRecords* volatile records_interface_00bdfea8;
extern StartupInterface76a1b0* volatile startup_slot_00bdfeac;
extern StartupBackground* volatile background_interface_00bdfeb0;
extern StartupInterface86aea0* volatile startup_slot_00bdfeb4;
extern StartupInterface7a5a08* volatile startup_slot_00bdfeb8;
extern StartupInterface86ae78* volatile startup_slot_00bdfebc;
extern StartupPairRecord7a5830* volatile* volatile startup_slot_00bdfec0;
extern StartupPairRecord7a5cd0* volatile* volatile startup_slot_00bdfec4;
extern StartupNamedRecord7bd4a0* volatile* volatile startup_slot_00bdfecc;
extern StartupInterface7a5968* volatile startup_slot_00bdfed0;
extern std::int32_t requested_value_00b8e1d0;
extern std::int32_t active_value_00b8e1d4;
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint32_t telemetry_masks_0074cb54[3];
extern std::uint32_t car_configuration_map_00724ab8[];
extern std::uint8_t car_template_head_00726280[];
extern "C" std::uint8_t server_recording_prime_0071e908[];

std::int32_t __cdecl task_get_rate_005f7760();
void __cdecl initialize_game_task_updates_0056ee90();
void __cdecl begin_network_contexts_005c2070();
void __cdecl configure_loopback_005ce9c0();
std::int32_t __cdecl set_game_background_index_0055a640(std::int32_t index);
void __cdecl set_game_background_phase_0055a000(std::int32_t phase);
void __cdecl initialize_game_foreground_ring_0055ccb6();
void __cdecl initialize_input_profiles_00579f80();
void __cdecl clear_input_profile_filters_0057a6a0(std::uint32_t mask);
bool __cdecl attach_primary_voice_005afe80(const char* product, const char* instance);
std::uint16_t __cdecl socket_port_005c7b00();
const std::uint8_t* __cdecl background_configuration_0055a190();
std::uint32_t __cdecl initialize_recording_004fffe0(std::uint32_t, std::uint32_t);
void __cdecl format_socket_status_00619150(char*, std::int32_t, std::int32_t, const char*);

namespace {

constexpr std::uint8_t* startup_cell(std::uint32_t address) {
    return server_zero_state_00760000 + (address - 0x00760000);
}

template<class T>
volatile T& startup_value(std::uint32_t address) {
    return *reinterpret_cast<volatile T*>(startup_cell(address));
}

core::background_detail::TelemetryPeer& telemetry_peer() {
    return *reinterpret_cast<core::background_detail::TelemetryPeer*>(startup_cell(0x00e7c2f0));
}

#pragma pack(push, 1)
template<class T> struct PackedValue { T value; };
#pragma pack(pop)

} // namespace

// 0056E190 leaves the unused bytes between these fields intact.
void __cdecl initialize_session_configuration_0056e190(std::uint8_t* configuration) {
    if (!configuration) return;
    auto* const bytes = static_cast<volatile std::uint8_t*>(configuration);
    bytes[0] = 0;
    bytes[0x20] = 0;
    reinterpret_cast<volatile PackedValue<std::uint32_t>*>(configuration + 0x40)->value = 0;
    reinterpret_cast<volatile PackedValue<std::uint32_t>*>(configuration + 0x67)->value = 0;
    for (unsigned offset = 0x44; offset != 0x64; offset += 4)
        reinterpret_cast<volatile PackedValue<std::uint32_t>*>(configuration + offset)->value = 0;
    reinterpret_cast<volatile PackedValue<std::uint16_t>*>(configuration + 0x64)->value = 0;
    bytes[0x66] = 0;
}

// 00566940 sets the selection, row, and stage through 0055A1D0, 0055A1E0, and 0055A230.
void __cdecl reset_background_session_selection_00566940() {
    startup_value<std::int32_t>(0x00c05848) = -1;
    startup_value<std::int32_t>(0x00c0584c) = 0;
    startup_value<std::int32_t>(0x00c05850) = 0;
}

void __cdecl initialize_background_configuration_0055a160() {
    initialize_session_configuration_0056e190(startup_cell(0x00c0599a));
}

// Server 0055A200 reads the dword at +0x40 in the packed configuration.
std::int32_t __cdecl background_track_key_0055a200() {
    return reinterpret_cast<const volatile PackedValue<std::int32_t>*>(
        startup_cell(0x00c059da))->value;
}

// Server 0055A280 and 004233A0. Read the chassis type even when the flag masks it.
std::uint32_t __cdecl car_context_004233a0() {
    const auto* config = reinterpret_cast<const volatile PackedValue<std::uint32_t>*>(
        background_configuration_0055a190() + 0x4c);
    const auto flag = config->value & (1u << 25);
    const auto chassis_type = startup_value<std::uint32_t>(0x00870b44);
    return flag ? 0u : chassis_type;
}

// Server 00538630 reads the published recorder pointer.
std::uint8_t* background_recorder_00538630() {
    return reinterpret_cast<std::uint8_t*>(background_interface_00bdfeb0);
}

namespace {

const volatile float track_reset_range_006f5edc = 300.0f;

// Server 005A1840 calls the Server descriptor builder at 005BE550.
void __cdecl initialize_track_reset_descriptors_005a1840() {
    initialize_track_reset_descriptor_005be550(startup_cell(0x00e0a6cc), 16.0f, 0x1.921fb6p+0f, 10, 1);
    initialize_track_reset_descriptor_005be550(startup_cell(0x00e0a714), 16.0f, 0x1.921fb6p+1f, 10, 1);
    initialize_track_reset_descriptor_005be550(startup_cell(0x00e0a6b0), 1024.0f, 25.0f, 9, 0);
    const auto range = track_reset_range_006f5edc;
    initialize_track_reset_descriptor_005be550(startup_cell(0x00e0a6fc), 128.0f, range, 17, 1);
    initialize_track_reset_descriptor_005be550(startup_cell(0x00e0a730), 16.0f, 32000.0f, 10, 0);
    initialize_track_reset_descriptor_005be550(startup_cell(0x00e0a74c), 128.0f, 0x1.0c1524p-1f, 6, 1);
    initialize_track_reset_descriptor_005be550(startup_cell(0x00e0a774), 12.0f, 1.0f, 5, 0);
}

void configure_background_telemetry(const char* instance) {
    using namespace core::background_detail;
    if (!startup_value<std::uint8_t>(0x00c0721b)) return;
    auto& state = *reinterpret_cast<TelemetryState*>(startup_cell(0x00eaa2b0));
    if (!start_telemetry(state, ::productName(), instance)) return;
    std::int32_t fields[96];
    const auto count = collect_telemetry_fields(fields, telemetry_masks_0074cb54);
    publish_telemetry_fields(state, count, fields); // 005B7140.
    const std::uint8_t option = startup_value<std::uint8_t>(0x00c0721c);
    write_telemetry_command(state, 2, &option, 1); // 005B70F0.
    const std::uint8_t active = 1;
    write_telemetry_command(state, 0, &active, 1); // 005B71E0.
    // 0055CE80 clears the initial record and pending marks.
    std::memset(startup_cell(0x00c05540), 0, 0xa5);
    startup_value<std::uint8_t>(0x00c06842) = 0;
    startup_value<std::uint8_t>(0x00c065c8) = 0;
}

void insert_startup_record(const std::uint8_t* source, std::uint32_t bytes) {
    network::insert_outer_record_bank_00540690(background_recorder_00538630(), nullptr, 0, source, bytes, 1);
}

std::uint32_t default_recording_capacity_004fffb0() {
    const auto physical = ::memTotalPhysical();
    if (physical > 0x5a00000u) return ((physical - 0x5a00000u) >> 1) + 0x800000u;
    return ::memTotalPhysical() < 0x4800000u ? 0x100000u : 0x800000u;
}

std::uint32_t allocate_background_recording_004fff40() {
    const auto available = nr::physics::rts_memory_available_1000c410(15, nullptr);
    const auto requested = static_cast<volatile std::int32_t&>(requested_value_00b8e1d0);
    if (requested > 0)
        return initialize_recording_004fffe0(static_cast<std::uint32_t>(requested) << 10, 0);
    const auto configured = static_cast<volatile std::int32_t&>(active_value_00b8e1d4);
    if (configured > 0)
        return initialize_recording_004fffe0(static_cast<std::uint32_t>(configured) << 10, 0);
    const auto capacity = available > default_recording_capacity_004fffb0()
        ? available : default_recording_capacity_004fffb0();
    return initialize_recording_004fffe0(capacity, 1);
}

void initialize_background_interfaces_00538b40() {
    const auto initialize = [](void* receiver) {
        auto* const table = *reinterpret_cast<void* const* volatile*>(receiver);
        reinterpret_cast<void (__fastcall*)(void*, const void*)>(table[0])(receiver, table);
    };
    initialize(records_interface_00bdfea8);
    initialize(startup_slot_00bdfeac);
    initialize(startup_slot_00bdfeb4);
    initialize(startup_slot_00bdfeb8);
    initialize(startup_slot_00bdfebc);
    initialize(background_interface_00bdfeb0);
    initialize(startup_slot_00bdfed0);
    const auto initialize_list = [&](auto& slot, unsigned count) {
        for (unsigned index = 0; index != count; ++index) {
            auto* const object = reinterpret_cast<std::uint8_t*>(slot[index]);
            reinterpret_cast<volatile PackedValue<std::uint32_t>*>(object + 0x24)->value = index;
            initialize(slot[index]);
        }
    };
    initialize_list(startup_slot_00bdfec0, 2);
    initialize_list(startup_slot_00bdfec4, 2);
    initialize_list(startup_slot_00bdfecc, 26);
}

} // namespace

// Server 0055A340.
std::uint32_t __cdecl prepare_background_models_0055a340() {
    if (!allocate_background_recording_004fff40()) {
        char text[0x20];
        format_socket_status_00619150(text, sizeof text, 0x7d4, nullptr);
        reinterpret_cast<messageQueue*>(startup_cell(0x00c0585c))->write(2, text);
        return 0;
    }

    reinterpret_cast<ServerSessionConfiguration*>(startup_cell(0x00e0a798))
        ->apply_005a3710(background_configuration_0055a190());
    auto* const transition = static_cast<RecordingTransition*>(active_model_transition_0055a120());
    auto* model = model_render_record_00562a80(selected_model_index_0055a610());
    transition->initialize_00568530(
        reinterpret_cast<std::uintptr_t>(startup_cell(0x00c077d8)), reinterpret_cast<std::uintptr_t>(model), 1);
    model = model_render_record_00562a80(selected_model_index_0055a610());
    transition->set_00568930(0x11, 0, 0.0f, reinterpret_cast<std::uintptr_t>(model));
    initialize_background_interfaces_00538b40();
    // 0057D890 is a bare return.
    return 1;
}

void __cdecl poll_game_telemetry_005b00d0() {
    core::background_detail::receive_telemetry_commands(telemetry_peer());
}

bool __cdecl telemetry_field_enabled_005b0410(std::int32_t index) {
    return core::background_detail::telemetry_field_enabled(telemetry_peer(), index);
}

bool __cdecl publish_telemetry_record_005b0490(std::uint8_t field, std::int32_t size,
                                             const void* data, bool notify) {
    return core::background_detail::send_telemetry_record(telemetry_peer(), field, size, data, notify);
}

// Server 0055CBF8..0055CCB5. The next call binds the foreground ring.
__declspec(noinline) void __cdecl initialize_server_background_core_0055cbf0() {
    const auto rate = task_get_rate_005f7760();
    startup_value<std::int32_t>(0x00c065d0) = rate;
    startup_value<std::int32_t>(0x00c06540) = 8;
    const auto signed_rate = static_cast<long double>(startup_value<std::int32_t>(0x00c065d0));
    startup_value<std::int32_t>(0x00c07090) = static_cast<std::int32_t>(static_cast<std::uint32_t>(rate) << 3);
    // Both FILD operands are signed. Store each reciprocal once, before resetting the x87 state.
    constexpr long double one_006e87d8 = 1.0L;
    startup_value<float>(0x00c06534) = static_cast<float>(one_006e87d8 / signed_rate);
    const auto scaled_rate = static_cast<long double>(startup_value<std::int32_t>(0x00c07090));
    startup_value<float>(0x00c05f64) = static_cast<float>(one_006e87d8 / scaled_rate);

    initialize_game_task_updates_0056ee90();
    begin_network_contexts_005c2070();
    configure_loopback_005ce9c0();
    startup_value<void*>(0x00c07204) = nullptr;
    core::reset_game_control_word_00567704(1, 3); // Same body as Server 00567214.
    set_game_background_index_0055a640(-1);
    set_game_background_phase_0055a000(0);
    initialize_background_configuration_0055a160();
    reset_background_session_selection_00566940();

    // 005CF7E8 calls messageQueue::init with the queue in ECX and two stack arguments.
    reinterpret_cast<messageQueue*>(startup_cell(0x00c0585c))->init(0x200, startup_cell(0x00c06248));
    reinterpret_cast<messageQueue*>(startup_cell(0x00c05878))->init(0x200, startup_cell(0x00c055e8));
    reinterpret_cast<messageQueue*>(startup_cell(0x00c05894))->init(0x200, startup_cell(0x00c06610));
    initialize_track_reset_descriptors_005a1840();
}

// Server 0055CBF0 uses the dedicated input profiles and recording banks.
void __cdecl initialize_game_background_0055cbf0() {
    initialize_server_background_core_0055cbf0();
    initialize_game_foreground_ring_0055ccb6();
    initialize_input_profiles_00579f80();
    clear_input_profile_filters_0057a6a0(0xffffffffu);

    auto* const instance = reinterpret_cast<char*>(startup_cell(0x00c06544));
    const auto* const configured = reinterpret_cast<const char*>(startup_cell(0x00c07220));
    std::memset(instance, 0, 32);
    if (configured[0] == '@' && configured[1] == '\0') {
        std::to_chars(instance, instance + 31, socket_port_005c7b00());
    } else {
        std::strncpy(instance, configured, 31);
    }
    configure_background_telemetry(instance);
    attach_primary_voice_005afe80(::productName(), instance);

    for (unsigned index = 0; index != 26; ++index)
        insert_startup_record(track_initial_banks_00733368.records[index], 0x90);
    const auto* const configuration = static_cast<volatile std::uint32_t*>(car_configuration_map_00724ab8);
    for (unsigned kind = 1; kind != 5; ++kind)
        for (unsigned index = 0; index != 6; ++index)
            insert_startup_record(reinterpret_cast<const std::uint8_t*>(configuration[kind * 6 + index]), 0x1bc);
    const auto& templates = *reinterpret_cast<const std::uint8_t* const* volatile*>(car_template_head_00726280);
    for (unsigned index = 0; index != 16; ++index) insert_startup_record(templates[index], 0x6d);

    auto* const recorder = background_recorder_00538630();
    core::background_detail::prime_recording_banks(server_recording_prime_0071e908,
        [recorder](const std::uint8_t* source, std::uint32_t bytes) {
            network::insert_outer_record_bank_00540690(recorder, nullptr, 0, source, bytes, 0);
        });
}

} // namespace nr2003::server
