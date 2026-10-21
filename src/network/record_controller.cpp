#include "record_controller.h"
#include "record_bank_insertion.h"
#include "communication.h"
#include "core/game_background.h"
#include "core/game_server_track_updates.h"
#include "physics/model_wear.h"

namespace nr2003::network {
#pragma pack(push, 1)
struct RecordControllerWord { volatile std::uint32_t value; };
#pragma pack(pop)
static_assert(sizeof(RecordControllerWord) == 4 && alignof(RecordControllerWord) == 1);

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

void __fastcall reset_record_controller_position_00541080(std::uint8_t* outer, void*) {
    reinterpret_cast<RecordControllerWord*>(outer + 0x42c)->value = 0xc3fa0000;
    reinterpret_cast<RecordControllerWord*>(outer + 0x430)->value = 0xc3fa0000;
    auto* table = *reinterpret_cast<void** volatile*>(outer);
    const auto target = reinterpret_cast<void* volatile*>(table)[0x44 / 4];
    reinterpret_cast<void (__thiscall*)(std::uint8_t*)>(target)(outer);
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
