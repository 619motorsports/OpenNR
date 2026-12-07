#include "../platform/ptr32.h"
#include "game_server_model_receive.h"
#include "game_server_view_transfer.h"
#include "task_feedback.h"
#include "../network/socket_service.h"
#include "../physics/model_damage_totals.h"
#include "../physics/model_wear.h"
#include <cmath>
#include <cstdint>
#include "game_server_lobby.h"
#include <intrin.h>
#include "game_server_model_release.h"
#include "game_server_session_transition.h"
#include "network/communication.h"
#include "physics/model_wear.h"
#include "game_server_model_updates.h"
#include "game_server_session_step.h"
#include "game_server_track_step.h"
#include "model_frame_lookups.h"
#include "model_row_condition.h"
#include "random.h"
#include "vehicle_state_startup.h"
#include "../graphics/main_model_render_update.h"
#include "../menus/audio_tick.h"
#include "../network/record_controller_finish.h"
#include "../physics/damage_classification.h"
#include "../physics/damage_update.h"
#include "../physics/session_collision_contacts.h"
#include <cstring>
#include "game_server_model_prepare.h"
#include "../physics/coefficient_table.h"
#include "game_server_model_damage_adjust.h"
#include "../physics/track_coordinates.h"
#include "task_clock_math.h"
#include "task_thread.h"

#ifdef interface
#undef interface
#endif

// === src/core/game_server_model_receive_data.cpp ===
namespace nr2003::core {
// Main 007487B4, 42 bytes; next string starts at 007487DE.
char server_model_request_failed_007487b4[42] = "Client attempts auth, but sv can't start?";

// Main 004F8800.
void __cdecl receive_server_model_data_004f8800(std::uint8_t* context,
                                                std::uint32_t size,
                                                void* data) {
    if (static_cast<std::uint8_t>(game_server_view_active_0061f420()) != 0) {
        const std::int32_t index = network::context_index_005c2e10(context);
        if (!server_view_transfer_pending_00625e40(index)) {
            const std::int32_t timeout =
                network::interrupt_count_005f7cd0() + network::task_rate_005f7c50() * 120;
            server_record_field<std::int32_t>(static_cast<std::uint32_t>(index), 208) = timeout;
            if (queue_server_view_request_00625e90(index, static_cast<std::int32_t>(size), data) == 0) {
                set_game_server_record_state_00544c20(context, 1u);
                write_game_server_report_004fabc0(1u, server_model_request_failed_007487b4);
                return;
            }
        } else {
            copy_server_view_received_00625f30(index, size, data);
        }

        if (foreground_request_mode_005f8a20() != 0) {
            const auto error = static_cast<std::uint32_t>(server_error_code_0061cdf0(0x26));
            report_server_model_004f9e70(context, 2u, error, nullptr);
        }
        return;
    }

    char message[80] = {};
    const std::int32_t error = server_error_code_0061cdf0(0x12);
    network::format_network_message_00619640(message, 80, error, nullptr);
    message[79] = '\0';
    network::submit_context_transfer_005c38b0(context, 0x81u, 80u, message);
    set_game_server_record_state_00544c20(context, 1u);
}

// Main 004FA3C0.
bool __cdecl server_model_ready_004fa3c0(std::uint8_t* context) {
    const std::int32_t index = network::context_index_005c2e10(context);
    auto* const record_base =
        game_server_records_00be11a7 + static_cast<std::ptrdiff_t>(index) * 1004 - 399;
    if (record_base[0x189] != 0) {
        return true;
    }

    std::int32_t pending_laps = 0;
    const auto* const sent_laps = reinterpret_cast<const std::int32_t*>(record_base + 9);
    for (std::int32_t model_index = 0; model_index < 48; ++model_index) {
        if (pending_laps >= 0x78) {
            return false;
        }

        const auto* const model_record = nr::physics::model_records_00acca30[model_index];
        const auto* const model_context =
            *reinterpret_cast<const std::uint8_t* const*>(model_record + 0x138f);
        if (model_record[0x59b] != 0 ||
            (network::valid_context_005c2cf0(model_context) &&
             network::context_state_005c2d40(model_context) == 2)) {
            void* const iface = nr::physics::model_interface_00538ab0();
            using GetLapRecords = nr::physics::ModelLapRecords*(__thiscall*)(void*);
            auto* const lap_records =
                reinterpret_cast<GetLapRecords>((*reinterpret_cast<void***>(iface))[0x30 / 4])(iface);
            pending_laps += lap_records->lap_count_005443c0(model_index) - sent_laps[model_index];
        }
    }

    if (pending_laps < 0x78) {
        record_base[0x189] = 1;
        return true;
    }
    return false;
}
}

// === src/core/game_server_model_install.cpp ===
#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 004F5E70..004F5EEF. Capture the profile before building; read its owner only after activation.
__declspec(noinline) void __cdecl install_server_model_004f5e70(
    void* volatile profile_input, std::uint8_t* volatile owner) {
    using Word = std::uint32_t;
    const Word profile = nr::platform::ptr_to_u32(profile_input);
    const Word index = *reinterpret_cast<const volatile Word*>(profile + 0xa8u);
    const Word record = nr::platform::ptr_to_u32(nr::physics::model_records_00acca30) + index * 0x2214u;
    unsigned long scratch[58];
    build_server_model_profile_00411a50(scratch, reinterpret_cast<void*>(profile));
    __movsd(reinterpret_cast<unsigned long*>(record + 0x1235u), scratch, 57);
    *reinterpret_cast<volatile std::uint16_t*>(record + 0x1319u) =
        *reinterpret_cast<const volatile std::uint16_t*>(nr::platform::ptr_to_u32(scratch) + 228u);
    __movsd(reinterpret_cast<unsigned long*>(record + 0x1186u),
        reinterpret_cast<const unsigned long*>(profile), 43);
    *reinterpret_cast<volatile std::uint16_t*>(record + 0x1232u) =
        *reinterpret_cast<const volatile std::uint16_t*>(profile + 172u);
    *reinterpret_cast<volatile std::uint8_t*>(record + 0x1234u) =
        *reinterpret_cast<const volatile std::uint8_t*>(profile + 174u);
    activate_server_model_004f5ab0(reinterpret_cast<void*>(record), 1);
    *reinterpret_cast<volatile Word*>(record + 0x138fu) = nr::platform::ptr_to_u32(owner);
}

}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)

