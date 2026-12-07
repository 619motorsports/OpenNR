#include "../platform/ptr32.h"
#include "game_server_session_step.h"
#include "game_background_assist_callbacks.h"
#include "game_server_frame_decode.h"
#include "game_server_session_transition.h"
#include "game_server_track_extended.h"
#include "game_server_track_frame.h"
#include "game_server_track_initialize.h"
#include "game_server_track_response.h"
#include "main_player_control_flags.h"
#include "physical_model_bank_visit.h"
#include "physical_model_contact_pass.h"
#include "race_crash_providers.h"
#include "embedded_car_interface.h"
#include "task_scheduler.h"
#include "graphics/main_model_draw_dependencies.h"
#include "network/communication.h"
#include "network/context_protocol.h"
#include "network/session_protected_double.h"
#include "menus/audio_impact_sounds.h"
#include "menus/audio_tick.h"
#include "physics/ai_blowover_aero.h"
#include "physics/model_damage_input.h"
#include "physics/model_initialize.h"
#include "physics/multibody_solver.h"
#include "physics/pit_lane_query.h"
#include "physics/track_coordinates.h"
#include "physics/track_frame.h"
#include "physics/vehicle_damage_runtime.h"
#include "physics/vehicle_forces.h"
#include <cmath>
#include <cstring>
#include <intrin.h>

namespace nr2003::network {
extern std::uint8_t model_frame_view_0074c978[];
std::uint8_t __cdecl model_frame_enabled_00551880();
std::int32_t __cdecl context_mode_005c2d20(const std::uint8_t*);
void __cdecl select_model_render_frame_00551990(void*);
void __cdecl auxiliary_quaternion_delta_005f7150(void*, const void*, const void*);
void __cdecl normalize_auxiliary_quaternion_005f6ff0(void*);
}

namespace nr::physics {
std::uint8_t* __cdecl get_model_record_004f5970(std::int32_t);
std::int32_t __cdecl check_default_model_00502460();
std::uint32_t __cdecl calculate_track_coordinates_005150fa(
    float*, float*, float*, float*, float*, float*, float*, float*,
    float*, float*, float*, float, float, std::uint32_t);
}

namespace nr2003::session_stage {
void __fastcall change_vehicle_state(void*, void*, void*);
}

namespace nr2003::menus {
extern std::uint32_t profile_input_keys_00f5cd90[];
}

namespace nr2003::graphics {
void* __cdecl model_draw_state_0051c2d0();
}

namespace nr::physics {
void __cdecl reduce_front_wheel_ffb_00554d30();
}

namespace nr2003::core {
void __cdecl set_focused_input_constant_force_005d08d0(std::int32_t, float);
bool __cdecl in_background_005f8870();
bool __cdecl primary_voice_connected_005b0540();
bool __cdecl telemetry_field_enabled_005b0900(std::int32_t);
bool __cdecl publish_telemetry_record_005b0980(std::uint8_t, std::int32_t, const void*, bool);
std::uint32_t __cdecl game_server_sequence_00544be0();
std::uint32_t __cdecl game_server_session_index_00509990();
std::uint32_t __cdecl game_server_session_mode_005099a0();
std::int32_t __cdecl game_background_phase_0055a5a0();
std::int32_t __cdecl game_background_request_0055a5c0();
std::int32_t __cdecl game_server_phase_count_00544e90();
void __cdecl publish_live_288hz_render_pose_snapshot_0055bfd0(std::uint32_t, std::uint32_t);
float __cdecl sampled_input_value_0057af30(std::int32_t);
std::uint32_t __cdecl sampled_input_is_one_0057af40(std::int32_t);
bool __cdecl input_binding_is_not_axis_0057af60(std::int32_t);
void* __cdecl server_model_packet_00592db0(void*);
extern std::uint8_t server_selected_auxiliary_00c087a8[];
extern std::uint32_t recorded_bank_step_0074fd74;
extern std::uint8_t car_query_mode_0074c97c[4];
volatile std::uint32_t steering_ffb_mode_0074c974 = 1u;
volatile std::uint32_t steering_ffb_scalar_0074c980 = 0x3db851ecu;
volatile std::uint32_t steering_ffb_scalar_0074c9a4 = 0x42a00000u;
static std::uintptr_t model_from_link(std::uintptr_t link) { return link ? link - 4u : 0; }

static void sort_session_models() {
    if (*reinterpret_cast<volatile std::int32_t*>(server_active_model_count_00acca28) <= 1) return;
    const auto first = *reinterpret_cast<volatile std::uintptr_t*>(server_active_model_head_00acca24);
    auto winner = first;
    auto* data = server_packet_field<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(first), 0x5AE);
    const auto initial_link = server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(first), 4);
    float best_distance = server_packet_field<float>(data, 0x3C);
    auto current = model_from_link(initial_link);
    do {
        auto* candidate = server_packet_field<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(current), 0x5AE);
        const float candidate_distance = server_packet_field<float>(candidate, 0x3C);
        if (best_distance > candidate_distance) {
            best_distance = candidate_distance;
            winner = current;
        }
        current = model_from_link(server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(current), 4));
    } while (current != first);
    *reinterpret_cast<volatile std::uintptr_t*>(server_active_model_head_00acca24) = winner;
    current = model_from_link(server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(winner), 4));
    current = model_from_link(server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(current), 4));
    if (current == winner) return;
    do {
        auto* model = reinterpret_cast<std::uint8_t*>(current);
        const auto next_outer = model_from_link(server_packet_field<std::uintptr_t>(model, 4));
        auto* value = server_packet_field<std::uint8_t*>(model, 0x5AE);
        const float value_distance = server_packet_field<float>(value, 0x3C);
        for (;;) {
            const auto backward = server_packet_field<std::uintptr_t>(model, 8);
            const auto previous = model_from_link(backward);
            auto* before = server_packet_field<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(previous), 0x5AE);
            if (!(server_packet_field<float>(before, 0x3C) > value_distance))
                break;
            const auto next = model_from_link(server_packet_field<std::uintptr_t>(model, 4));
            const auto previous_previous = model_from_link(server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(previous), 8));
            const auto previous_link = previous + 4u;
            const auto model_link = current + 4u;
            server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(next), 8) = previous_link;
            server_packet_field<std::uintptr_t>(model, 4) = previous_link;
            server_packet_field<std::uintptr_t>(model, 8) = previous_previous ? previous_previous + 4u : 0;
            *reinterpret_cast<volatile std::uintptr_t*>(previous_link) = next + 4u;
            server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(previous), 8) = model_link;
            server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(previous_previous), 4) = model_link;
        }
        current = next_outer;
    } while (current != *reinterpret_cast<volatile std::uintptr_t*>(server_active_model_head_00acca24));
}


static bool session_interface_due(void* object, std::uint32_t offset, const double& time) {
    const auto address = reinterpret_cast<std::uintptr_t>(object) + offset;
    return *reinterpret_cast<const volatile double*>(address) < time;
}
static void step_interface_callback(void* object, std::uint32_t slot) {
    auto* table = server_packet_field<std::uint8_t*>(static_cast<std::uint8_t*>(object), 0);
    using Callback = void (__fastcall*)(void*);
    server_packet_field<Callback>(table, slot)(object);
}

// This lower-address tail belongs to 00545E80, not another counted native function.
static void finish_session_step() {
    const double time = reinterpret_cast<double(__cdecl*)()>(&nr::physics::model_time_00509a20)();
    if (session_interface_due(server_session_interface_00538ac0(), 0x0C, time))
        step_interface_callback(server_session_interface_00538ac0(), 0x20);
    if (session_interface_due(server_named_interface_00538af0(0), 0x0C, time))
        for (std::uint32_t index = 0; index < 26; ++index) step_interface_callback(server_named_interface_00538af0(index), 0x20);
    if (session_interface_due(server_simulation_interface_00538ad0(), 0x0C, time))
        step_interface_callback(server_simulation_interface_00538ad0(), 0x20);
    if (session_interface_due(nr::physics::race_interface_00538ae0(), 0x0C, time))
        step_interface_callback(nr::physics::race_interface_00538ae0(), 0x20);
    if (session_interface_due(nr::physics::model_interface_00538ab0(), 0x0C, time))
        step_interface_callback(nr::physics::model_interface_00538ab0(), 0x20);
    if (session_interface_due(server_named_interface_00538af0(0), 0x1C, time))
        for (std::uint32_t index = 0; index < 26; ++index) step_interface_callback(server_named_interface_00538af0(index), 0x24);
    if (session_interface_due(server_simulation_interface_00538ad0(), 0x1C, time))
        step_interface_callback(server_simulation_interface_00538ad0(), 0x24);
    if (session_interface_due(nr::physics::race_interface_00538ae0(), 0x1C, time))
        step_interface_callback(nr::physics::race_interface_00538ae0(), 0x24);
    if (session_interface_due(server_session_interface_00538ac0(), 0x1C, time))
        step_interface_callback(server_session_interface_00538ac0(), 0x24);
    if (session_interface_due(nr::physics::model_interface_00538ab0(), 0x1C, time))
        step_interface_callback(nr::physics::model_interface_00538ab0(), 0x24);
}

// NR2003.exe 00545E80: 749 entry bytes plus the 365-byte tail at 00538EC0.
void __cdecl step_server_session_00545e80() {
    increment_server_ticks_00509a50();
    server_simulation_interface_00538ad0();
    const double time = reinterpret_cast<double(__cdecl*)()>(&nr::physics::model_time_00509a20)();
    const auto session = game_server_session_index_00509990();
    reinterpret_cast<ServerStepEngine*>(server_session_engine_00e0ba38)->advance_005a4cc0(session, time, server_session_track_00be0d90);
    if (*reinterpret_cast<volatile std::uint8_t*>(server_step_selected_00b8fac5)) {
        const auto first = static_cast<std::uint32_t>(selected_server_model_0055ab00());
        static_cast<ServerStepInterface*>(server_session_interface_00538ac0())->mark_model_0053b550(first);
        const auto second = static_cast<std::uint32_t>(selected_server_model_0055ab00());
        static_cast<ServerStepInterface*>(server_session_interface_00538ac0())->set_model_flag_0053b560(second, 1);
    }
    update_session_track_0050f010();
    const auto tick = server_simulation_tick_00546840();
    for (std::uint32_t index = 0; index < 48; ++index) {
        const auto step = *reinterpret_cast<volatile std::uint32_t*>(&nr::physics::model_task_step_00b32e18);
        auto* auxiliary = reinterpret_cast<ServerStepAuxiliary*>(nr::physics::model_aux_records_00b32e20[index]);
        auxiliary->advance_005a0b60(tick, step);
    }
    prepare_session_models_004facc0();
    void* cursor = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&cursor)) {
        auto* model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        reinterpret_cast<ServerStepModel*>(model + 12)->prepare_0051bfe0();
        model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        reinterpret_cast<ServerStepModel*>(model)->advance_005a1910();
        model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        const auto index = server_packet_field<std::uint32_t>(model, 0x5B2);
        auto* auxiliary = reinterpret_cast<ServerStepAuxiliary*>(reinterpret_cast<std::uintptr_t>(nr::physics::model_aux_records_00b32e20) + index * 0x32Cu);
        std::uint8_t* state;
        const auto present = auxiliary->query_state_005a13f0(&state);
        model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        if (present != 0) {
            server_packet_field<std::uint8_t*>(model, 0x5AE) = state;
            model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
            if (server_packet_field<std::uint32_t>(model, 4) == 0) link_session_model_004f5fa0(model);
        } else {
            if (server_packet_field<std::uint32_t>(model, 4) != 0) {
                unlink_session_model_004f60c0(model);
                model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
            }
            server_packet_field<std::uint32_t>(model, 0x5AE) = 0;
        }
    }
    sort_session_models();
    visit_session_models_005b2190(nr::physics::get_model_record_004f5970, nr::physics::next_enabled_model_004f5f70);
    update_session_model_packets_005490f0();
    cursor = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&cursor)) {
        auto* model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        auto* table = server_packet_field<std::uint8_t*>(model, 0);
        const auto index = server_packet_field<std::uint32_t>(model, 0x5B2);
        using Callback = void (__fastcall*)(void*);
        server_packet_field<Callback>(table, 0x10)(model);
        const auto selected = server_model_selected_0055ab10(index);
        auto* object = selected ? server_packet_field<void*>(server_model_bank_00c74e20, 0x993C)
            : server_packet_field<void*>(server_model_objects_00883500, index * 4u);
        auto* damage = nr::physics::get_model_damage_00567610(index);
        write_session_model_packet_0054b0d0(damage, object, selected ? 0 : 1);
    }
    finish_session_step();
}
}

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
extern std::uint32_t profile_input_keys_00f5cd90[];
}

