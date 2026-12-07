#include "../platform/msvc_alias.h"
#include "record_controller.h"
#include "record_bank_insertion.h"
#include "communication.h"
#include "recording_lifecycle.h"
#include "core/game_background.h"
#include "core/game_server_track_updates.h"
#include "graphics/main_model_render_selection.h"
#include "physics/model_wear.h"
#include "core/car_packet_queries.h"
#include "core/game_server_session_step.h"
#include "core/task_scheduler.h"
#include "core/vehicle_state_startup.h"
#include "physics/pit_lane_query.h"
#include <intrin.h>
#include "record_controller_finish.h"
#include "record_controller_phase.h"
#include "record_bank_trim_callers.h"
#include "session_protected_double.h"
#include "core/game_server_session_transition.h"
#include "core/game_server_model_prepare.h"
#include "core/interface_startup.h"

// === src/network/record_controller.cpp ===
namespace nr2003::network {
alignas(4) std::uint8_t model_frame_view_0074c978[4]{4};
}

namespace nr2003::core {
alignas(4) std::uint8_t car_query_mode_0074c97c[4]{1};
extern std::uint8_t main_zero_state_00761000[0x84f000];
void __cdecl suspend_recording_force_feedback_00550070(std::uint8_t);

// Main 005405D0. Load the payload home only for a positive signed count.
__declspec(noinline) void __fastcall receive_record_controller_slots_005405d0(
    std::uint8_t* outer, void*, std::uint32_t count, const void*) {
    auto remaining = static_cast<std::int32_t>(count);
    if (remaining <= 0) return;
    auto* entry = static_cast<const volatile std::uint8_t* const volatile*>(
        _AddressOfReturnAddress())[2];
    auto* const slots = static_cast<volatile std::uint8_t*>(outer) + 0x93d;
    for (; remaining != 0; --remaining, entry += 2) {
        if (entry[0] >= 0x30) continue;
        const auto lane = entry[1];
        const auto limit = nr::physics::pit_lane_map_00bdbd98.total_entries_00536170();
        slots[entry[0]] = lane < limit ? lane : 0xff;
    }
}
}

namespace nr2003::network {
#pragma pack(push, 1)
struct RecordControllerWord { volatile std::uint32_t value; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(RecordControllerWord) == 4 && alignof(RecordControllerWord) == 1), "");

void __fastcall reset_record_controller_input_00540320(std::uint8_t* outer, void*) {
    *reinterpret_cast<volatile std::uint8_t*>(outer + 0x451) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(outer + 0x452) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(outer + 0x454) = 0xff;
    reinterpret_cast<RecordControllerWord*>(outer + 0x461)->value = 0xc3fa0000;
    reinterpret_cast<RecordControllerWord*>(outer + 0x465)->value = 0xc3fa0000;
    *reinterpret_cast<volatile std::uint8_t*>(outer + 0x453) = 0xff;
    reinterpret_cast<RecordControllerWord*>(outer + 0x455)->value = 0xc3fa0000;
    reinterpret_cast<RecordControllerWord*>(outer + 0x459)->value = 0xc3fa0000;
}

void __fastcall reset_record_controller_modes_005404b0(std::uint8_t* outer, void*) {
    auto* context = core::game_background_context_00c08194;
    *reinterpret_cast<volatile std::uint8_t*>(outer + 0x48b) = context_mode_005c2d20(context) == 1;
    context = core::game_background_context_00c08194;
    *reinterpret_cast<volatile std::uint8_t*>(outer + 0x48c) = context_mode_005c2d20(context) == 1;
    reinterpret_cast<RecordControllerWord*>(outer + 0x487)->value = 0;
}

void __fastcall reset_record_controller_slots_005405b0(std::uint8_t* outer, void*) {
    for (unsigned index = 0; index != 12; ++index) {
        reinterpret_cast<RecordControllerWord*>(outer + 0x93d + index * 4)->value = 0xffffffff;
    }
}

void __fastcall queue_record_controller_configuration_005406e0(std::uint8_t* outer, void*) {
    reinterpret_cast<RecordControllerWord*>(outer + 0x96d)->value = 0;
    *reinterpret_cast<volatile std::uint8_t*>(outer + 0x43e) = 0;
    auto* configuration = core::background_configuration_0055a680();
    insert_outer_record_bank_00540b80(outer, nullptr, 1, configuration, 0xad, 0);
    auto* context = core::game_background_context_00c08194;
    if (context_mode_005c2d20(context) == 1) {
        auto* race = static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
        insert_outer_record_bank_00540b80(outer, nullptr, 1, race, 0xad, 0);
    }
}