// === src/core/game_server_model_release.cpp ===
namespace nr2003::core {
namespace {
template<class T> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void released(void* object,std::uint32_t identity) {
    auto* table=field<void*>(object);
    using Callback=void (__fastcall*)(void*,void*,std::uint32_t);
    field<Callback>(table,0x1c)(object,nullptr,identity);
}
}

// Main 004F8C80..004F8D89, 266 bytes. The actual reason word becomes the live context cursor.
__declspec(noinline) void __cdecl release_server_model_004f8c80(std::uintptr_t,std::uint32_t) {
    auto* arguments=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* model=reinterpret_cast<void*>(arguments[0]);
    const auto reason=arguments[1];
    if (reason) field<std::uint32_t>(model,0x1393)=reason;
    auto* cursor=arguments+1;
    *cursor=0;
    while (network::next_state_context_005c2db0(reinterpret_cast<std::uint8_t**>(const_cast<std::uint32_t*>(cursor)))) {
        auto* context=reinterpret_cast<std::uint8_t*>(*cursor);
        if (network::context_state_005c2d40(context)!=2) continue;
        context=reinterpret_cast<std::uint8_t*>(*cursor);
        const auto index=static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        auto* record=reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7)+index*0x3ecu);
        if (field<void*>(record)==model) continue;
        auto bit=field<std::uint32_t>(model,0x5b2);
        field<std::uint32_t>(record,20+(bit>>5)*4u)&=~(1u<<(bit&31));
        field<std::uint32_t>(record,24)&=0xfffeffffu;
        bit=field<std::uint32_t>(model,0x5b2);
        if (!(field<std::uint32_t>(record,12+(bit>>5)*4u)&(1u<<(bit&31))))
            field<std::uint32_t>(record,12+(bit>>5)*4u)|=1u<<(bit&31);
    }
    clear_server_model_004f5ef0(model);
}

// Main 004F5EF0..004F5F39, 74 bytes. Sample the index before the interface query.
void __cdecl clear_server_model_004f5ef0(void* model) {
    auto* original=model;
    if (field<std::uint32_t>(original,4)) unlink_session_model_004f60c0(original);
    notify_model_release_00538de0(field<std::uint32_t>(original,0x122e));
    const auto index=field<std::uint32_t>(original,0x5b2);
    auto* status=static_cast<ServerModelStatus*>(nr::physics::model_interface_00538ab0());
    status->release_index_0053a550(index);
    field<std::uint8_t>(original,0x59a)=0;
    field<std::uint32_t>(original,0x138f)=0;
}

// Main 00538DE0..00538E49, 106 bytes. Capture the public identity only after the first interface query.
__declspec(noinline) void __cdecl notify_model_release_00538de0(std::uint32_t) {
    auto* argument=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    if (game_server_phase_00544e60()!=2 || game_server_phase_count_00544e90()<1) return;
    auto* first=nr::physics::model_interface_00538ab0();
    const auto identity=*argument;
    released(first,identity);
    released(server_session_interface_00538ac0(),identity);
    released(nr::physics::race_interface_00538ae0(),identity);
    released(server_simulation_interface_00538ad0(),identity);
    for (std::uint32_t index=0;index<26;++index) released(server_named_interface_00538af0(index),identity);
}

// Main 0053A550..0053A57C, 45 bytes. Keep the captured input index across the possible alias store.
void __thiscall ServerModelStatus::release_index_0053a550(std::uint32_t index) {
    const auto offset=0x28e76+index*4u;
    const auto slot=field<std::int32_t>(this,offset);
    if (slot>=0 && slot<100) field<std::uint32_t>(this,0x28f36+static_cast<std::uint32_t>(slot)*4u)=0x7f;
    field<std::uint32_t>(this,offset)=0x7ffffffe;
}
}

// === src/core/game_server_model_link.cpp ===
namespace nr2003::core {
static std::uintptr_t list_model(std::uintptr_t link) { return link ? link - 4u : 0; }
static bool list_model_less(std::uint8_t* first, std::uint8_t* second) {
    auto* left = server_packet_field<std::uint8_t*>(first, 0x5AE);
    auto* right = server_packet_field<std::uint8_t*>(second, 0x5AE);
    return server_packet_field<float>(left, 0x3C) < server_packet_field<float>(right, 0x3C);
}

// NR2003.exe 004F5FA0, 273 bytes. Native links point four bytes inside each model.
void __cdecl link_session_model_004f5fa0(void* value) {
    auto* model = static_cast<std::uint8_t*>(value);
    const auto address = reinterpret_cast<std::uintptr_t>(model);
    const auto head = *reinterpret_cast<volatile std::uintptr_t*>(server_active_model_head_00acca24);
    if (head == 0) {
        server_packet_field<std::uintptr_t>(model, 8) = address + 4u;
        server_packet_field<std::uintptr_t>(model, 4) = address ? address + 4u : 0;
        *reinterpret_cast<volatile std::uintptr_t*>(server_active_model_head_00acca24) = address;
    } else {
        auto* cursor = reinterpret_cast<std::uint8_t*>(head);
        for (;;) {
            const auto forward = server_packet_field<std::uintptr_t>(cursor, 4);
            if (list_model(forward) == head || !list_model_less(cursor, model)) break;
            cursor = reinterpret_cast<std::uint8_t*>(list_model(forward));
        }
        const auto previous = list_model(server_packet_field<std::uintptr_t>(cursor, 8));
        server_packet_field<std::uintptr_t>(model, 8) = previous ? previous + 4u : 0;
        const auto reloaded = list_model(server_packet_field<std::uintptr_t>(cursor, 8));
        server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(reloaded), 4) = address + 4u;
        server_packet_field<std::uintptr_t>(model, 4) = reinterpret_cast<std::uintptr_t>(cursor) + 4u;
        server_packet_field<std::uintptr_t>(cursor, 8) = address + 4u;
        if (reinterpret_cast<std::uintptr_t>(cursor) == *reinterpret_cast<volatile std::uintptr_t*>(server_active_model_head_00acca24)
            && !list_model_less(cursor, model))
            *reinterpret_cast<volatile std::uintptr_t*>(server_active_model_head_00acca24) = address;
    }
    auto& count = *reinterpret_cast<volatile std::uint32_t*>(server_active_model_count_00acca28);
    count = count + 1u;
    if (server_packet_field<std::uint8_t>(model, 0x59B) != 0) return;
    const auto index = server_packet_field<std::uint32_t>(model, 0x5B2);
    if (index == static_cast<std::uint32_t>(selected_server_model_0055ab00())) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(server_model_link_mode_00bebd9e) == 0) return;
    activate_bank_model_00578ec0(server_model_bank_00c74e20, nullptr, server_packet_field<std::uint32_t>(model, 0x5B2));
}