namespace nr2003::core {
// Main 00555140, six bytes.
__declspec(noinline) std::uint32_t __cdecl session_contact_iteration_limit_00555140() {
    return *reinterpret_cast<volatile std::uint32_t*>(session_contact_iteration_limit_00bf6e9c);
}

// Main 005B23F0 and 005B2410, 19 bytes each. Forward the native FLOAT bits.
__declspec(noinline) void* __cdecl advance_contact_model_005b23f0(void* record) {
    return advance_car_samples_005f60c0(record,0x3b638e39u);
}
__declspec(noinline) void* __cdecl apply_contact_model_005b2410(void* record) {
    return apply_car_samples_005f6320(record,0x3b638e39u);
}

// Main 005B2190, 275 bytes. The counter is read after each limit call.
#pragma optimize("gt", on)
__declspec(noinline) std::uint32_t __cdecl visit_session_models_005b2190(
    unsigned char* (__cdecl* lookup)(int), bool (__cdecl* next)(void**)) {
    using U=std::uint32_t;
    auto& iteration=*reinterpret_cast<volatile U*>(session_contact_iteration_00e8441c);
    auto& phase=*reinterpret_cast<volatile std::uint8_t*>(session_contact_phase_00e843fc);
    begin_physical_contact_pass_005789c0(server_model_bank_00c74e20,nullptr,lookup,next);
    prepare_physical_contacts_00578a60(server_model_bank_00c74e20,nullptr);
    visit_other_model_payloads_00578e20(server_model_bank_00c74e20,nullptr,prepare_contact_model_005b22b0);
    prepare_session_contacts_00551e80();
    iteration=0;
    U limit=session_contact_iteration_limit_00555140();
    U current=iteration;
    // Record all 8 exact 288 Hz RK2 player substeps (dt = 1/288s = 0x3b638e39)
    // at full CPU speed without sleeping inside the synchronous 36 Hz task
    // scheduler callback. Sleeping here stalls suspend_background_advance_server,
    // starves the background/client thread, inflates callback_cycles, and
    // triggers pending_interrupts drops and phantom offline lag.
    const bool record_player_288hz =
        (game_server_phase_count_00544e90() == 1) &&
        (limit == 8u) &&
        !in_background_005f8870() &&
        (game_background_phase_0055a5a0() == 4) &&
        ((nr::physics::check_default_model_00502460() & 0xff) == 0) &&
        (network::model_frame_enabled_00551880() != 0u);
    while(static_cast<std::int32_t>(current)<static_cast<std::int32_t>(limit)) {
        phase=1;
        visit_other_model_payloads_00578e20(server_model_bank_00c74e20,nullptr,advance_contact_model_005b23f0);
        solve_session_contacts_005539c0();
        solve_physical_contact_links_00578da0(server_model_bank_00c74e20,nullptr);
        visit_other_model_payloads_00578e20(server_model_bank_00c74e20,nullptr,update_contact_model_005b2430);
        refresh_session_contacts_005544d0();
        phase=0;
        visit_other_model_payloads_00578e20(server_model_bank_00c74e20,nullptr,apply_contact_model_005b2410);
        apply_session_contacts_005544e0();
        apply_physical_contact_links_00578de0(server_model_bank_00c74e20,nullptr);
        visit_other_model_payloads_00578e20(server_model_bank_00c74e20,nullptr,update_contact_model_005b2430);
        refresh_session_contacts_005544d0();
        visit_other_model_payloads_00578e20(server_model_bank_00c74e20,nullptr,restore_car_samples_005f6020);
        restore_session_contacts_00554510();
        update_contact_session_models_005548d0(lookup,next);
        if (record_player_288hz) {
            publish_live_288hz_render_pose_snapshot_0055bfd0(current, limit);
        }
        const U incremented=iteration+1u;
        iteration=incremented;
        limit=session_contact_iteration_limit_00555140();
        current=iteration;
    }
    visit_other_model_payloads_00578e20(server_model_bank_00c74e20,nullptr,finish_contact_model_005b25a0);
    return finish_session_contacts_00554520();
}

namespace {
#pragma float_control(except, off, push)
#pragma float_control(precise, on)
#pragma optimize("gt", on)
__declspec(noinline) void scale_contact_model(std::uint8_t* model,std::uint8_t* payload) {
    const double input=*reinterpret_cast<const volatile float*>(payload+0x178);
    // This exact binary64 spill retains the native multiplication order.
    const volatile double factor=input*(*reinterpret_cast<const volatile float*>(contact_prepare_scale_006f73b8));
    const double first=factor;
    *reinterpret_cast<volatile float*>(model+0x1922)=static_cast<float>(first*(*reinterpret_cast<const volatile float*>(model+0x1916)));
    const double second=factor;
    *reinterpret_cast<volatile float*>(model+0x1926)=static_cast<float>(second*(*reinterpret_cast<const volatile float*>(model+0x191a)));
    const double third=factor;
    *reinterpret_cast<volatile float*>(model+0x192a)=static_cast<float>(third*(*reinterpret_cast<const volatile float*>(model+0x191e)));
}
__declspec(noinline) void calculate_contact_response(std::uint8_t* model,std::uint8_t* data,const volatile std::uint32_t* decoded) {
    const double input=*reinterpret_cast<const volatile double*>(decoded);
    const double first=input+(*reinterpret_cast<const volatile float*>(data+8));
    const double second=first+(*reinterpret_cast<const volatile float*>(contact_prepare_bias_006f73a4));
    const double third=second*(*reinterpret_cast<const volatile float*>(model+0x18b2));
    const double fourth=third*(*reinterpret_cast<const volatile float*>(data+0x18));
    *reinterpret_cast<volatile float*>(model+0x1936)=static_cast<float>(fourth*(*reinterpret_cast<const volatile float*>(contact_prepare_scale_006f73b8)));
}
#pragma float_control(pop)
}
#pragma optimize("", off)

// Main 005B22B0, 312 bytes. Read the payload home only after the server query.
__declspec(noinline) void* __cdecl prepare_contact_model_005b22b0(void*) {
    using U=std::uint32_t;
    using Query=U(__cdecl*)();
    const U server=reinterpret_cast<Query>(reinterpret_cast<std::uintptr_t>(&in_server_005f8890))();
    if(!(server&0xffu))return reinterpret_cast<void*>(server);
    auto* payload=*(reinterpret_cast<std::uint8_t* volatile*>(_AddressOfReturnAddress())+1);
    const U index=server_packet_field<U>(payload,0x1a4);
    if(static_cast<std::int32_t>(index)<0)return reinterpret_cast<void*>(index);
    auto* model=nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(index));
    if(!server_packet_field<std::uint8_t>(model,0x59b))return model;
    const U current_index=server_packet_field<U>(payload,0x1a4);
    model=nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(current_index));
    const U flags=server_packet_field<U>(model,0x139f)|0x10000000u;
    server_packet_field<U>(model,0x139f)=flags;
    scale_contact_model(model,payload);
    server_packet_field<U>(model,0x1932)=0;
    server_packet_field<U>(model,0x192e)=0;
    network::lock_protected_005f5890(model+0x524);
    const U right=server_packet_field<U>(model,0x520);
    const U left=server_packet_field<U>(model,0x518);
    volatile U decoded[2];
    for(U offset=0;offset<2;++offset) {
        const U first=*reinterpret_cast<const volatile U*>(left+offset*4u);
        const U second=*reinterpret_cast<const volatile U*>(right+offset*4u);
        decoded[offset]=first^second;
    }
    network::unlock_protected_005f58a0(model+0x524);
    auto* data=server_packet_field<std::uint8_t*>(model,0x58a);
    const U basis=server_packet_field<U>(model,0x5ae)+0x58u;
    calculate_contact_response(model,data,decoded);
    auto* output=reinterpret_cast<float*>(model+0x192e);
    const U result=menus::transform_audio_voice_vector_005f6d20(output,reinterpret_cast<float*>(basis),output);
    server_packet_field<U>(model,0x1946)=0;
    return reinterpret_cast<void*>(result);
}

// Re-enable MSVC Release optimization (under /fp:precise /Oy-) for all 288 Hz
// contact/session functions below; only prepare_contact_model_005b22b0 uses
// _AddressOfReturnAddress().
#pragma optimize("gt", on)

static const std::uint32_t contact_gravity_006f494c = 0x411ccccdu;
static const std::uint32_t contact_norm_threshold_006f73bc = 0x40c0147bu;

