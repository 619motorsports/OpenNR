#include "record_controller_finish.h"
#include "session_protected_double.h"
#include "core/task_scheduler.h"
#include "core/interface_startup.h"
#include "core/game_server_session_transition.h"
#include "physics/pit_lane_query.h"

namespace nr2003::network {
#pragma pack(push, 1)
struct ControllerNoticeWord { volatile std::uint32_t value; };
#pragma pack(pop)
static_assert(sizeof(ControllerNoticeWord) == 4 && alignof(ControllerNoticeWord) == 1);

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