// NR2003.exe 00578EC0, 83 bytes.
std::uintptr_t __fastcall activate_bank_model_00578ec0(void* value, void*, std::uint32_t index) {
    auto* bank = static_cast<std::uint8_t*>(value);
    auto* object = server_packet_field<std::uint8_t*>(bank, 0x9870u + index * 4u);
    if (object == nullptr) {
        return server_model_selected_0055ab10(index);
    }
    if (server_packet_field<std::uint32_t>(object, 0x54) == 0) {
        auto* anchor = bank + 0x9930;
        auto* first = server_packet_field<std::uint8_t*>(anchor, 0);
        if (first != nullptr) server_packet_field<std::uint8_t*>(first, 0x54) = object + 0x50;
        first = server_packet_field<std::uint8_t*>(anchor, 0);
        server_packet_field<std::uint8_t*>(object, 0x54) = anchor;
        server_packet_field<std::uint8_t*>(object, 0x50) = first;
        server_packet_field<std::uint8_t*>(anchor, 0) = object;
    }
    object = server_packet_field<std::uint8_t*>(bank, 0x9870u + index * 4u);
    server_packet_field<std::uint8_t>(object, 0x5A) = 1;
    return reinterpret_cast<std::uintptr_t>(object);
}
}

// === src/core/game_server_model_damage_events.cpp ===
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[];
bool __cdecl in_background_005f8870();
bool __cdecl in_server_005f8890();

namespace {
float sample_random_uniform_005f56b0() {
    return static_cast<float>(reinterpret_cast<double (__cdecl*)(std::uint32_t)>(random_uniform_005f56b0)(0));
}

std::uint32_t float_bits(float v) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &v, sizeof(bits));
    return bits;
}

// Main 006F5500..006F565F (11 entries x 32 bytes): per-region damage thresholds and weights.
struct DamageRegionSpec {
    std::int32_t wheel_slot;
    std::int32_t damage_component;
    std::int32_t bank_slot;
    float min_impulse;
    float impulse_divisor;
    float detach_threshold;
    float engine_weight;
    float cooling_weight;
};

constexpr DamageRegionSpec damage_regions_006f5500[11] = {
    { 0,  2,  0,  9000.0f, 200000.0f, 1.5f, 1.0f, 0.5f},
    { 1,  3,  1,  9000.0f, 200000.0f, 1.5f, 1.0f, 0.5f},
    { 2,  4,  2,  9000.0f, 200000.0f, 1.5f, 0.6f, 1.0f},
    { 3,  5,  3,  9000.0f, 200000.0f, 1.5f, 0.6f, 1.0f},
    {-1,  6, -1, 10000.0f, 300000.0f, 1.5f, 1.0f, 0.5f},
    {-1,  1,  4, 16000.0f, 300000.0f, 1.5f, 1.0f, 0.5f},
    {-1,  0, -1, 16000.0f, 300000.0f, 2.0f, 0.6f, 1.0f},
    { 0,  9, -1,  9000.0f, 200000.0f, 1.5f, 0.8f, 0.7f},
    { 1,  8, -1,  9000.0f, 200000.0f, 1.5f, 0.8f, 0.7f},
    {-1,  7, -1, 10000.0f, 100000.0f, 1.5f, 0.6f, 1.0f},
    {-1, 10, -1,  9000.0f,  10000.0f, 1.5f, 5.0f, 0.5f},
};

// Main 006F5660..006F56B7 (11 entries x 8 bytes): secondary spill-over region and weight.
struct DamageSpillSpec {
    std::int32_t secondary_region;
    float weight;
};

constexpr DamageSpillSpec damage_spill_006f5660[11] = {
    { 4, 0.15f}, { 4, 0.15f}, {-1, 0.0f}, {-1, 0.0f},
    {-1, 0.0f},  { 4, 0.25f}, {-1, 0.0f}, {-1, 0.0f},
    {-1, 0.0f},  {-1, 0.0f},  {-1, 0.0f},
};