// Main 005B2430, 354 bytes. The visitor ignores the callback's raw EAX result.
__declspec(noinline) void* __cdecl update_contact_model_005b2430(void* record) {
    auto* payload = static_cast<std::uint8_t*>(record);
    const float vx = server_packet_field<float>(payload, 0x160);
    const float vy = server_packet_field<float>(payload, 0x164);
    const auto index = server_packet_field<std::int32_t>(payload, 0x1a4);
    const float inv_mass = server_packet_field<float>(payload, 0x188);
    const float norm_val = static_cast<float>(
        (static_cast<double>(vx) * vx + static_cast<double>(vy) * vy) * inv_mass * inv_mass);
    float gravity = 0.0f;
    std::memcpy(&gravity, &contact_gravity_006f494c, sizeof(gravity));
    server_packet_field<float>(payload, 0x168) = static_cast<float>(
        static_cast<double>(server_packet_field<float>(payload, 0x168)) -
        static_cast<double>(server_packet_field<float>(payload, 0x178)) * gravity);
    if (index < 0) return reinterpret_cast<void*>(static_cast<std::uint32_t>(index));

    auto* update_flag = reinterpret_cast<volatile std::uint32_t*>(payload + 0x19c);
    if (in_server_005f8890()) {
        const auto* model_index = reinterpret_cast<const volatile std::int32_t*>(payload + 0x1a4);
        auto* model = nr::physics::get_model_record_004f5970(*model_index);
        if (*reinterpret_cast<const volatile std::uint8_t*>(model + 0x59b)) {
            // Read each full triple before writing it: model and payload can overlap.
            float aero_f[3] = { 0.0f, 0.0f, 0.0f };
            float aero_t[3] = { 0.0f, 0.0f, 0.0f };
            auto* const veh_state = server_packet_field<std::uint8_t*>(model, 0x13a7);
            const auto state_id = veh_state ? server_packet_field<std::uint32_t>(veh_state, 8) : 0u;
            const bool is_crashing = (state_id == 1u || state_id == 2u);
            nr::physics::compute_ai_blowover_aero_wrench(
                model,
                reinterpret_cast<const float*>(payload + 0xf0),
                reinterpret_cast<const float*>(payload + 0xa4),
                reinterpret_cast<const float*>(payload + 0x124),
                aero_f, aero_t, true, 1.0f / 36.0f, !is_crashing);

            const float p0 = static_cast<float>(
                static_cast<double>(server_packet_field<float>(model, 0x1922)) +
                server_packet_field<float>(payload, 0x160) + aero_f[0]);
            const float p1 = static_cast<float>(
                static_cast<double>(server_packet_field<float>(model, 0x1926)) +
                server_packet_field<float>(payload, 0x164) + aero_f[1]);
            const float p2 = static_cast<float>(
                static_cast<double>(server_packet_field<float>(model, 0x192a)) +
                server_packet_field<float>(payload, 0x168) + aero_f[2]);
            server_packet_field<float>(payload, 0x160) = p0;
            server_packet_field<float>(payload, 0x164) = p1;
            server_packet_field<float>(payload, 0x168) = p2;

            const float q0 = static_cast<float>(
                static_cast<double>(server_packet_field<float>(model, 0x192e)) +
                server_packet_field<float>(payload, 0x16c) + aero_t[0]);
            const float q1 = static_cast<float>(
                static_cast<double>(server_packet_field<float>(model, 0x1932)) +
                server_packet_field<float>(payload, 0x170) + aero_t[1]);
            const float q2 = static_cast<float>(
                static_cast<double>(server_packet_field<float>(model, 0x1936)) +
                server_packet_field<float>(payload, 0x174) + aero_t[2]);
            server_packet_field<float>(payload, 0x16c) = q0;
            server_packet_field<float>(payload, 0x170) = q1;
            server_packet_field<float>(payload, 0x174) = q2;

            if (norm_val > server_packet_field<float>(model, 0x1946))
                server_packet_field<float>(model, 0x1946) = norm_val;
            *update_flag = 1;
            return nullptr;
        }
    }

    float norm_threshold = 0.0f;
    std::memcpy(&norm_threshold, &contact_norm_threshold_006f73bc, sizeof(norm_threshold));
    if (norm_val > norm_threshold) *update_flag = 1;
    return nullptr;
}

extern std::uint8_t main_zero_state_00761000[0x84f000];

static const std::uint32_t contact_finish_norm_threshold_006f73c0 = 0x46a8d200u;
enum : std::uint32_t { contact_crashing_descriptor_offset = 0x00bcf80c - 0x00761000 };

using network::background_count_005f7cb0;
using nr::physics::get_model_record_004f5970;
using nr::physics::model_aux_records_00b32e20;
using nr::physics::selected_model_00760b38;
using session_stage::change_vehicle_state;

// Main 005B25A0..005B26A7: finish per-model contact state and trigger crashing transition.
void* __cdecl finish_contact_model_005b25a0(void* record) {
    auto* const payload = static_cast<std::uint8_t*>(record);
    const auto idx = server_packet_field<std::int32_t>(payload, 0x1a4);
    if (idx < 0)
        return reinterpret_cast<void*>(static_cast<std::uint32_t>(idx));
    if (server_packet_field<std::uint32_t>(payload, 0x19c) == 0) {
        server_packet_field<std::uint32_t>(payload, 0x19c) = 1;
        return nullptr;
    }
    if (in_background_005f8870()) {
        const auto bg_tick = static_cast<std::uint32_t>(background_count_005f7cb0());
        const auto row_idx = server_packet_field<std::int32_t>(payload, 0x1a4);
        server_packet_field<std::uint32_t>(
            server_selected_auxiliary_00c087a8 + static_cast<std::uint32_t>(row_idx) * 0x32cu,
            0x318) = bg_tick;
        server_packet_field<std::uint32_t>(payload, 0x19c) = 1;
        return reinterpret_cast<void*>(bg_tick);
    }

    const auto fg_idx = server_packet_field<std::int32_t>(payload, 0x1a4);
    if (fg_idx >= 0) {
        auto* const candidate = get_model_record_004f5970(fg_idx);
        if (server_packet_field<std::uint8_t>(candidate, 0x59b) != 0) {
            auto* const model = get_model_record_004f5970(
                server_packet_field<std::int32_t>(payload, 0x1a4));
            float finish_threshold = 0.0f;
            std::memcpy(&finish_threshold, &contact_finish_norm_threshold_006f73c0,
                        sizeof(finish_threshold));
            if (server_packet_field<float>(model, 0x1946) > finish_threshold &&
                model != selected_model_00760b38) {
                const float power_scale =
                    *reinterpret_cast<const float*>(track_response_power_scale_006ea620);
                if (static_cast<double>(server_packet_field<std::int32_t>(model, 0x1b1a)) <
                    power_scale) {
                    server_packet_field<std::int32_t>(model, 0x1b1a) = 9;
                }
                change_vehicle_state(model, nullptr,
                                     main_zero_state_00761000 + contact_crashing_descriptor_offset);
            }
            server_packet_field<std::uint32_t>(payload, 0x19c) = 1;
            return nullptr;
        }
    }

    const auto tick = server_simulation_tick_00546840();
    const auto row_idx = server_packet_field<std::int32_t>(payload, 0x1a4);
    server_packet_field<std::uint32_t>(
        reinterpret_cast<std::uint8_t*>(model_aux_records_00b32e20) +
            static_cast<std::uint32_t>(row_idx) * 0x32cu,
        0x318) = tick;
    server_packet_field<std::uint32_t>(payload, 0x19c) = 1;
    return reinterpret_cast<void*>(tick);
}

// Main 005543F0..005544CA: publish exported player chassis pose/velocity from
// 00BF6D40..00BF6D70 into the active auxiliary pose slot (+0x164) before
// clearing the selected finish packet.
static void publish_selected_contact_pose_005543f0() {
    std::uint8_t* pose_slot = nullptr;
    const auto idx = static_cast<std::uint32_t>(selected_server_model_0055ab00());
    if (in_background_005f8870()) {
        auto* const model = static_cast<std::uint8_t*>(server_model_interface_00562f70(idx));
        if (!model || server_packet_field<std::uint32_t>(model, 4) == 0)
            return;
        pose_slot = server_selected_auxiliary_00c087a8 + idx * 0x32cu + 0x164u;
    } else {
        auto* const model = nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(idx));
        if (!model || server_packet_field<std::uint32_t>(model, 4) == 0)
            return;
        pose_slot = reinterpret_cast<std::uint8_t*>(
            reinterpret_cast<std::uintptr_t>(nr::physics::model_aux_records_00b32e20) +
            idx * 0x32cu + 0x164u);
    }
    auto* const base = main_zero_state_00761000;
    float pos[3] = {
        server_packet_field<float>(base + (0x00bf6d40u - 0x00761000u), 0),
        server_packet_field<float>(base + (0x00bf6d48u - 0x00761000u), 0),
        server_packet_field<float>(base + (0x00bf6d50u - 0x00761000u), 0),
    };
    float vel[3] = {
        server_packet_field<float>(base + (0x00bf6d44u - 0x00761000u), 0),
        server_packet_field<float>(base + (0x00bf6d4cu - 0x00761000u), 0),
        server_packet_field<float>(base + (0x00bf6d54u - 0x00761000u), 0),
    };
    forward_track_position_005f5a30(pose_slot, pos);
    write_track_quaternion_005f5a60(pose_slot, base + (0x00bf6d58u - 0x00761000u));
    set_track_velocity_005f5ac0(nr::platform::ptr_to_u32(pose_slot), vel,
                                base + (0x00bf6d68u - 0x00761000u));
}

// Main 005544D0..005544DE, 15 bytes: evaluates multi-body forces via 005B2BD0
// (compiled kernel 00E84BDC) when model frame is enabled.
void __cdecl refresh_session_contacts_005544d0() {
    if (!network::model_frame_enabled_00551880())
        return;
    nr::physics::multibody_eval_forces_005b2bd0();
}

// Main 00554510..0055451E, 15 bytes: commits multi-body state via 005B2C00
// (compiled kernel 00E84604) when model frame is enabled.
void __cdecl restore_session_contacts_00554510() {
    if (!network::model_frame_enabled_00551880())
        return;
    nr::physics::multibody_commit_state_005b2c00();
}

// Main 005544E0..0055450B, 44 bytes: executes RK2 phase 2 (005B2BE0), exports
// chassis state to 00BF6D40 (005B2CB0), publishes pose (005543F0), and clears
// the selected finish packet (00551480).
std::uint8_t* __cdecl clear_selected_finish_packet_00551480();
void __cdecl apply_session_contacts_005544e0() {
    if (!network::model_frame_enabled_00551880())
        return;
    nr::physics::multibody_step_phase2_005b2be0();
    auto* const chassis = server_packet_field<void*>(
        main_zero_state_00761000 + (0x00bf6e1cu - 0x00761000u), 0);
    if (chassis != nullptr) {
        nr::physics::multibody_export_state_005b2cb0(
            reinterpret_cast<float*>(main_zero_state_00761000 + (0x00bf6d40u - 0x00761000u)),
            chassis);
    }
    publish_selected_contact_pose_005543f0();
    clear_selected_finish_packet_00551480();
}

namespace {
std::uint8_t* step_cell(std::uint32_t va) {
    return main_zero_state_00761000 + (va - 0x00761000u);
}

std::uint32_t float_bits_step(float v) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &v, sizeof(bits));
    return bits;
}

