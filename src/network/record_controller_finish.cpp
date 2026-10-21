#include "record_controller_finish.h"
#include "record_controller_phase.h"
#include "record_bank_trim_callers.h"
#include "session_protected_double.h"
#include "core/game_server_session_transition.h"
#include "core/game_server_model_prepare.h"

namespace nr2003::network {
#pragma pack(push, 1)
struct ControllerFinishWord { volatile std::uint32_t value; };
#pragma pack(pop)
static_assert(sizeof(ControllerFinishWord) == 4 && alignof(ControllerFinishWord) == 1);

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