// Main 00549860..00549AA3: applies scaled impulse to one damage region on snapshot.
void apply_region_damage_00549860(
    std::uint32_t index, std::uint8_t* snapshot, std::uint8_t* event,
    std::uint8_t* phys_model, std::uint8_t* render_obj, std::int32_t region,
    float impulse, std::uint8_t* modified_flag, std::uint8_t* published_flag) {
    if (region < 0 || region >= 11)
        return;
    const auto& spec = damage_regions_006f5500[region];
    if (impulse <= spec.min_impulse)
        return;
    const std::int32_t comp = spec.damage_component;
    const float current = server_packet_field<float>(snapshot, 0x10u + static_cast<std::uint32_t>(comp) * 4u);
    if (current == 2.0f)
        return;

    const float delta = (1.0f / spec.impulse_divisor) * (impulse - spec.min_impulse);
    float updated = 0.0f;
    if (spec.bank_slot != -1 && render_obj != nullptr) {
        auto* const bank = server_packet_field<std::uint8_t*>(
            render_obj, 0x28u + static_cast<std::uint32_t>(spec.bank_slot) * 4u);
        if (bank != nullptr) {
            updated = server_packet_field<float>(bank, 0x3c);
            if (updated + delta > spec.detach_threshold) {
                server_packet_field<float>(bank, 0x3c) = 1.0f;
                const float factor = 1.0f - server_packet_field<float>(bank, 0x38) *
                                                server_packet_field<float>(bank, 0x20);
                server_packet_field<float>(bank, 0x24) = factor * server_packet_field<float>(bank, 0x14);
                server_packet_field<float>(bank, 0x28) = factor * server_packet_field<float>(bank, 0x18);
                server_packet_field<float>(bank, 0x2c) = factor * server_packet_field<float>(bank, 0x1c);
                reinterpret_cast<ServerBankModel*>(render_obj)->refresh_00577cb0();
                updated = 2.0f;
            }
        }
    } else {
        updated = current + delta;
        if (updated > 1.0f) {
            if (updated > spec.detach_threshold && comp != 6)
                updated = 2.0f;
            else
                updated = 1.0f;
        }
    }

    if (updated <= current)
        return;
    if (in_background_005f8870() && *published_flag == 0) {
        auto* const bg_model = server_model_interface_00562f70(index);
        network::publish_record_controller_model_00592dc0(static_cast<std::uint8_t*>(bg_model), 1);
        *published_flag = 1;
    }
    reinterpret_cast<ModelDamageState*>(snapshot)->set_indexed_value_0054b6c0(
        static_cast<std::uint32_t>(comp), float_bits(updated));
    if ((nr::physics::damage_descriptor_special_00548740(static_cast<std::uint32_t>(comp)) & 0xffu) != 0 &&
        updated == 2.0f && in_background_005f8870()) {
        auto* const bg_model = server_model_interface_00562f70(index);
        if (bg_model != nullptr && server_packet_field<std::uint32_t>(bg_model, 0x596) != 0 &&
            phys_model != nullptr) {
            float local_vec[3]{};
            float world_vec[3]{};
            nr::physics::read_damage_descriptor_vector_00548760(
                local_vec, static_cast<std::uint32_t>(comp));
            menus::transform_audio_voice_vector_005f6d20(
                world_vec, reinterpret_cast<const float*>(phys_model + 0x58), local_vec);
            (void)event;
        }
    }
    *modified_flag = 1;
}
} // namespace
const std::uint32_t server_damage_event_limit_006f5838 = 0xbe4ccccdu;

static bool damage_event_above_limit(std::uint8_t* event) {
    const float limit = *reinterpret_cast<const float*>(&server_damage_event_limit_006f5838);
    return server_packet_field<float>(event, 0x24) > limit;
}

// NR2003.exe 005490F0, 409 bytes.
void __cdecl update_session_model_packets_005490f0() {
    auto* event = *reinterpret_cast<std::uint8_t* volatile*>(server_damage_events_00bf39f0);
    while (event != nullptr) {
        auto* source = server_packet_field<std::uint8_t*>(event, 0);
        auto* owner = server_packet_field<std::uint8_t*>(source, 4);
        if (owner != nullptr) {
            const auto index = server_packet_field<std::uint32_t>(owner, 0x1A4);
            auto* model = nr::physics::get_model_record_004f5970(index);
            if (server_packet_field<std::uint8_t>(model, 0x59B) != 0) {
                auto* snapshot = nr::physics::snapshot_model_damage_00567630(index);
                const auto other = server_packet_field<std::uint32_t>(event, 0x54);
                std::uint32_t output = 0;
                std::uint8_t flag = 0;
                if (other == 0 && server_packet_field<std::uint32_t>(event, 8) == 0x11 && damage_event_above_limit(event)) {
                    auto& bits = server_packet_field<std::uint32_t>(model, 0x1D9B);
                    bits = bits | 1u;
                }
                if (update_session_damage_00549290(index, snapshot, event, &output, &flag)) {
                    auto* damage = nr::physics::get_model_damage_00567610(index);
                    nr::physics::apply_damage_conditions_0052e270(model, nullptr, reinterpret_cast<std::uintptr_t>(damage), snapshot);
                    nr::physics::restore_model_damage_00567660(index);
                }
            }
        }
        owner = server_packet_field<std::uint8_t*>(event, 0x54);
        if (owner != nullptr) {
            const auto index = server_packet_field<std::uint32_t>(owner, 0x1A4);
            auto* model = nr::physics::get_model_record_004f5970(index);
            if (server_packet_field<std::uint8_t>(model, 0x59B) != 0) {
                auto* snapshot = nr::physics::snapshot_model_damage_00567630(index);
                std::uint32_t output = 0;
                std::uint8_t flag = 0;
                if (update_session_damage_00549290(index, snapshot, event, &output, &flag)) {
                    auto* damage = nr::physics::get_model_damage_00567610(index);
                    nr::physics::apply_damage_conditions_0052e270(model, nullptr, reinterpret_cast<std::uintptr_t>(damage), snapshot);
                    nr::physics::restore_model_damage_00567660(index);
                }
            }
        }
        event = server_packet_field<std::uint8_t*>(event, 0x5C);
    }
    if (game_server_phase_00544e60() != 2 || game_server_phase_count_00544e90() != 2) return;
    auto* current = *reinterpret_cast<std::uint8_t* volatile*>(server_damage_events_00bf39f0);
    if (current != nullptr) {
        auto* free = *reinterpret_cast<std::uint8_t* volatile*>(server_damage_free_00bf09c0);
        do {
            const auto next = server_packet_field<std::uint8_t*>(current, 0x5C);
            *reinterpret_cast<std::uint8_t* volatile*>(server_damage_events_00bf39f0) = next;
            server_packet_field<std::uint8_t*>(current, 0) = free;
            free = current;
            current = *reinterpret_cast<std::uint8_t* volatile*>(server_damage_events_00bf39f0);
            *reinterpret_cast<std::uint8_t* volatile*>(server_damage_free_00bf09c0) = free;
        } while (current != nullptr);
    }
    *reinterpret_cast<volatile std::uint32_t*>(server_damage_event_count_00bf39e8) = 0;
    __stosd(reinterpret_cast<unsigned long*>(server_damage_event_slots_00bf0940), 0, 32);
    *reinterpret_cast<volatile std::uint32_t*>(server_damage_event_cursor_00bf39ec) = 0;
}