// Main 005547A0..005548C1: builds the 0xB0-byte local physics snapshot and
// captures it into server_selected_auxiliary_00c087a8 (and model_aux_records_00b32e20
// when running in server mode).
void capture_selected_contact_state_005547a0() {
    std::uint8_t frame[0xb0]{};
    float pos[3] = {
        server_packet_field<float>(step_cell(0x00bf6d40u), 0),
        server_packet_field<float>(step_cell(0x00bf6d48u), 0),
        server_packet_field<float>(step_cell(0x00bf6d50u), 0),
    };
    float vel[3] = {
        server_packet_field<float>(step_cell(0x00bf6d44u), 0),
        server_packet_field<float>(step_cell(0x00bf6d4cu), 0),
        server_packet_field<float>(step_cell(0x00bf6d54u), 0),
    };
    forward_track_position_005f5a30(frame + 0x18, pos);
    write_track_quaternion_005f5a60(frame + 0x18, step_cell(0x00bf6d58u));
    set_track_velocity_005f5ac0(nr::platform::ptr_to_u32(frame + 0x18), vel,
                                step_cell(0x00bf6d68u));

    const auto flag = server_packet_field<std::uint32_t>(step_cell(0x00c0819cu), 0);
    const auto idx = static_cast<std::uint32_t>(selected_server_model_0055ab00());
    auto* const cli_aux = server_selected_auxiliary_00c087a8 + idx * 0x32cu;
    auto* const srv_aux = reinterpret_cast<std::uint8_t*>(
        reinterpret_cast<std::uintptr_t>(nr::physics::model_aux_records_00b32e20) + idx * 0x32cu);
    if (!in_background_005f8870()) {
        const auto tick = static_cast<std::uint32_t>(network::server_count_005f7cc0());
        reinterpret_cast<CrashFrameAuxiliary*>(cli_aux)
            ->capture_005a02b0(idx, frame + 0x18, tick, flag);
        reinterpret_cast<CrashFrameAuxiliary*>(srv_aux)
            ->capture_005a02b0(idx, frame + 0x18, tick, flag);
    } else {
        const auto tick = static_cast<std::uint32_t>(network::background_count_005f7cb0());
        reinterpret_cast<CrashFrameAuxiliary*>(cli_aux)
            ->capture_005a02b0(idx, frame + 0x18, tick, flag);
    }

    // Stock NR2003.exe 005547A0..005548C1 ONLY calls capture_005a02b0 here and lets
    // advance_005a0b60 own aux+0xcc (prev tick) and aux+0x164 (cur tick) cleanly.
    // Overwriting cli_aux+0x164 / cli_aux+0x04 every tick from the server thread raced
    // with phase_four_provider_0055bfd0's advance_005a0b60(bg_count, step) on the
    // background thread, causing the player car to ping-pong between server_count and
    // bg_count and clobbering s/d/track_z. Only seed aux+0x164/0xcc once on initial
    // spawn (before bit 0x10 has been set by advance_005a0b60).
    auto seed_aux_if_uninitialized = [&](std::uint8_t* aux) {
        if ((server_packet_field<std::uint8_t>(aux, 0x324u) & 0x10u) == 0u) {
            std::memcpy(aux + 0x164u, aux + 0x04u, 0x98u);
            std::memcpy(aux + 0x0ccu, aux + 0x04u, 0x98u);
            server_packet_field<std::uint8_t>(aux, 0x324u) =
                static_cast<std::uint8_t>(server_packet_field<std::uint8_t>(aux, 0x324u) | 0x10u);
        }
    };
    seed_aux_if_uninitialized(cli_aux);
    if (!in_background_005f8870())
        seed_aux_if_uninitialized(srv_aux);
    if (auto* const cli_mdl = static_cast<std::uint8_t*>(server_model_interface_00562f70(idx))) {
        if (server_packet_field<std::uint8_t*>(cli_mdl, 0x5ae) == nullptr)
            server_packet_field<std::uint8_t*>(cli_mdl, 0x5ae) = cli_aux + 0x164u;
    }
    if (auto* const srv_mdl = nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(idx))) {
        if (server_packet_field<std::uint8_t*>(srv_mdl, 0x5ae) == nullptr)
            server_packet_field<std::uint8_t*>(srv_mdl, 0x5ae) = srv_aux + 0x164u;
    }
}

// --- Stock NR2003.exe driver assist implementations ---
// 00552400: true when automatic shifting is active (mode 0, or default mode 1 with UI chkAutoShift=1).
bool is_auto_shift_00552400() {
    const auto mode = steering_ffb_mode_0074c974;
    return (mode == 0u) || (mode == 1u && input_automatic_shift_0072c5e8 != 0u);
}

// 005542E0: true when automatic clutch is active (mode != 3).
bool is_auto_clutch_005542e0() {
    return steering_ffb_mode_0074c974 != 3u;
}

// 00554F50: current player vehicle speed magnitude (m/s).
float player_speed_mps_00554f50() {
    const float vx = server_packet_field<float>(step_cell(0x00bf6d44u), 0);
    const float vy = server_packet_field<float>(step_cell(0x00bf6d4cu), 0);
    const float vz = server_packet_field<float>(step_cell(0x00bf6d54u), 0);
    return std::sqrt(vx * vx + vy * vy + vz * vz);
}

// 00554EE0: current rear-wheel speed magnitude (mph).
float player_wheel_speed_mph_00554ee0() {
    const float raw = server_packet_field<float>(step_cell(0x00bf6d88u), 0);
    if (raw != 0.0f)
        return std::fabs(raw * 0.6818182f);
    return player_speed_mps_00554f50() * 2.23693629f;
}

// 00552410..00552446: speed-sensitive steering linearity factor.
float steering_linearity_00552410() {
    float base = server_packet_field<float>(step_cell(0x00bf6f00u), 0);
    if (base < 0.0f) base = 0.0f;
    if (base > 1.0f) base = 1.0f;
    if (car_configuration_flag_0055a770() != 0u || get_steering_assist_00550230() > 0.0f)
        return base * 0.66f + 0.34f;
    return base;
}

// 00552450: queue upshift request in shift state machine (00BF6EA0 / 00BF63CC).
void request_shift_up_00552450() {
    const auto st = server_packet_field<std::int32_t>(step_cell(0x00bf6ea0u), 0);
    if (st == 0 || st == 3 || st == 4) {
        server_packet_field<std::int32_t>(step_cell(0x00bf63ccu), 0) = 1;
        server_packet_field<std::int32_t>(step_cell(0x00bf6e98u), 0) = 0;
    }
}

// 00552480: queue downshift request in shift state machine (00BF6EA0 / 00BF63CC).
void request_shift_dn_00552480() {
    const auto st = server_packet_field<std::int32_t>(step_cell(0x00bf6ea0u), 0);
    if (st == 0 || st == 3 || st == 4) {
        server_packet_field<std::int32_t>(step_cell(0x00bf63ccu), 0) = 5;
        server_packet_field<std::int32_t>(step_cell(0x00bf6e98u), 0) = 0;
    }
}

// 00552720..00552CF5: steering sampling with speed sensitivity, Arcade yaw damping,
// and Steering Assistance blending (00BF6F08).
float sample_steering_with_assist_00552720(float raw_r, float raw_l, bool digital_steering,
                                           float& digital_steer_state) {
    float v = player_speed_mps_00554f50();
    if (v < 0.01f) v = 0.01f;
    const float v2 = v * v;
    float yaw_abs = std::fabs(server_packet_field<float>(step_cell(0x00bf6d70u), 0));
    if (yaw_abs < 0.01f) yaw_abs = 0.01f;

    const float speed_exp = std::exp(-0.0004938272f * v2);
    const float yaw_limit = 12.25f / v;
    const float yaw_ratio = (yaw_limit < yaw_abs) ? (yaw_limit / yaw_abs) : 1.0f;
    const float arcade_yaw_scale = yaw_ratio * 0.9f + 0.1f;

    const float lin = steering_linearity_00552410() * 0.15f;
    const float steer_gain = (1.0f - lin) + lin * speed_exp;

    const float target_norm = raw_r - raw_l;
    float norm_steer = target_norm;
    if (digital_steering) {
        const float rate = (target_norm != 0.0f) ? 0.12f : 0.18f;
        if (digital_steer_state < target_norm) {
            digital_steer_state += rate;
            if (digital_steer_state > target_norm) digital_steer_state = target_norm;
        } else if (digital_steer_state > target_norm) {
            digital_steer_state -= rate;
            if (digital_steer_state < target_norm) digital_steer_state = target_norm;
        }
        norm_steer = digital_steer_state;
    } else {
        digital_steer_state = target_norm;
    }

    float player_steer = norm_steer * steer_gain;
    if (car_configuration_flag_0055a770() != 0u)
        player_steer *= arcade_yaw_scale;

    if (get_steering_assist_00550230() > 0.0f) {
        const float speed_scale = std::exp(-0.0016f * v2) * 0.7f + 0.3f;
        const float blend_exp = std::exp(-0.004444445f * v2);
        auto& filtered_in = server_packet_field<float>(step_cell(0x00bf63bcu), 0);
        if (!digital_steering) {
            filtered_in = norm_steer * speed_scale;
        } else {
            const float damp_k = 50.0f / (v + 50.0f);
            auto& vel = server_packet_field<float>(step_cell(0x00bf638cu), 0);
            const float accel = ((norm_steer * damp_k - filtered_in) * damp_k * 0.02f) -
                                (std::sqrt(damp_k) * vel * 0.22f);
            vel += accel;
            filtered_in += vel;
            if (filtered_in > 1.0f) filtered_in = 1.0f;
            else if (filtered_in < -1.0f) filtered_in = -1.0f;
        }

        // Compute track-alignment assist steering toward racing groove/centerline (00552986..00552C68).
        float assist_cmd = 0.0f;
        const auto sel = static_cast<std::uint32_t>(selected_server_model_0055ab00());
        auto* const cli_aux = server_selected_auxiliary_00c087a8 + sel * 0x32cu;
        const float cur_s = server_packet_field<float>(cli_aux + 0x164u, 0x3cu);
        const float cur_d = server_packet_field<float>(cli_aux + 0x164u, 0x40u);
        float tx = 0, ty = 0, tz = 0, adj_z = 0, nx = 0, ny = 0, nz = 1.0f, ttx = 1.0f, tty = 0, mat = 0, sec = 0;
        nr::physics::calculate_track_coordinates_005150fa(
            &tx, &ty, &tz, &adj_z, &nx, &ny, &nz, &ttx, &tty, &mat, &sec, cur_s, cur_d, 0);
        float basis[9]{};
        write_track_quaternion_matrix_005f6e40(basis, step_cell(0x00bf6d58u));
        const float fx = basis[0], fy = basis[3];
        const float cross_hdg = fx * tty - fy * ttx;
        const float dot_hdg = fx * ttx + fy * tty;
        const float hdg_err = std::atan2(cross_hdg, dot_hdg);
        const float lat_err = -cur_d * 0.15f;
        float raw_assist = (hdg_err * 0.28f + lat_err) * (1.0f - blend_exp) + filtered_in * speed_scale;
        auto& prev_assist = server_packet_field<float>(step_cell(0x00bf6388u), 0);
        prev_assist += (raw_assist - prev_assist) * 0.3f;
        assist_cmd = prev_assist;
        if (assist_cmd > 1.0f) assist_cmd = 1.0f;
        else if (assist_cmd < -1.0f) assist_cmd = -1.0f;

        const float w = steering_assist_00bf6f08;
        player_steer = (1.0f - w) * player_steer + w * assist_cmd;
    }
    return player_steer * 0.35f;
}

