#include "record_controller_phase.h"
#include "session_activation.h"
#include "record_bank_trim_callers.h"

namespace nr2003::network {
#pragma pack(push, 1)
struct ControllerPhaseWord { volatile std::uint32_t value; };
#pragma pack(pop)
static_assert(sizeof(ControllerPhaseWord) == 4 && alignof(ControllerPhaseWord) == 1);

std::int32_t __cdecl record_controller_stage_0055a730() {
    return *static_cast<volatile std::int32_t*>(&record_controller_stage_00c067e0);
}

void __fastcall request_record_controller_phase_two_00541200(std::uint8_t* outer, void*) {
    if (core::game_background_phase_0055a5a0() < 4) return;
    if (core::game_background_phase_0055a5a0() > 5) return;
    if (core::game_background_request_0055a5c0() != 3) return;
    if (record_controller_stage_0055a730() >= 5) return;
    if (reinterpret_cast<ControllerPhaseWord*>(outer + 0x438)->value != 0) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(outer + 0x43c) != 0) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(outer + 0x43d) != 0) return;
    reinterpret_cast<ControllerPhaseWord*>(outer + 0x438)->value = 2;
}

void __fastcall request_record_controller_phase_three_00541260(std::uint8_t* outer, void*) {
    if (core::game_background_phase_0055a5a0() < 4) return;
    if (core::game_background_phase_0055a5a0() > 5) return;
    if (core::game_background_request_0055a5c0() != 3) return;
    if (record_controller_stage_0055a730() >= 5) return;
    if (reinterpret_cast<ControllerPhaseWord*>(outer + 0x438)->value != 0) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(outer + 0x43c) != 0) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(outer + 0x43d) != 0) return;
    reinterpret_cast<ControllerPhaseWord*>(outer + 0x438)->value = 3;
}

void __fastcall request_record_controller_phase_four_005412c0(std::uint8_t* outer, void*, std::uint8_t option) {
    if (core::game_background_phase_0055a5a0() < 4) return;
    if (core::game_background_phase_0055a5a0() > 5) return;
    if (core::game_background_request_0055a5c0() != 3) return;
    if (record_controller_stage_0055a730() >= 5) return;
    if (reinterpret_cast<ControllerPhaseWord*>(outer + 0x438)->value != 0) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(outer + 0x43c) != 0) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(outer + 0x43d) != 0) return;
    const auto captured_option = *static_cast<volatile std::uint8_t*>(&option);
    reinterpret_cast<ControllerPhaseWord*>(outer + 0x438)->value = 4;
    *reinterpret_cast<volatile std::uint8_t*>(outer + 0x450) = captured_option;
}

void __fastcall accept_record_controller_position_005410a0(
    std::uint8_t* outer, void*, const std::uint32_t* position) {
    if (reinterpret_cast<ControllerPhaseWord*>(outer + 0x438)->value == 0) return;
    const auto* input = reinterpret_cast<const ControllerPhaseWord*>(position);
    reinterpret_cast<ControllerPhaseWord*>(outer + 0x42c)->value = input[0].value;
    reinterpret_cast<ControllerPhaseWord*>(outer + 0x430)->value = input[1].value;
    const auto third = input[2].value;
    *reinterpret_cast<volatile std::uint8_t*>(outer + 0x43c) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(outer + 0x43d) = 1;
    reinterpret_cast<ControllerPhaseWord*>(outer + 0x434)->value = third;
    trim_record_bank_00540e30(reinterpret_cast<RecordBankView*>(outer + 0x9f1), nullptr, 3);
}
}