// Main 00549290..0054985D, 1,486 bytes: evaluates a collision/damage event for
// model index, updating body regions, aero/engine/oil/water damage, and pit flags.
std::uint8_t __cdecl update_session_damage_00549290(
    std::uint32_t index, void* snapshot_ptr, void* event_ptr,
    std::uint32_t* out_delay, std::uint8_t* out_severe) {
    std::uint8_t modified = 0;
    auto* const model = in_background_005f8870()
        ? static_cast<std::uint8_t*>(server_model_interface_00562f70(index))
        : static_cast<std::uint8_t*>(nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(index)));
    auto* const phys_model = model ? server_packet_field<std::uint8_t*>(model, 0x5ae) : nullptr;
    if (phys_model == nullptr)
        return 0;
    if (in_server_005f8890()) {
        auto* const rec = nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(index));
        if (rec == nullptr || server_packet_field<std::uint32_t>(rec, 0x596) == 0)
            return 0;
    }
    if (in_background_005f8870()) {
        auto* const bg = server_model_interface_00562f70(index);
        if (bg == nullptr || server_packet_field<std::uint32_t>(bg, 0x596) == 0)
            return 0;
    }

    auto* const snapshot = static_cast<std::uint8_t*>(snapshot_ptr);
    auto* const event = static_cast<std::uint8_t*>(event_ptr);
    const float mat_response = model_material_response_00579e50(
        server_packet_field<std::uint32_t>(event, 0x0c));
    const float raw_impulse = server_packet_field<float>(event, 4);
    if (out_severe != nullptr)
        *out_severe = (raw_impulse > 9000.0f) ? 1u : 0u;

    if (selected_server_model_0055ab00() == static_cast<std::int32_t>(index)) {
        auto* const other = server_packet_field<std::uint8_t*>(event, 0x54);
        if (other != nullptr) {
            const auto other_idx = server_packet_field<std::uint32_t>(other, 0x1a4);
            auto* const other_bg = server_model_interface_00562f70(other_idx);
            if (other_bg != nullptr && server_packet_field<std::uint32_t>(other_bg, 0x596) == 0)
                main_zero_state_00761000[0x00bf39f4u - 0x00761000u] = 1;
        }
    }

    const float scale = nr::physics::damage_scale_00bef700;
    if (scale == 0.0f)
        return 0;
    const float scaled_impulse = scale * raw_impulse * mat_response * 0.5f;
    if (scaled_impulse < 9000.0f)
        return 0;

    std::uint8_t* render_obj = nullptr;
    if (static_cast<std::int32_t>(index) == selected_server_model_0055ab00()) {
        render_obj = server_packet_field<std::uint8_t*>(
            main_zero_state_00761000 + (0x00c7e75cu - 0x00761000u), 0);
    } else {
        render_obj = reinterpret_cast<std::uint8_t* const*>(server_model_objects_00883500)[index];
    }

    std::int32_t region = -1;
    std::uint8_t published = 0;
    if (scaled_impulse > 9000.0f) {
        auto* const other = server_packet_field<std::uint8_t*>(event, 0x54);
        const void* contact_pos = (other != nullptr &&
                                   server_packet_field<std::uint32_t>(other, 0x1a4) == index)
                                      ? static_cast<const void*>(event + 0x28)
                                      : static_cast<const void*>(event + 0x1c);
        region = physics::locate_model_contact_region_0054a710(index, contact_pos);
        if (region == -1)
            return 0;
        apply_region_damage_00549860(index, snapshot, event, phys_model, render_obj,
                                     region, scaled_impulse, &modified, &published);
        if (region >= 0 && region < 11) {
            const auto& spill = damage_spill_006f5660[region];
            if (spill.secondary_region != -1) {
                apply_region_damage_00549860(index, snapshot, event, phys_model, render_obj,
                                             spill.secondary_region, scaled_impulse * spill.weight,
                                             &modified, &published);
            }
        }
    }

    float engine_impulse = scaled_impulse;
    float cooling_impulse = scaled_impulse;
    float aero_impulse = scaled_impulse;
    if (region >= 0 && region < 11) {
        engine_impulse = scaled_impulse * damage_regions_006f5500[region].engine_weight;
        cooling_impulse = scaled_impulse * damage_regions_006f5500[region].cooling_weight;
        aero_impulse = engine_impulse;
    }

    // Aero/chassis ratio damage (threshold 100000.0f).
    if (engine_impulse > 100000.0f) {
        const float factor = (engine_impulse - 100000.0f) * 2.2222222924028756e-06f;
        float ratio = server_packet_field<float>(snapshot, 0x58);
        ratio += sample_random_uniform_005f56b0() * factor * 0.5f + factor * 0.75f;
        if (ratio > 1.0f)
            ratio = 1.0f;
        reinterpret_cast<TrackStepDamage*>(snapshot)->set_ratio_0054b5a0(float_bits(ratio));
        modified = 1;
    }

    // Engine damage (threshold 125000.0f).
    if (cooling_impulse > 125000.0f) {
        const float chance = (cooling_impulse - 125000.0f) * 1.9999999949504854e-06f;
        float eng = server_packet_field<float>(snapshot, 0x54);
        if (chance >= sample_random_uniform_005f56b0()) {
            eng += scaled_impulse + 0.25f;
            if (eng > 1.0f)
                eng = 1.0f;
            reinterpret_cast<ModelDamageState*>(snapshot)->set_value_0054b800(float_bits(eng));
            modified = 1;
        }
        // Catastrophic engine failure (threshold 420000.0f).
        if (cooling_impulse > 420000.0f &&
            ((server_packet_field<std::uint8_t>(snapshot, 0x0f) & 1u) == 0 ||
             server_packet_field<float>(snapshot, 0x54) == 0.0f)) {
            float fail_prob = (cooling_impulse - 420000.0f) * 7.142857043618278e-07f;
            if (eng <= 0.0f)
                fail_prob *= 0.5f;
            if (fail_prob > 0.75f)
                fail_prob = 0.75f;
            if (fail_prob > sample_random_uniform_005f56b0()) {
                const float r = sample_random_uniform_005f56b0();
                const auto rate = network::task_rate_005f7c50();
                const auto delay_ticks = static_cast<std::uint32_t>(
                    static_cast<std::int32_t>(static_cast<float>(rate) * (1.0f - fail_prob) * r * r * 12.0f));
                if (out_delay != nullptr)
                    *out_delay = delay_ticks;
                nr::physics::set_damage_component_enabled_0054b7d0(snapshot, nullptr, 1u);
                reinterpret_cast<ModelDamageState*>(snapshot)->set_value_0054b800(0x3f800000u);
                modified = 1;
            }
        }
    }

    // Oil vs water cooling leak (50/50 split).
    if (sample_random_uniform_005f56b0() >= 0.5) {
        if (aero_impulse > 150000.0f) {
            const float chance = (aero_impulse - 150000.0f) * 1.9999999949504854e-06f;
            float oil = server_packet_field<float>(snapshot, 0x4c);
            if (chance >= sample_random_uniform_005f56b0()) {
                oil += cooling_impulse + 0.25f;
                if (oil > 1.0f)
                    oil = 1.0f;
                reinterpret_cast<ModelDamageState*>(snapshot)->set_value_0054b8c0(float_bits(oil));
                modified = 1;
            }
        }
    } else {
        if (aero_impulse > 125000.0f) {
            const float chance = (aero_impulse - 125000.0f) * 1.9999999949504854e-06f;
            float water = server_packet_field<float>(snapshot, 0x50);
            if (chance >= sample_random_uniform_005f56b0()) {
                water += cooling_impulse + 0.25f;
                if (water > 1.0f)
                    water = 1.0f;
                reinterpret_cast<ModelDamageState*>(snapshot)->set_value_0054b900(float_bits(water));
                modified = 1;
            }
        }
    }

    if (modified != 0)
        reinterpret_cast<VehicleAuxiliaryDamage*>(snapshot)->reset_recording_0054b4c0(1);
    return modified;
}
}