// 00552DF0..00553079: throttle sampling with digital ramp & Throttle/Traction Help (00550180).
float sample_throttle_with_assist_00552df0(float raw_thr, bool digital_thr, float raw_brk) {
    float prev_thr = server_packet_field<float>(step_cell(0x00bf6390u), 0);
    float target_thr = raw_thr;
    if (digital_thr) {
        server_packet_field<std::uint8_t>(step_cell(0x00bf6ebau), 0) = (raw_thr > 0.5f) ? 1u : 0u;
        if (prev_thr < raw_thr) {
            target_thr = prev_thr + 0.1f;
        } else if (prev_thr > raw_thr) {
            target_thr = prev_thr - ((raw_brk > 0.5f) ? 0.15f : 0.05f);
        } else {
            target_thr = prev_thr;
        }
        if (target_thr < 0.0f) target_thr = 0.0f;
        else if (target_thr > 1.0f) target_thr = 1.0f;
    } else {
        server_packet_field<std::uint8_t>(step_cell(0x00bf6ebau), 0) = 0u;
    }

    const auto cur_gear = *reinterpret_cast<const volatile std::int32_t*>(car_query_mode_0074c97c);
    if (get_traction_assist_00550180() != 0u && cur_gear != 1 && prev_thr <= target_thr) {
        float rl_slip = std::fabs(server_packet_field<float>(step_cell(0x00bf513eu), 0));
        float rr_slip = std::fabs(server_packet_field<float>(step_cell(0x00bf5b77u), 0));
        float rear_slip = (rr_slip > rl_slip) ? rr_slip : rl_slip;
        float v = player_speed_mps_00554f50();
        if (v < 0.01f) v = 0.01f;
        if (v < 10.0f) {
            const float out = prev_thr + 0.2f;
            return (out < target_thr) ? out : target_thr;
        }
        if (v < 25.0f)
            rear_slip *= (v - 10.0f) / 15.0f;
        float speed_blend = (25.0f - v) / 15.0f;
        if (speed_blend < 0.0f) speed_blend = 0.0f;
        const float thresh = speed_blend * 3.2f + 1.6f;
        const float err = (rear_slip > thresh)
            ? -((rear_slip - thresh) / (4.8f - thresh))
            : ((thresh - rear_slip) / thresh);
        float out = prev_thr + err * 0.0625f;
        if (out < 0.3f) out = 0.3f;
        if (out > target_thr) out = target_thr;
        return out;
    }
    return target_thr;
}

// 00553080..005534E5: brake sampling with low-speed hold, digital ramp & Braking Help (00550130).
float sample_brake_with_assist_00553080(float raw_brk, bool digital_brk, float raw_thr) {
    float prev_brk = server_packet_field<float>(step_cell(0x00bf6eacu), 0);
    float prev_thr = server_packet_field<float>(step_cell(0x00bf6390u), 0);
    const auto cur_gear = *reinterpret_cast<const volatile std::int32_t*>(car_query_mode_0074c97c);
    const float speed = player_speed_mps_00554f50();

    // Low-speed auto-hold (005530C4..0055327B) when stopped and not applying throttle.
    if (speed < 0.8f && (prev_thr < 0.2f || cur_gear == 1) && raw_brk < 0.98f) {
        const float hold = prev_brk + 0.08333334f;
        return (hold < 0.98f) ? hold : 0.98f;
    }

    float target_brk = raw_brk;
    if (digital_brk) {
        if (prev_brk < raw_brk) {
            target_brk = prev_brk + 0.08333334f;
        } else if (prev_brk > raw_brk) {
            target_brk = prev_brk - ((raw_thr > 0.5f) ? 0.125f : 0.04166667f);
        } else {
            target_brk = prev_brk;
        }
        if (target_brk < 0.0f) target_brk = 0.0f;
        else if (target_brk > 1.0f) target_brk = 1.0f;
    }

    if (get_braking_assist_00550130() != 0u && prev_brk <= target_brk) {
        if (speed <= 11.0f)
            return target_brk * 0.9f;
        const float fl = server_packet_field<float>(step_cell(0x00bf3cd4u), 0);
        const float fr = server_packet_field<float>(step_cell(0x00bf470du), 0);
        const float rl = server_packet_field<float>(step_cell(0x00bf5146u), 0);
        const float rr = server_packet_field<float>(step_cell(0x00bf5b7fu), 0);
        const float front_slip = (fr > fl) ? fr : fl;
        const float rear_slip = (rr > rl) ? rr : rl;
        float min_pos = fl;
        if (fr < min_pos && fr > 0.0f) min_pos = fr;
        if (rl < min_pos && rl > 0.0f) min_pos = rl;
        if (rr < min_pos && rr > 0.0f) min_pos = rr;
        if (min_pos < 12.5f) {
            const float d_rear = (rear_slip - 1.5f) * -0.4444444f;
            const float d_front = (front_slip - 2.1f) * -0.6060606f;
            float delta = (d_front < d_rear) ? d_front : d_rear;
            if (delta >= 0.0f)
                delta = (1.5f - rear_slip) * 0.6666667f;
            float out = prev_brk + delta * 0.125f;
            if (out < 0.3f) out = 0.3f;
            if (out > target_brk) out = target_brk;
            return out;
        }
    }
    return target_brk;
}

// 005534F0..00553535: clutch input sampling with low-speed anti-stall (1.0=engaged, 0.0=disengaged).
float sample_clutch_with_assist_005534f0() {
    if (!is_auto_shift_00552400() &&
        player_wheel_speed_mph_00554ee0() < 10.0f &&
        server_packet_field<float>(step_cell(0x00bf6390u), 0) < 0.2f) {
        return 0.0f;
    }
    float raw_clt = sampled_input_value_0057af30(4);
    if (raw_clt < 0.0f) raw_clt = 0.0f;
    if (raw_clt > 1.0f) raw_clt = 1.0f;
    return 1.0f - raw_clt;
}

// 005536B0..005539BF: stock automatic shifting logic.
void step_auto_shift_005536b0(bool shift_up_req, bool shift_dn_req) {
    if (!is_auto_shift_00552400())
        return;
    const float cur_rpm = car_packet_x87_00554f10();
    const auto g = *reinterpret_cast<const volatile std::int32_t*>(car_query_mode_0074c97c);
    const float thr = server_packet_field<float>(step_cell(0x00bf6ea4u), 0);

    if (g == 0) {
        if (shift_up_req || server_packet_field<std::int32_t>(step_cell(0x00c086e0u), 0) != 0)
            request_shift_up_00552450();
        return;
    }
    if (g == 1) {
        if (shift_dn_req) {
            request_shift_dn_00552480();
            return;
        }
        float launch_rpm = server_packet_field<float>(step_cell(0x00c53400u), 0);
        if (launch_rpm <= 100.0f) launch_rpm = 1200.0f;
        if (cur_rpm > launch_rpm && thr > 0.4f)
            request_shift_up_00552450();
        return;
    }

    auto* const ctrl = network::selected_double_controller_0051a000();
    const std::int32_t max_gear = ctrl ? (server_packet_field<std::int32_t>(ctrl, 0x444) + 1) : 5;
    const std::int32_t top_gear = (max_gear >= 2 && max_gear <= 7) ? max_gear : 5;

    if (g == 2 && cur_rpm < 500.0f && thr < 0.2f &&
        server_packet_field<std::uint8_t>(step_cell(0x00bf6ebau), 0) == 0u) {
        request_shift_dn_00552480();
        return;
    }

    static constexpr float kUpshiftMult[8] = {0.0f, 0.0f, 0.83f, 0.87f, 0.91f, 0.93f, 0.94f, 0.95f};
    float max_rpm = server_packet_field<float>(step_cell(0x00c08728u), 0);
    if (max_rpm < 1000.0f)
        max_rpm = (ctrl && server_packet_field<float>(ctrl, 0x438) > 1000.0f)
            ? server_packet_field<float>(ctrl, 0x438) : 8500.0f;
    if (g >= 2 && g < top_gear && cur_rpm > max_rpm * kUpshiftMult[g]) {
        request_shift_up_00552450();
        return;
    }
    if (g > 2) {
        float downshift_rpm = server_packet_field<float>(step_cell(0x00c533f8u + static_cast<std::uint32_t>(g) * 4u), 0);
        if (downshift_rpm <= 100.0f)
            downshift_rpm = max_rpm * 0.48f;
        if (cur_rpm <= downshift_rpm)
            request_shift_dn_00552480();
    }
}