__declspec(noinline) std::uint32_t __fastcall record_controller_phase_00541040(std::uint8_t* outer) {
    return reinterpret_cast<RecordControllerWord*>(outer + 0x438)->value;
}

__declspec(noinline) std::uint32_t __fastcall record_controller_has_position_00541060(std::uint8_t* outer) {
    return reinterpret_cast<RecordControllerWord*>(outer + 0x42c)->value != 0xc3fa0000u;
}

void __fastcall reset_record_controller_position_00541080(std::uint8_t* outer, void*) {
    reinterpret_cast<RecordControllerWord*>(outer + 0x42c)->value = 0xc3fa0000;
    reinterpret_cast<RecordControllerWord*>(outer + 0x430)->value = 0xc3fa0000;
    auto* table = *reinterpret_cast<void** volatile*>(outer);
    const auto target = reinterpret_cast<void* volatile*>(table)[0x44 / 4];
    reinterpret_cast<void (__thiscall*)(std::uint8_t*)>(target)(outer);
}

__declspec(noinline) std::uint8_t* __fastcall record_controller_position_005410f0(std::uint8_t* outer) {
    return outer + 0x42c;
}

__declspec(noinline) void __fastcall record_controller_mark_setup_refresh_00541110(std::uint8_t* outer) {
    *reinterpret_cast<volatile std::uint8_t*>(outer + 0x43e) = 1;
}

void __fastcall clear_record_controller_phase_005411b0(std::uint8_t* outer, void*) {
    reinterpret_cast<RecordControllerWord*>(outer + 0x438)->value = 0;
    *reinterpret_cast<volatile std::uint8_t*>(outer + 0x43c) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(outer + 0x43d) = 0;
}

void __fastcall prepare_record_controller_00540760(std::uint8_t* outer, void*) {
    auto* table = *reinterpret_cast<void** volatile*>(outer);
    for (unsigned offset = 0x14; offset != 0x24; offset += 4) {
        reinterpret_cast<RecordControllerWord*>(outer + offset)->value = 0;
    }
    for (unsigned offset = 4; offset != 0x14; offset += 4) {
        reinterpret_cast<RecordControllerWord*>(outer + offset)->value = 0;
    }
    const auto target = reinterpret_cast<void* volatile*>(table)[0x44 / 4];
    reinterpret_cast<void (__thiscall*)(std::uint8_t*)>(target)(outer);
    reset_record_controller_position_00541080(outer, nullptr);
    reset_record_controller_input_00540320(outer, nullptr);
    reset_record_controller_modes_005404b0(outer, nullptr);
    reset_record_controller_slots_005405b0(outer, nullptr);
    auto packet = reinterpret_cast<std::uintptr_t>(record_controller_packets_00bf4218);
    for (unsigned index = 0; index != 4; ++index, packet += 0xa39) {
        insert_outer_record_bank_00540b80(outer, nullptr, 2, reinterpret_cast<std::uint8_t*>(packet - 0x4f8u), 0x4ec, 0);
        insert_outer_record_bank_00540b80(outer, nullptr, 2, reinterpret_cast<std::uint8_t*>(packet), 0x74, 0);
        insert_outer_record_bank_00540b80(outer, nullptr, 2, reinterpret_cast<std::uint8_t*>(packet + 0x80u), 0x74, 0);
        insert_outer_record_bank_00540b80(outer, nullptr, 2, reinterpret_cast<std::uint8_t*>(packet + 0x100u), 0x74, 0);
        insert_outer_record_bank_00540b80(outer, nullptr, 2, reinterpret_cast<std::uint8_t*>(packet + 0x180u), 0x74, 0);
    }
    auto* context = core::game_background_context_00c08194;
    const auto mode = context_mode_005c2d20(context);
    *reinterpret_cast<volatile std::uint8_t*>(outer + 0x43f) = mode != 1;
    for (unsigned offset = 0x440; offset != 0x450; offset += 4) {
        reinterpret_cast<RecordControllerWord*>(outer + offset)->value = 0xffffffff;
    }
    reinterpret_cast<RecordControllerWord*>(outer + 4)->value = 0;
    reinterpret_cast<RecordControllerWord*>(outer + 8)->value = 0x40240000;
    reinterpret_cast<RecordControllerWord*>(outer + 0x14)->value = 0x33333333;
    reinterpret_cast<RecordControllerWord*>(outer + 0x18)->value = 0x3fc33333;
}
}