// === src/core/game_server_model_initialization.cpp ===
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
    const auto* const coeff_bytes = reinterpret_cast<const std::uint8_t*>(coefficient_records_0074aa70);
    const float prep_scalar = *reinterpret_cast<const volatile float*>(model_prepare_scalar_00b8f258);
    const float val_18c2 = static_cast<float>(
        static_cast<double>(prep_scalar) * *reinterpret_cast<const volatile float*>(coeff_bytes + 0xa0));
    server_packet_field<float>(model, 0x18c2) = val_18c2;
    server_packet_field<std::uint32_t>(model, 0x1af6) = 0x3f800000u;
    server_packet_field<std::uint32_t>(model, 0x18ca) = 0;
    server_packet_field<std::uint32_t>(model, 0x18ce) = 0;
    server_packet_field<std::uint32_t>(model, 0x18d2) = 0;
    server_packet_field<float>(model, 0x18c6) = static_cast<float>(
        -(std::sqrt(static_cast<double>(prep_scalar)) * *reinterpret_cast<const volatile float*>(coeff_bytes + 0xb8)));
    server_packet_field<std::uint32_t>(model, 0x18d6) = 0;
    server_packet_field<std::uint32_t>(model, 0x18da) = 0x3c8ce704u;
    server_packet_field<std::uint32_t>(model, 0x18de) = 0;
    const float val_1aee = static_cast<float>(
        static_cast<double>(*reinterpret_cast<const float*>(model_prepare_numerator_006e9818)) / static_cast<double>(val_18c2)
        + static_cast<double>(*reinterpret_cast<const float*>(model_prepare_bias_006f5148)));
    server_packet_field<float>(model, 0x1aee) = val_1aee;
    server_packet_field<float>(model, 0x1af2) = val_1aee;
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
    server_packet_field<std::uint32_t>(model, 0x1912) =
        *reinterpret_cast<const volatile std::uint32_t*>(coeff_bytes + 0x208);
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
    server_packet_field<std::uint32_t>(model, 0x1ada) =
        *reinterpret_cast<const volatile std::uint32_t*>(coeff_bytes + 0x238);
    server_packet_field<std::uint32_t>(model, 0x1ade) =
        *reinterpret_cast<const volatile std::uint32_t*>(coeff_bytes + 0x238);
    server_packet_field<std::uint32_t>(model, 0x1ae6) =
        *reinterpret_cast<const volatile std::uint32_t*>(coeff_bytes + 0x250);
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
    const double history = static_cast<double>(*reinterpret_cast<const volatile float*>(track_reference_00b8fa5c))
                         * static_cast<double>(*reinterpret_cast<const float*>(model_prepare_history_scale_006ed070));
    server_packet_field<float>(model, 0x2208) = static_cast<float>(history);
    server_packet_field<float>(model, 0x220c) = static_cast<float>(static_cast<double>(track_one_006e97d8) / history);
    for (std::uint32_t offset = 0; offset < 20; offset += 4)
        server_packet_field<std::uint32_t>(model, 0x21F4u + offset) = server_packet_field<std::uint32_t>(model, 0x2208);
    server_packet_field<std::uint32_t>(model, 0x2210) = 0;
}
}

// === src/core/game_server_model_prepare_state.cpp ===
namespace nr2003::core {
// Main 005A1730..005A173A. Keep the native EAX-preserving store for the reset caller.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) void __thiscall ModelPreparation::set_state_005a1730() {
    *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(this) + 0x5b6u) = 11;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

// NR2003.exe 00539880, 7 bytes.
std::uint8_t* __thiscall ModelPrepareInterface::rows_00539880() {
    return reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(this) + 0x106Cu);
}

// NR2003.exe 0053A580, 14 bytes.
std::int32_t __thiscall ModelPrepareInterface::rank_0053a580(std::uint32_t index) {
    return server_packet_field<std::int32_t>(reinterpret_cast<std::uint8_t*>(this), 0x28E76u + index * 4u);
}

// NR2003.exe 0053A590, 84 bytes.
std::int32_t __thiscall ModelPrepareInterface::find_row_0053a590(std::uint32_t index) {
    if (reinterpret_cast<ServerModelStatus*>(this)->flag_00539850() == 0) return -1;
    auto cursor = reinterpret_cast<std::uintptr_t>(rows_00539880()) + 8u;
    const auto wanted = *reinterpret_cast<volatile std::uint32_t*>(&index);
    for (std::int32_t row = 0; row < 48; ++row) {
        if (*reinterpret_cast<volatile std::uint8_t*>(cursor + 1u) == wanted) {
            const auto key = *reinterpret_cast<volatile std::uint8_t*>(cursor);
            const auto address = reinterpret_cast<std::uintptr_t>(model_prepare_keys_00acdc5a) + wanted * 0x2214u;
            if (key == *reinterpret_cast<volatile std::uint8_t*>(address)) return row;
        }
        cursor += 10u;
    }
    return -1;
}