// 00553E50..0055432F: stock shift & Auto-Clutch state machine (delay, throttle cut/blip, clutch ramp).
void step_shift_and_autoclutch_00553e50(float step_dt) {
    static float auto_thr_override = -1.0f;  // stock 0074C96C (-1.0f = inactive)
    static float auto_clt_target = 1.0f;     // stock 0074C970 (1.0f = engaged)
    static float smooth_clutch = 1.0f;       // stock 0074C9A8 (1.0f = engaged)

    auto& shift_state = server_packet_field<std::int32_t>(step_cell(0x00bf6ea0u), 0);
    auto& shift_cmd = server_packet_field<std::int32_t>(step_cell(0x00bf63ccu), 0);
    auto& shift_timer = server_packet_field<std::int32_t>(step_cell(0x00bf6e98u), 0);
    auto& target_gear = server_packet_field<std::int32_t>(step_cell(0x00bf63acu), 0);
    auto& cur_gear = *reinterpret_cast<volatile std::int32_t*>(car_query_mode_0074c97c);

    float shift_delay = 0.09f;
    const auto delay_bits = steering_ffb_scalar_0074c980;
    std::memcpy(&shift_delay, &delay_bits, sizeof(shift_delay));
    if (shift_delay <= 0.01f || shift_delay > 0.5f) shift_delay = 0.09f;

    if (shift_timer > 0) {
        --shift_timer;
    } else if (shift_cmd != 0) {
        auto* const ctrl = network::selected_double_controller_0051a000();
        const std::int32_t max_gear = ctrl ? (server_packet_field<std::int32_t>(ctrl, 0x444) + 1) : 5;
        const std::int32_t top_gear = (max_gear >= 2 && max_gear <= 7) ? max_gear : 5;
        switch (shift_cmd) {
        case 1: // Upshift start (00553EB6)
            target_gear = cur_gear + 1;
            if (target_gear > top_gear || target_gear == cur_gear) {
                shift_cmd = 0;
            } else {
                shift_timer = 0;
                shift_state = 1;
                shift_cmd = 2;
                if (is_auto_shift_00552400())
                    auto_thr_override = 0.0f;
            }
            break;
        case 2: // Upshift disengage -> neutral (00553F4A)
            cur_gear = 1;
            if (is_auto_clutch_005542e0())
                auto_clt_target = 0.0f;
            shift_timer = static_cast<std::int32_t>(shift_delay / step_dt);
            shift_state = 2;
            shift_cmd = 3;
            break;
        case 3: // Upshift hold (00553F98)
            shift_timer = static_cast<std::int32_t>(shift_delay / step_dt);
            shift_state = 2;
            shift_cmd = 4;
            break;
        case 4: // Upshift engage target gear (00553FDB)
            cur_gear = target_gear;
            menus::trigger_gearshift_sound_005543e0();
            auto_thr_override = -1.0f;
            auto_clt_target = 1.0f;
            shift_timer = static_cast<std::int32_t>(0.2f / step_dt);
            shift_state = 4;
            shift_cmd = 0;
            break;
        case 5: // Downshift start (00554026)
            target_gear = cur_gear - 1;
            if (target_gear < 0 || target_gear == cur_gear) {
                shift_cmd = 0;
            } else {
                shift_timer = 0;
                shift_state = (shift_state == 3) ? 2 : 1;
                shift_cmd = 6;
            }
            break;
        case 6: // Downshift disengage + throttle blip (00554096)
            cur_gear = 1;
            if (car_packet_x87_00554f10() > 1800.0f && target_gear >= 2 && is_auto_clutch_005542e0())
                auto_thr_override = 0.48f; // 0x3ef5c28f
            shift_timer = static_cast<std::int32_t>(0.285f / step_dt); // 0x3e91eb85
            shift_state = 2;
            shift_cmd = 7;
            break;
        case 7: // Downshift clutch release (00554127)
            auto_thr_override = -1.0f;
            if (is_auto_clutch_005542e0())
                auto_clt_target = 0.0f;
            shift_timer = static_cast<std::int32_t>(0.065f / step_dt); // 0074C984
            shift_state = 2;
            shift_cmd = 8;
            break;
        case 8: // Downshift engage target gear (00554185)
            cur_gear = target_gear;
            menus::trigger_gearshift_sound_005543e0();
            auto_clt_target = 1.0f;
            if (target_gear <= 2) {
                shift_timer = static_cast<std::int32_t>(0.2f / step_dt);
                shift_state = 4;
            } else {
                shift_timer = static_cast<std::int32_t>(0.8f / step_dt);
                shift_state = 3;
            }
            shift_cmd = 0;
            break;
        default:
            shift_cmd = 0;
            break;
        }
    } else if (shift_state == 3 || shift_state == 4) {
        shift_state = 0;
    }

    if (auto_thr_override >= 0.0f)
        server_packet_field<float>(step_cell(0x00bf6368u), 0) = auto_thr_override;

    // 00554210..0055432F: smooth clutch engagement ramp (rate = 10.0f * step_dt).
    const float pedal_clt = server_packet_field<float>(step_cell(0x00bf6370u), 0);
    const float desired_clt = is_auto_clutch_005542e0()
        ? ((auto_clt_target < pedal_clt) ? auto_clt_target : pedal_clt)
        : pedal_clt;
    const float ramp = 10.0f * step_dt;
    if (smooth_clutch > desired_clt) {
        smooth_clutch -= ramp;
        if (smooth_clutch < desired_clt) smooth_clutch = desired_clt;
    } else if (smooth_clutch < desired_clt) {
        smooth_clutch += ramp;
        if (smooth_clutch > desired_clt) smooth_clutch = desired_clt;
    }
    server_packet_field<float>(step_cell(0x00bf6370u), 0) = smooth_clutch;
}
} // namespace

// Main 00551E80..005523F0: updates steering/speed-assist decay, syncs local
// damage packet with server_simulation_interface_00538ad0 in local-host mode,
// resets per-wheel accumulators, and interpolates steering/throttle/brake deltas.
void __cdecl prepare_session_contacts_00551e80() {
    auto& timer = server_packet_field<std::int32_t>(step_cell(0x00bf6f28u), 0);
    --timer;
    auto& assist_gain = server_packet_field<float>(step_cell(0x00bf6f2cu), 0);
    if (timer < 0) {
        timer = 0;
        assist_gain -= 0.009259259328246117f;
    }
    if (assist_gain > 1.5f)
        assist_gain = 1.5f;
    else if (assist_gain < 0.0f)
        assist_gain = 0.0f;

    auto* const bg_ctx = server_packet_field<const std::uint8_t*>(step_cell(0x00c08194u), 0);
    if (bg_ctx != nullptr && network::context_mode_005c2d20(bg_ctx) == 1) {
        const auto sel = selected_server_model_0055ab00();
        auto* const srv_model = nr::physics::get_model_record_004f5970(sel);
        auto* const bg_model = server_model_interface_00562f70(static_cast<std::uint32_t>(sel));
        if (srv_model != nullptr && bg_model != nullptr) {
            auto* const pkt = server_model_packet_00592db0(bg_model);
            auto* const dmg = nr::physics::get_model_damage_00567610(static_cast<std::uint32_t>(sel));
            if (pkt != nullptr && dmg != nullptr && !nr::physics::damage_prefix_equal_00547f20(pkt, dmg)) {
                std::uint32_t msg[6]{};
                msg[0] = game_server_sequence_00544be0();
                msg[1] = (game_server_session_index_00509990() & 0x0fffffffu) |
                         (game_server_session_mode_005099a0() << 28u);
                std::memcpy(&msg[2], pkt, 16);
                static_cast<ModelDamageReceiver*>(server_simulation_interface_00538ad0())
                    ->receive_0053eed0(msg);
            }
        }
    }

    if (!network::model_frame_enabled_00551880())
        return;

    // Main 005524F0..005536B0: sample DirectInput player controls when driving
    // (game_background_request == 3) and populate 00BF63C8 (steer), 00BF6390
    // (throttle), 00BF6EAC (brake), 00BF6EB0 (clutch), and gear 0074C97C.
    static bool prev_shift_up = false;
    static bool prev_shift_dn = false;
    static float digital_steer = 0.0f;
    auto& gear_word = *reinterpret_cast<volatile std::int32_t*>(car_query_mode_0074c97c);
    if (game_background_request_0055a5c0() == 3 &&
        server_packet_field<std::uint8_t>(step_cell(0x00bf6eb8u), 0) == 0) {
        // Ensure driving input filter bits (0x03) are active in 0x00D3B028 so
        // sample_input_profiles() never mutes steering/throttle/brake/clutch/shift.
        auto& filter_mask = server_packet_field<std::uint32_t>(step_cell(0x00d3b028u), 0);
        if ((filter_mask & 0x03u) != 0x03u)
            filter_mask |= 0x03u;

        // Stock 005524F0..00553540 samples bound channels solely via 0057AF30 / 0057AF60.
        // Only fall back to Arrow keys / WASD when steering has no binding in InputProfile[215]
        // (00D37CB8, stride 0x1D, BindingType at +0x10: 0 = none), so Arrow keys (Black Box
        // navigation) and WASD never override bound steering/throttle/brake controls.
        auto channel_bound = [](std::uint32_t ch) -> bool {
            return server_packet_field<std::int32_t>(step_cell(0x00d37cb8u + ch * 0x1du), 0x10) != 0;
        };
        const bool steering_bound = channel_bound(7) || channel_bound(8);
        const auto* const keys = reinterpret_cast<const volatile std::uint32_t*>(menus::profile_input_keys_00f5cd90);
        auto key_down = [keys](std::uint32_t vk) -> bool { return (keys[vk & 0xffu] & 1u) != 0; };

        // Stock 0055289A..005528AA: channel 8 = Steer Right (+), channel 7 = Steer Left (-).
        float raw_r = sampled_input_value_0057af30(8);
        float raw_l = sampled_input_value_0057af30(7);
        bool digital_steering = input_binding_is_not_axis_0057af60(7) || input_binding_is_not_axis_0057af60(8);
        if (!steering_bound) {
            if (raw_r == 0.0f && (key_down(0x27u) || key_down('D'))) { raw_r = 1.0f; digital_steering = true; }
            if (raw_l == 0.0f && (key_down(0x25u) || key_down('A'))) { raw_l = 1.0f; digital_steering = true; }
        }

        float raw_thr = sampled_input_value_0057af30(5);
        bool digital_thr = input_binding_is_not_axis_0057af60(5);
        if (!steering_bound && !channel_bound(5) && raw_thr == 0.0f && (key_down(0x26u) || key_down('W'))) {
            raw_thr = 1.0f;
            digital_thr = true;
        }
        if (raw_thr < 0.0f) raw_thr = 0.0f;
        if (raw_thr > 1.0f) raw_thr = 1.0f;

        float raw_brk = sampled_input_value_0057af30(6);
        bool digital_brk = input_binding_is_not_axis_0057af60(6);
        if (!steering_bound && !channel_bound(6) && raw_brk == 0.0f && (key_down(0x28u) || key_down('S'))) {
            raw_brk = 1.0f;
            digital_brk = true;
        }
        if (raw_brk < 0.0f) raw_brk = 0.0f;
        if (raw_brk > 1.0f) raw_brk = 1.0f;

        // Stock order (00552594..005525DE): brake, clutch, steering, throttle.
        if (server_packet_field<std::uint8_t>(step_cell(0x00bf6eb9u), 0) != 0) {
            server_packet_field<float>(step_cell(0x00bf6eacu), 0) = 1.0f;
            server_packet_field<float>(step_cell(0x00bf6eb0u), 0) = 0.0f;
        } else {
            server_packet_field<float>(step_cell(0x00bf6eacu), 0) =
                sample_brake_with_assist_00553080(raw_brk, digital_brk, raw_thr);
            server_packet_field<float>(step_cell(0x00bf6eb0u), 0) =
                sample_clutch_with_assist_005534f0();
        }
        server_packet_field<float>(step_cell(0x00bf63c8u), 0) =
            sample_steering_with_assist_00552720(raw_r, raw_l, digital_steering, digital_steer);
        server_packet_field<float>(step_cell(0x00bf6390u), 0) =
            sample_throttle_with_assist_00552df0(raw_thr, digital_thr, raw_brk);

        // Stock NR2003.exe 00553597..005536AB: gearbox mode at 00BF6F0C
        // (0 = sequential 0x0D/0x0C, 1 = direct click 0x0E..0x15, 2 = direct hold 0x0E..0x15).
        const auto gearbox_mode = server_packet_field<std::uint32_t>(step_cell(0x00bf6f0cu), 0);
        const bool su = sampled_input_is_one_0057af40(0x0d) != 0;
        const bool sd = sampled_input_is_one_0057af40(0x0c) != 0;
        const bool su_edge = su && !prev_shift_up;
        const bool sd_edge = sd && !prev_shift_dn;
        prev_shift_up = su;
        prev_shift_dn = sd;
        std::int32_t g = gear_word;
        if (g < 0 || g > 7) {
            g = 1;
            gear_word = g;
        }
        if (gearbox_mode != 0u) {
            bool direct_hit = false;
            for (std::int32_t dg = 0; dg < 8; ++dg) {
                if (sampled_input_is_one_0057af40(0x0e + dg) != 0) {
                    gear_word = dg;
                    g = dg;
                    direct_hit = true;
                    break;
                }
            }
            if (!direct_hit && gearbox_mode == 2u) {
                gear_word = 1;
                g = 1;
            }
        }
        if (is_auto_shift_00552400()) {
            step_auto_shift_005536b0(su_edge, sd_edge);
        } else if (gearbox_mode == 0u) {
            if (su_edge) request_shift_up_00552450();
            if (sd_edge) request_shift_dn_00552480();
        }
    } else {
        digital_steer = 0.0f;
        prev_shift_up = false;
        prev_shift_dn = false;
        server_packet_field<float>(step_cell(0x00bf63c8u), 0) = 0.0f;
        server_packet_field<float>(step_cell(0x00bf6390u), 0) = 0.0f;
        server_packet_field<float>(step_cell(0x00bf6eacu), 0) = 1.0f;
        server_packet_field<float>(step_cell(0x00bf6eb0u), 0) = 0.0f;
    }

    server_packet_field<float>(step_cell(0x00bf63c0u), 0) =
        -server_packet_field<float>(step_cell(0x00bf63c8u), 0);

    // Clear 4 per-wheel contact force/torque accumulators (stride 0xA39).
    constexpr std::uint32_t wheel_bases[4] = {0x00bf3cccu, 0x00bf4705u, 0x00bf513eu, 0x00bf5b77u};
    for (std::uint32_t base : wheel_bases) {
        server_packet_field<std::uint32_t>(step_cell(base + 0x00u), 0) = 0;
        server_packet_field<std::uint32_t>(step_cell(base + 0x04u), 0) = 0;
        server_packet_field<std::uint32_t>(step_cell(base + 0x08u), 0) = 0;
        server_packet_field<std::uint32_t>(step_cell(base + 0x0cu), 0) = 0;
        server_packet_field<std::uint32_t>(step_cell(base + 0x10u), 0) = 0;
        server_packet_field<std::uint32_t>(step_cell(base + 0x14u), 0) = 0;
        server_packet_field<std::uint32_t>(step_cell(base + 0x24u), 0) = 0;
        server_packet_field<std::uint32_t>(step_cell(base + 0x28u), 0) = 0;
    }

    const auto iters = server_packet_field<std::int32_t>(step_cell(0x00bf6e9cu), 0);
    const float inv_iters = (iters > 0) ? (1.0f / static_cast<float>(iters)) : 1.0f;
    const float target_steer = server_packet_field<float>(step_cell(0x00bf63c0u), 0);
    const float prev_steer = server_packet_field<float>(step_cell(0x00bf6e80u), 0);
    const float prev_thr = server_packet_field<float>(step_cell(0x00bf6e60u), 0);
    const float prev_brk = server_packet_field<float>(step_cell(0x00bf6e64u), 0);
    const float prev_clt = server_packet_field<float>(step_cell(0x00bf6e68u), 0);
    server_packet_field<float>(step_cell(0x00bf63c0u), 0) = prev_steer;
    server_packet_field<float>(step_cell(0x00bf6ea4u), 0) = prev_thr;
    server_packet_field<float>(step_cell(0x00bf636cu), 0) = prev_brk;
    server_packet_field<float>(step_cell(0x00bf6e14u), 0) = prev_clt;

    const float raw_thr = server_packet_field<float>(step_cell(0x00bf6390u), 0);
    const float raw_brk = server_packet_field<float>(step_cell(0x00bf6eacu), 0);
    const float sq_thr = raw_thr * raw_thr;
    const float sq_brk = raw_brk * raw_brk;
    server_packet_field<float>(step_cell(0x00bf6e30u), 0) = sq_thr;
    server_packet_field<float>(step_cell(0x00bf6e34u), 0) = sq_brk;
    server_packet_field<float>(step_cell(0x00bf6e88u), 0) = (target_steer - prev_steer) * inv_iters;
    server_packet_field<float>(step_cell(0x00bf6394u), 0) = (sq_thr - prev_thr) * inv_iters;
    server_packet_field<float>(step_cell(0x00bf6358u), 0) = (sq_brk - prev_brk) * inv_iters;
    const float target_clt = server_packet_field<float>(step_cell(0x00bf6eb0u), 0);
    server_packet_field<float>(step_cell(0x00bf6e50u), 0) = (target_clt - prev_clt) * inv_iters;
    server_packet_field<float>(step_cell(0x00bf6e80u), 0) = target_steer;
    server_packet_field<float>(step_cell(0x00bf6e38u), 0) = target_clt;
    __movsd(reinterpret_cast<unsigned long*>(step_cell(0x00bf6e58u)),
            reinterpret_cast<const unsigned long*>(step_cell(0x00bf6e28u)), 9);
}