namespace nr2003::core {
namespace {

std::uint8_t* session_model_cell(std::uint32_t address) {
    return main_zero_state_00761000 + (address - 0x00761000u);
}

volatile std::uint32_t& session_model_word(std::uint32_t address) {
    return *reinterpret_cast<volatile std::uint32_t*>(session_model_cell(address));
}

// Raw IEEE-754 words from Main's initialized data.
volatile std::uint32_t session_model_minimum_0074c96c = 0xbf800000u;
volatile std::uint32_t session_model_maximum_0074c970 = 0x3f800000u;
volatile std::uint32_t session_model_scale_0074c98c = 0x3f800000u;

// Main 00550640. The initialized view/style words are shared with rendering.
__declspec(noinline) void __cdecl reset_session_model_limits() {
    session_model_minimum_0074c96c = 0xbf800000u;
    session_model_maximum_0074c970 = 0x3f800000u;
    session_model_word(0x00bf63cc) = 0;
    session_model_word(0x00bf6ea0) = 0;
    session_model_word(0x00bf6e98) = 0;
    session_model_word(0x00bf6df4) = 0;
    reinterpret_cast<network::RecordControllerWord*>(network::model_frame_view_0074c978)->value = 4;
    reinterpret_cast<network::RecordControllerWord*>(car_query_mode_0074c97c)->value = 1;
}

} // namespace

// Main 00550530. Preserve both copies and the intervening global writes.
__declspec(noinline) void __cdecl reset_session_model_state_00550530() {
    constexpr std::uint32_t defaults = 0x00bf6360;
    for (unsigned index = 0; index != 9; ++index)
        session_model_word(defaults + 4 * index) = index == 5 ? 0x3f800000u : 0u;
    reset_session_model_limits();
    for (unsigned index = 0; index != 9; ++index)
        session_model_word(0x00bf6e28 + 4 * index) = session_model_word(defaults + 4 * index);
    constexpr std::uint32_t first_clears[]{
        0x00bf6ea0, 0x00bf6e10, 0x00bf6e0c, 0x00bf6ec0, 0x00bf6ecc,
        0x00bf6f28, 0x00bf6f2c, 0x00bf63c8, 0x00bf6f14,
    };
    for (auto address : first_clears) session_model_word(address) = 0;
    session_model_scale_0074c98c = 0;
    constexpr std::uint32_t second_clears[]{
        0x00bf6388, 0x00bf6e84, 0x00bf63bc, 0x00bf638c, 0x00bf6390,
        0x00bf6eb0, 0x00bf639c, 0x00bf63a0, 0x00bf6ef8,
    };
    for (auto address : second_clears) session_model_word(address) = 0;
    for (unsigned index = 0; index != 9; ++index)
        session_model_word(0x00bf6e58 + 4 * index) = session_model_word(defaults + 4 * index);
    session_model_word(0x00bf63a4) = 0;
    session_model_word(0x00bf6efc) = 0;
    session_model_word(0x00bf6eac) = 0x3f800000u;
    session_model_word(0x00bf63a8) = 0;
}

// Main 00550A10..00550A40.
__declspec(noinline) void __cdecl stop_recording_session_models_00550a10() {
    suspend_recording_force_feedback_00550070(1);
    reset_session_model_state_00550530();
    // Main 00524940 supplies the fixed global auxiliary receiver.
    reinterpret_cast<VehicleAuxiliaryControl*>(session_model_cell(0x00bd1130))->stop_00521ea0();
    if (in_background_005f8870())
        network::reset_record_controller_position_00541080(
            static_cast<std::uint8_t*>(server_background_interface_00538b20()), nullptr);
    *static_cast<volatile std::uint8_t*>(session_model_cell(0x00bf6f34)) = 0;
}

} // namespace nr2003::core

// === src/network/record_controller_finish.cpp ===
namespace nr2003::network {
#pragma pack(push, 1)
struct ControllerFinishWord { volatile std::uint32_t value; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ControllerFinishWord) == 4 && alignof(ControllerFinishWord) == 1), "");

std::int32_t __cdecl controller_stage_thunk_005672e0() {
    return record_controller_stage_0055a730();
}