// NR2003.exe 0052B4C0, 86 bytes.
void __thiscall ModelPreparation::reset_children_0052b4c0() {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    auto offset = 0x13C7u;
    for (std::uint32_t index = 0; index < 8; ++index) {
        server_packet_field<std::uint8_t>(model, offset + 0x44u) &= 0xEF;
        server_packet_field<std::uint32_t>(model, offset + 4u) = 0;
        server_packet_field<std::uint32_t>(model, offset) = 0;
        server_packet_field<std::uint32_t>(model, offset - 4u) = 0;
        server_packet_field<std::uint32_t>(model, offset + 8u) = 0;
        server_packet_field<std::uint32_t>(model, offset + 0xCu) = 0;
        server_packet_field<std::uint32_t>(model, offset + 0x10u) = 0;
        server_packet_field<std::uint32_t>(model, offset + 0x14u) = 0;
        server_packet_field<std::uint32_t>(model, offset + 0x18u) = 0;
        server_packet_field<std::uint32_t>(model, offset + 0x1Cu) = 0;
        server_packet_field<std::uint32_t>(model, offset + 0x20u) = 0;
        offset += 0x5Du;
    }
    server_packet_field<std::uint32_t>(model, 0x16AF) = 0;
    server_packet_field<std::uint32_t>(model, 0x16B3) = 0;
    server_packet_field<std::uint8_t>(model, 0x16B7) = 0;
    server_packet_field<std::uint8_t>(model, 0x16B8) = 1;
    server_packet_field<std::uint8_t>(model, 0x16B9) = 0;
}

// NR2003.exe 00547F90, 14 bytes.
std::uint32_t __cdecl damage_packet_state_00547f90(const void* packet) {
    return (*reinterpret_cast<const volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(packet) + 12u) >> 10) & 0x3Fu;
}
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/game_server_model_prepare_damage.cpp ===
namespace nr2003::core {
// NR2003.exe 0052E4E0, 241 bytes. The first packed-word write retains its native undefined upper bits.
void __thiscall ModelPreparation::send_damage_0052e4e0(std::uint32_t mode) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    auto event = server_packet_field<std::uint32_t>(model, 0x1CA6);
    volatile std::uint32_t packet[6];
    packet[0] = game_server_sequence_00544be0();
    const auto session = game_server_session_index_00509990();
    packet[1] = (packet[1] & 0xF0000000u) | (session & 0x0FFFFFFFu);
    const auto phase = game_server_session_mode_005099a0();
    packet[1] = (packet[1] & 0x0FFFFFFFu) ^ (phase << 28);
    const auto index = server_packet_field<std::int32_t>(model, 0x5B2);
    auto* damage = nr::physics::get_model_damage_00567610(index);
    packet[2] = server_packet_field<std::uint32_t>(damage, 0);
    packet[3] = server_packet_field<std::uint32_t>(damage, 4);
    packet[4] = server_packet_field<std::uint32_t>(damage, 8);
    packet[5] = server_packet_field<std::uint32_t>(damage, 12);
    const auto request = *reinterpret_cast<volatile std::uint32_t*>(&mode);
    auto* data = const_cast<std::uint32_t*>(packet + 2);
    if (request == 1) {
        if (event == 0 || damage_packet_state_00547f90(data) != 0) return;
    } else if (request == 2) {
        if (damage_packet_state_00547f90(data) != 0) return;
        if (event == 0) event = 0x22;
    } else {
        if (request != 3) return;
        server_packet_field<std::uint32_t>(model, 0x1CA6) = 0;
        event = 0;
    }
    adjust_model_damage_packet_00547fa0(data, event);
    auto* input = const_cast<std::uint32_t*>(packet);
    auto* receiver = static_cast<ModelDamageReceiver*>(server_simulation_interface_00538ad0());
    receiver->receive_0053eed0(input);
}
}