// Main 005539C0..00553D6A: advances sub-step physics clock and interpolated
// driver inputs, applies RPM rev-limiter cutoff, captures telemetry frame when
// active, and clears the selected finish packet (00551480).
void __cdecl solve_session_contacts_005539c0() {
    server_packet_field<std::uint8_t>(step_cell(0x00bf63d8u), 0) = 0;
    if (!network::model_frame_enabled_00551880())
        return;

    float step_dt = 0.0f;
    const auto step_bits = recorded_bank_step_0074fd74;
    std::memcpy(&step_dt, &step_bits, sizeof(step_dt));
    if (step_dt <= 0.0f || step_dt > 0.1f)
        step_dt = 1.0f / 288.0f;
    server_packet_field<double>(step_cell(0x00bf6ef8u), 0) += static_cast<double>(step_dt);
    server_packet_field<float>(step_cell(0x00bf6ea4u), 0) +=
        server_packet_field<float>(step_cell(0x00bf6394u), 0);
    server_packet_field<float>(step_cell(0x00bf63c0u), 0) +=
        server_packet_field<float>(step_cell(0x00bf6e88u), 0);

    // Main 00553A64: reduce accumulated front-wheel FFB samples (00554D30).
    nr::physics::reduce_front_wheel_ffb_00554d30();

    const float steer = server_packet_field<float>(step_cell(0x00bf63c0u), 0);
    server_packet_field<float>(step_cell(0x00bf6368u), 0) =
        server_packet_field<float>(step_cell(0x00bf6ea4u), 0);
    server_packet_field<float>(step_cell(0x00bf6360u), 0) =
        steer - server_packet_field<float>(step_cell(0x00c086b0u), 0);
    server_packet_field<float>(step_cell(0x00bf6364u), 0) =
        steer + server_packet_field<float>(step_cell(0x00c086b4u), 0);
    server_packet_field<float>(step_cell(0x00bf636cu), 0) +=
        server_packet_field<float>(step_cell(0x00bf6358u), 0);
    const float clutch = server_packet_field<float>(step_cell(0x00bf6e14u), 0) +
                         server_packet_field<float>(step_cell(0x00bf6e50u), 0);
    server_packet_field<float>(step_cell(0x00bf6e14u), 0) = clutch;
    server_packet_field<float>(step_cell(0x00bf6370u), 0) = clutch;

    // Main 00553E50..0055432F: advance shift & Auto-Clutch state machine.
    step_shift_and_autoclutch_00553e50(step_dt);

    const auto cur_gear = *reinterpret_cast<const volatile std::int32_t*>(car_query_mode_0074c97c);
    *reinterpret_cast<std::int32_t*>(network::model_frame_view_0074c978) =
        nr::physics::map_gear_index_00565830(cur_gear);
    server_packet_field<float>(step_cell(0x00bf6374u), 0) = static_cast<float>(cur_gear);

    auto* const ctrl = network::selected_double_controller_0051a000();
    const float rpm_limit = ctrl ? server_packet_field<float>(ctrl, 0x438) : 8500.0f;
    const float cur_rpm = car_packet_x87_00554f10();
    const float hyst = rpm_limit * 0.04340000078082085f;
    auto& limiter = server_packet_field<std::uint8_t>(step_cell(0x00bf6f3cu), 0);
    if (rpm_limit > 1000.0f &&
        (cur_rpm >= rpm_limit || (cur_rpm >= rpm_limit - hyst && limiter != 0))) {
        server_packet_field<float>(step_cell(0x00bf6368u), 0) = 0.0f;
        limiter = 1;
    } else if (cur_rpm < rpm_limit - hyst) {
        limiter = 0;
    }

    if (server_packet_field<std::uint8_t>(step_cell(0x00bf63d8u), 0) != 0) {
        float matrix[9]{};
        write_track_quaternion_matrix_005f6e40(matrix, step_cell(0x00bf6d58u));
        extract_track_frame_angles_005f74c0(step_cell(0x00bf6412u), step_cell(0x00bf6416u),
                                            step_cell(0x00bf641au), matrix);
        server_packet_field<float>(step_cell(0x00bf641eu), 0) =
            server_packet_field<float>(step_cell(0x00bf6d68u), 0);
        server_packet_field<float>(step_cell(0x00bf6422u), 0) =
            server_packet_field<float>(step_cell(0x00bf6d6cu), 0);
        server_packet_field<float>(step_cell(0x00bf6426u), 0) =
            server_packet_field<float>(step_cell(0x00bf6d70u), 0);
        server_packet_field<float>(step_cell(0x00bf643eu), 0) =
            server_packet_field<float>(step_cell(0x00bf6ed0u), 0) * 0.02539999969303608f;
        server_packet_field<float>(step_cell(0x00bf64ceu), 0) =
            server_packet_field<float>(step_cell(0x00bf6368u), 0);
        server_packet_field<float>(step_cell(0x00bf64d2u), 0) =
            server_packet_field<float>(step_cell(0x00bf636cu), 0);
        server_packet_field<float>(step_cell(0x00bf64d6u), 0) =
            server_packet_field<float>(step_cell(0x00bf6370u), 0);
        server_packet_field<float>(step_cell(0x00bf64dau), 0) =
            server_packet_field<float>(step_cell(0x00bf6360u), 0);
        server_packet_field<std::int32_t>(step_cell(0x00bf64deu), 0) =
            static_cast<std::int32_t>(server_packet_field<float>(step_cell(0x00bf6374u), 0)) - 1;
    }

    // Main 00553D35..00553D66: execute RK2 phase 1 (005B2B90), export 45-DOF
    // chassis state to 00BF6D40 (005B2CB0), publish pose (005543F0), and clear
    // the selected finish packet (00551480).
    if (auto* const chassis = server_packet_field<void*>(step_cell(0x00bf6e1cu), 0)) {
        nr::physics::multibody_step_phase1_005b2b90(
            chassis, reinterpret_cast<const float*>(step_cell(0x00bf6360u)));
        nr::physics::multibody_export_state_005b2cb0(
            reinterpret_cast<float*>(step_cell(0x00bf6d40u)), chassis);
    }
    publish_selected_contact_pose_005543f0();
    clear_selected_finish_packet_00551480();
}