void __fastcall request_record_controller_phase_one_005411d0(std::uint8_t* outer, void*) {
    if (reinterpret_cast<ControllerFinishWord*>(outer + 0x438)->value != 0) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(outer + 0x43c) != 0) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(outer + 0x43d) != 0) return;
    reinterpret_cast<ControllerFinishWord*>(outer + 0x438)->value = 1;
}

void __fastcall adjust_record_controller_packet_0054b490(void* packet, void*, std::uint32_t mode) {
    core::adjust_model_damage_packet_00547fa0(packet, mode);
}

void __fastcall finish_record_controller_phase_00541120(std::uint8_t* outer, void*) {
    if (controller_stage_thunk_005672e0() < 5) {
        const auto kind = selected_session_kind_00567280();
        if ((kind == 3 || kind == 5 || kind == 7) &&
            (*reinterpret_cast<volatile std::uint8_t*>(outer + 0x43d) == 0 ||
             reinterpret_cast<ControllerFinishWord*>(outer + 0x438)->value != 3)) {
            const auto selected = core::selected_server_model_0055ab00();
            auto* model = core::server_model_interface_00562f70(static_cast<std::uint32_t>(selected));
            auto* table = *reinterpret_cast<void** volatile*>(model);
            const auto target = reinterpret_cast<void* volatile*>(table)[2];
            auto* packet = reinterpret_cast<void* (__thiscall*)(std::uint8_t*)>(target)(model);
            adjust_record_controller_packet_0054b490(packet, nullptr, 0x22);
            const auto current = core::selected_server_model_0055ab00();
            auto* current_model = core::server_model_interface_00562f70(static_cast<std::uint32_t>(current));
            publish_record_controller_model_00592dc0(current_model, 0);
        }
    }
    auto* table = *reinterpret_cast<void** volatile*>(outer);
    const auto target = reinterpret_cast<void* volatile*>(table)[0x44 / 4];
    reinterpret_cast<void (__thiscall*)(std::uint8_t*)>(target)(outer);
    trim_record_bank_00540e30(reinterpret_cast<RecordBankView*>(outer + 0x9f1), nullptr, 3);
}
}

// === src/network/record_controller_model_notice.cpp ===
namespace nr2003::network {
#pragma pack(push, 1)
struct ControllerNoticeWord { volatile std::uint32_t value; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ControllerNoticeWord) == 4 && alignof(ControllerNoticeWord) == 1), "");

bool __cdecl controller_recording_active_00501850() {
    if (*static_cast<volatile std::uint8_t*>(&nr::physics::default_model_ready_00b8f15c) == 0) return false;
    return static_cast<std::int32_t>(reinterpret_cast<ControllerNoticeWord*>(recording_stage_00b8e58a)->value) >= 2;
}

std::uint8_t* __cdecl record_controller_receiver_00538b50() {
    return reinterpret_cast<std::uint8_t*>(reinterpret_cast<ControllerNoticeWord*>(core::startup_interface_slot_00be0e4c)->value);
}

void __cdecl queue_record_controller_event_005acdd0(const void* value) {
    begin_controller_event_00501870(10);
    auto* output = static_cast<ControllerNoticeWord*>(reserve_controller_event_00501a20(0x10));
    if (output != nullptr) {
        const auto* input = static_cast<const ControllerNoticeWord*>(
            *static_cast<const void* const volatile*>(&value));
        output[0].value = input[0].value;
        output[1].value = input[1].value;
        output[2].value = input[2].value;
        output[3].value = input[3].value;
    }
    commit_controller_event_00501a40();
}

void __cdecl publish_record_controller_model_00592dc0(std::uint8_t* model, std::uint8_t enabled) {
    if (core::in_server_005f8890()) return;
    if (*static_cast<volatile std::uint8_t*>(&enabled) == 0) return;
    const auto recording = controller_recording_active_00501850();
    auto* current_model = *static_cast<std::uint8_t* const volatile*>(&model);
    if (recording) queue_record_controller_event_005acdd0(current_model + 0x1493);
    const auto index = reinterpret_cast<ControllerNoticeWord*>(current_model + 0x5b2)->value;
    if (index != static_cast<std::uint32_t>(core::selected_server_model_0055ab00())) return;
    if (selected_session_kind_00567280() == 2) return;
    auto* receiver = record_controller_receiver_00538b50();
    auto* table = *reinterpret_cast<void** volatile*>(receiver);
    const auto target = reinterpret_cast<void* volatile*>(table)[0x34 / 4];
    reinterpret_cast<void (__thiscall*)(std::uint8_t*, const void*)>(target)(receiver, current_model + 0x1493);
}
}