// === src/core/game_server_model_damage_adjust.cpp ===
namespace nr2003::core {
static bool damage_above(float (__cdecl* read)(void*), void* input, const void* limit) {
    return read(input) > *static_cast<const float*>(limit);
}

// NR2003.exe 00547FA0, 866 bytes.
void __cdecl adjust_model_damage_packet_00547fa0(void* input, std::uint32_t mode) {
    auto event = mode;
    auto* damage = static_cast<std::uint8_t*>(input);
    if (event == 0x22) {
        if ((server_packet_field<std::uint32_t>(damage, 12) & 0xFC00u) != 0) return;
        mode = 0x1Bu;
        event = 0x1B;
        volatile std::int32_t candidates[64];
        volatile std::int32_t count = 0;
        if (static_cast<std::uint8_t>(damage_complete_00548310(damage)) != 0) candidates[count++] = 4;
        if (damage_above(session_packet_value_00548360, damage, damage_selection_threshold_006ea470)) {
            candidates[count++] = 5;
            candidates[count++] = 5;
            candidates[count++] = 5;
            candidates[count++] = 7;
            candidates[count++] = 7;
            candidates[count++] = 7;
            candidates[count++] = 10;
            candidates[count++] = 10;
            candidates[count++] = 10;
            candidates[count++] = 11;
            candidates[count++] = 9;
            candidates[count++] = 6;
            candidates[count++] = 9;
            candidates[count++] = 6;
        }
        for (std::uint32_t index = 0; index < 8; ++index) {
            if (static_cast<std::uint8_t>(damage_mask_005489b0(damage, index)) != 0) {
                candidates[count++] = 8;
                break;
            }
        }
        if (static_cast<std::uint8_t>(nr::physics::damage_flag_00548420(damage)) != 0) candidates[count++] = 0x1D;
        if (damage_above(damage_component_00548790, damage, &nr::physics::track_zero_006ea454)) candidates[count++] = 12;
        if (damage_above(session_packet_value_005487f0, damage, &nr::physics::track_zero_006ea454)) candidates[count++] = 14;
        if (damage_above(session_packet_value_005488b0, damage, damage_selection_threshold_006ea470)) {
            candidates[count++] = 16;
            candidates[count++] = 15;
            candidates[count++] = 17;
        }
        if (damage_above(session_packet_value_00548850, damage, damage_selection_threshold_006ea470)) candidates[count++] = 13;
        if (damage_above(session_packet_value_00548910, damage, &nr::physics::track_zero_006ea454)) {
            candidates[count++] = 18;
            candidates[count++] = 19;
            candidates[count++] = 20;
            candidates[count++] = 21;
        }
        if (damage_above(session_packet_value_00548960, damage, &nr::physics::track_zero_006ea454)) {
            candidates[count++] = 2;
            candidates[count++] = 3;
        }
        for (std::uint32_t index = 0; index < 4; ++index) {
            const auto value = damage_pair_00548b90(damage, index);
            if (value == 3) {
                candidates[count++] = 25;
                break;
            }
            if (static_cast<std::int32_t>(value) > 0) {
                candidates[count++] = 23;
                candidates[count++] = 24;
                break;
            }
        }
        for (std::uint32_t index = 0; index < 4; ++index) {
            if (session_packet_value_00548c50(damage, index) > *reinterpret_cast<const float*>(damage_selection_threshold_006ea470)) {
                candidates[count++] = 1;
                break;
            }
        }
        for (std::uint32_t index = 0; index < 2; ++index)
            if (static_cast<std::uint8_t>(damage_pair_flag_00548ce0(damage, index)) != 0) candidates[count++] = 30;
        for (std::uint32_t index = 0; index < 4; ++index) {
            if (static_cast<std::int32_t>(damage_pair_00548bf0(damage, index)) > 1) {
                candidates[count++] = 22;
                break;
            }
        }
        if (count > 0) {
            auto selected = static_cast<std::int32_t>(
                reinterpret_cast<double (__cdecl*)(std::uint32_t)>(random_uniform_005f56b0)(0) * static_cast<double>(count));
            if (selected >= count) selected = count - 1;
            if (selected < 0) selected = 0;
            event = candidates[selected];
            if (event != 0x1B && static_cast<std::uint8_t>(damage_override_00547f50(damage)) != 0) event = 0x1A;
        } else {
            event = mode;
        }
    }
    if (event == 3) server_packet_field<std::uint32_t>(damage, 12) |= 0x08000000u;
    else if (event == 9) server_packet_field<std::uint32_t>(damage, 12) |= 0x04000000u;
    const auto previous = server_packet_field<std::uint32_t>(damage, 12);
    server_packet_field<std::uint32_t>(damage, 12) = ((event << 10) ^ previous) & 0xFC00u ^ previous;
}
}

// === src/core/game_server_model_weight_initialize.cpp ===
namespace nr2003::core {
// NR2003.exe 004F7680, 13 bytes. Copy the original FLOAT bits without a host conversion.
void __thiscall ModelPreparationWeights::set_mean_004f7680(std::uint32_t value) {
    server_packet_field<std::uint32_t>(reinterpret_cast<std::uint8_t*>(this), 0x14C) = value;
}

// Main 004F7690 reads one of 13 baseline weights.
float __thiscall ModelPreparationWeights::baseline_004f7690(std::int32_t index) {
    const auto row = static_cast<std::uint32_t>(index);
    if (row > 12) return nr::physics::track_zero_006ea454;
    return server_packet_field<float>(reinterpret_cast<std::uint8_t*>(this), 0xe4 + row * 4);
}

// NR2003.exe 004F76B0, 355 bytes. Retain late argument reads and the forward baseline copy.
void __thiscall ModelPreparationWeights::initialize_004f76b0(void* owner, std::uint32_t identity, const char* name, const char* description) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    const auto owner_bits = *reinterpret_cast<void* volatile*>(&owner);
    const auto* first = *reinterpret_cast<const char* volatile*>(&name);
    server_packet_field<std::uint32_t>(model, 0) = reinterpret_cast<std::uintptr_t>(owner_bits);
    copy_n_006c4b00(reinterpret_cast<char*>(model + 0x18), first, 16);
    const auto* second = *reinterpret_cast<const char* volatile*>(&description);
    copy_n_006c4b00(reinterpret_cast<char*>(model + 4), second, 20);
    const auto id = *reinterpret_cast<volatile std::uint32_t*>(&identity);
    server_packet_field<std::uint32_t>(model, 0x28) = id;
    server_packet_field<std::uint32_t>(model, 0x2C) = id;
    for (std::uint32_t offset = 0x38, count = 15; count != 0; --count, offset += 12) {
        server_packet_field<std::uint32_t>(model, offset - 8) = 0x3F800000u;
        server_packet_field<std::uint32_t>(model, offset - 4) = 0;
        server_packet_field<std::uint32_t>(model, offset) = 0x3F800000u;
    }
    server_packet_field<std::uint32_t>(model, 0x48) = 0x3FC00000u;
    server_packet_field<std::uint32_t>(model, 0x90) = 0x3FC00000u;
    server_packet_field<std::uint32_t>(model, 0x9C) = 0x3FC00000u;
    for (std::uint32_t row = 0; row < 13; ++row)
        server_packet_field<std::uint32_t>(model, 0xE4 + row * 4u) = model_weight_baselines_00748554[row];
    server_packet_field<std::uint32_t>(track_target_second_0074851c, 0) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x118) = 0x3FC00000u;
    server_packet_field<std::uint32_t>(model, 0x124) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x11C) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x120) = 0x3F800000u;
    for (std::uint32_t offset = 0x128; offset <= 0x144; offset += 4)
        server_packet_field<std::uint32_t>(model, offset) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x148) = 0;
    server_packet_field<std::uint32_t>(model, 0x14C) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x150) = 0x3F800000u;
    server_packet_field<std::uint32_t>(model, 0x154) = 0x3F800000u;
    for (std::uint32_t offset = 0x158; offset <= 0x198; offset += 4)
        server_packet_field<std::uint32_t>(model, offset) = 0;
    server_packet_field<std::uint32_t>(model, 0x19C) = 0x3F800000u;
}
}