// Main 00554520..0055479F: finishes the per-tick contact pass, captures local
// physics state, configures and steps the double controller, extracts background
// render angles, and updates force-feedback torque output.
std::uint32_t __cdecl finish_session_contacts_00554520() {
    if (!network::model_frame_enabled_00551880())
        return 0;

    capture_selected_contact_state_005547a0();
    auto* const model = static_cast<std::uint8_t*>(
        server_model_interface_00562f70(static_cast<std::uint32_t>(selected_server_model_0055ab00())));
    if (model != nullptr) {
        auto* const phys = server_packet_field<std::uint8_t*>(model, 0x5ae);
        const auto view_word = server_packet_field<std::uint32_t>(model, 0x5aa);
        server_packet_field<std::uint32_t>(step_cell(0x00bf3a00u), 0) = view_word;

        auto* const cfg_obj = reinterpret_cast<network::ProtectedDoubleConfiguration*>(
            step_cell(0x00c055c0u));
        const float cfg_val = *reinterpret_cast<const float*>(cfg_obj->field_00557d60(0x3b));
        float dmg_scale = 1.0f - cfg_val;
        using GetDamageFn = void*(__thiscall*)(void*);
        auto* const dmg = reinterpret_cast<GetDamageFn>((*reinterpret_cast<void** const*>(model))[1])(model);
        if (session_packet_value_005486a0(dmg, 1) > 1.0f)
            dmg_scale = 1.0f;
        const float scaled = dmg_scale * server_packet_field<float>(model, 0x5a2);

        auto* const ctrl = reinterpret_cast<TrackFrameController*>(
            network::selected_double_controller_0051a000());
        const auto row_a = server_packet_field<std::uint32_t>(step_cell(0x00e0b84cu), 0);
        const auto row_b = server_packet_field<std::uint32_t>(step_cell(0x00e0b830u), 0);
        ctrl->configure_0051a830(0x3f8ccccdu, row_a, row_b, view_word, float_bits_step(scaled));

        const auto rate = network::task_rate_005f7c50();
        const float dt = (rate > 0) ? (1.0f / static_cast<float>(rate)) : 0.0f;
        ctrl->step_0051aac0(float_bits_step(dt));
        // Stock NR2003.exe 00554602..0055460F: step gearbox/clutch failures (0051C3D0)
        // and update chassis fuel body mass/inertia (005605C0).
        nr::physics::step_drivetrain_failures_0051c3d0(
            nr2003::graphics::model_draw_state_0051c2d0(), dt);
        nr::physics::update_fuel_body_mass_005605c0();

        if (in_background_005f8870()) {
            if (phys != nullptr) {
                extract_track_frame_angles_005f74c0(
                    model + 0x1530, model + 0x1534, model + 0x1538, phys + 0x58);
            }
            network::select_model_render_frame_00551990(model);
        }
    }

    if (server_packet_field<std::uint8_t>(step_cell(0x00bf6ebbu), 0) != 0 &&
        server_packet_field<std::uint8_t>(step_cell(0x00bf6eb8u), 0) == 0) {
        const auto rate = static_cast<float>(network::task_rate_005f7c50());
        const float cur_torque = server_packet_field<float>(step_cell(0x00bf6ec4u), 0);
        const float prev_torque = server_packet_field<float>(step_cell(0x00bf6ec0u), 0);
        server_packet_field<float>(step_cell(0x00bf6ec0u), 0) = cur_torque;
        const float dtorque = (cur_torque - prev_torque) * rate;
        const float speed = server_packet_field<float>(step_cell(0x00bf3a00u), 0);
        const float speed_atten = 1.0f - (20.0f / (speed + 20.0f));
        const float damp = server_packet_field<float>(step_cell(0x00bf6f20u), 0) * 0.001f * speed_atten;
        const float blended = cur_torque + damp * dtorque;
        const float lat_force = server_packet_field<float>(step_cell(0x00bf6ed0u), 0);
        const float scaled_lat = (std::fabs(cur_torque) > 1e-5f) ? ((blended / cur_torque) * lat_force) : lat_force;
        const float filt = (scaled_lat - server_packet_field<float>(step_cell(0x00bf6f24u), 0) * dtorque +
                            server_packet_field<float>(step_cell(0x00bf6eccu), 0)) *
                           0.5f;
        server_packet_field<float>(step_cell(0x00bf6eccu), 0) = filt;

        // Main 0055472E..0055479D: scale by FFB strength (0074C9A4) / (cfg[0x30] * 1600.0f),
        // clamp to [-1.0f, 1.0f], and submit to DirectInput constant-force effect (005D08D0).
        auto* const cfg_obj = reinterpret_cast<network::ProtectedDoubleConfiguration*>(
            step_cell(0x00c055c0u));
        const float ffb_ref = *reinterpret_cast<const float*>(cfg_obj->field_00557d60(0x30)) * 1600.0f;
        float ffb_strength = 80.0f;
        const auto strength_bits = steering_ffb_scalar_0074c9a4;
        std::memcpy(&ffb_strength, &strength_bits, sizeof(ffb_strength));
        float force = (std::fabs(ffb_ref) > 1e-6f) ? ((ffb_strength / ffb_ref) * filt) : 0.0f;
        if (force > 1.0f) {
            force = 1.0f;
        } else if (force < -1.0f) {
            force = -1.0f;
        }
        const auto ffb_axis = server_packet_field<std::int32_t>(step_cell(0x00bf6ebcu), 0);
        set_focused_input_constant_force_005d08d0(ffb_axis, force);
    }
    return 0;
}

// Main 005548D0..00554D29: publishes active driver telemetry records (channels
// 0..5, 0x40 engine/gauges, 0x41 opponent car kinematics, 0xFF frame end).
void __cdecl update_contact_session_models_005548d0(
    std::uint8_t*(__cdecl* lookup)(int), bool(__cdecl* next)(void**)) {
    (void)lookup;
    if (server_packet_field<std::uint8_t>(step_cell(0x00bf63d8u), 0) == 0)
        return;

    bool sent_any = false;
    const auto sub_iter = server_packet_field<std::uint32_t>(step_cell(0x00e8441cu), 0);
    if (network::model_frame_enabled_00551880()) {
        std::uint32_t hdr[5]{};
        hdr[0] = server_packet_field<std::uint32_t>(step_cell(0x00bf63dau), 0);
        hdr[1] = server_packet_field<std::uint32_t>(step_cell(0x00bf63deu), 0);
        hdr[2] = sub_iter;
        hdr[3] = server_packet_field<std::uint32_t>(step_cell(0x00bf6ef8u), 0);
        hdr[4] = server_packet_field<std::uint32_t>(step_cell(0x00bf6efcu), 0);
        if (telemetry_field_enabled_005b0900(0))
            publish_telemetry_record_005b0980(0, 0x14, hdr, false);
        if (telemetry_field_enabled_005b0900(1))
            publish_telemetry_record_005b0980(1, 0x4c, step_cell(0x00bf63f6u), false);
        if (telemetry_field_enabled_005b0900(2))
            publish_telemetry_record_005b0980(2, 0x40, step_cell(0x00bf6442u), false);
        if (telemetry_field_enabled_005b0900(3))
            publish_telemetry_record_005b0980(3, 0x40, step_cell(0x00bf6482u), false);
        if (telemetry_field_enabled_005b0900(4))
            publish_telemetry_record_005b0980(4, 0x0c, step_cell(0x00bf64c2u), false);
        if (telemetry_field_enabled_005b0900(5))
            publish_telemetry_record_005b0980(5, 0x14, step_cell(0x00bf64ceu), false);
        sent_any = true;
    }

    const auto last_iter = session_contact_iteration_limit_00555140() - 1u;
    if (sub_iter == last_iter) {
        if (telemetry_field_enabled_005b0900(0x40) && network::model_frame_enabled_00551880()) {
            auto* const ctrl = network::selected_double_controller_0051a000();
            const float rpm = server_packet_field<float>(ctrl, 0x484);
            const float fuel_p = server_packet_field<float>(ctrl, 0x500);
            const float oil_p = server_packet_field<float>(ctrl, 0x4d0);
            const float voltage = server_packet_field<float>(ctrl, 0x504);
            server_packet_field<float>(step_cell(0x00bf64e2u), 0) = rpm;
            server_packet_field<float>(step_cell(0x00bf64eau), 0) = fuel_p;
            server_packet_field<float>(step_cell(0x00bf64f2u), 0) = oil_p;
            server_packet_field<float>(step_cell(0x00bf64f6u), 0) = voltage;

            auto read_xor_f32 = [](std::uint8_t* slot) -> float {
                network::lock_protected_005f5890(slot + 0x0c);
                const auto* const a = server_packet_field<const std::uint32_t*>(slot, 0);
                const auto* const b = server_packet_field<const std::uint32_t*>(slot, 8);
                const std::uint32_t bits = (a && b) ? (*a ^ *b) : 0u;
                network::unlock_protected_005f58a0(slot + 0x0c);
                float out = 0.0f;
                std::memcpy(&out, &bits, 4);
                return out;
            };
            const float water_t = read_xor_f32(ctrl + 0x4d4);
            const float oil_t = read_xor_f32(ctrl + 0x4a4);
            server_packet_field<float>(step_cell(0x00bf64e6u), 0) = water_t;
            server_packet_field<float>(step_cell(0x00bf64eeu), 0) = oil_t;

            auto* const eng_spec = server_packet_field<std::uint8_t*>(ctrl, 0x56a);
            const float redline = eng_spec ? (server_packet_field<float>(eng_spec, 0x2c) - 500.0f) : 0.0f;
            std::uint8_t warn = server_packet_field<std::uint8_t>(step_cell(0x00bf64fau), 0);
            warn = static_cast<std::uint8_t>((warn & ~0x0fu) |
                (rpm >= redline ? 1u : 0u) |
                (water_t > 110.0f ? 2u : 0u) |
                (oil_p <= 2.040816307067871f ? 4u : 0u) |
                (fuel_p <= 0.30612245202064514f ? 8u : 0u));
            server_packet_field<std::uint8_t>(step_cell(0x00bf64fau), 0) = warn;
            publish_telemetry_record_005b0980(0x40, 0x19, step_cell(0x00bf64e2u), false);
            sent_any = true;
        }

        if (telemetry_field_enabled_005b0900(0x41) && next != nullptr) {
            std::int32_t count = 0;
            auto* out = step_cell(0x00bf64fbu);
            void* cursor = nullptr;
            const auto sel = selected_server_model_0055ab00();
            const float track_len = nr::physics::track_length_00516e1a();
            while (next(&cursor)) {
                auto* const car = static_cast<std::uint8_t*>(cursor);
                if (server_packet_field<std::uint32_t>(car, 4) == 0)
                    continue;
                const auto slot = server_packet_field<std::int32_t>(car, 0x5b2);
                if (slot == sel)
                    continue;
                auto* const phys = server_packet_field<std::uint8_t*>(car, 0x5ae);
                if (phys == nullptr)
                    continue;
                server_packet_field<std::int32_t>(out, 0x00) = slot;
                server_packet_field<float>(out, 0x04) =
                    (track_len != 0.0f) ? (server_packet_field<float>(phys, 0x3c) / track_len) : 0.0f;
                std::memcpy(out + 0x08, phys, 0x18);
                float matrix[9]{};
                write_track_quaternion_matrix_005f6e40(matrix, phys + 0x7c);
                extract_track_frame_angles_005f74c0(out + 0x20, out + 0x24, out + 0x28, matrix);
                out += 0x2c;
                ++count;
            }
            if (count > 0) {
                publish_telemetry_record_005b0980(0x41, count * 0x2c, step_cell(0x00bf64fbu), false);
                sent_any = true;
            }
        }
    }

    if (sent_any)
        publish_telemetry_record_005b0980(0xff, 0, nullptr, sub_iter == last_iter);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
