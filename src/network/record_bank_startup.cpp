#include "record_bank_startup.h"
#include "record_bank.h"
#include "record_bank_trim_callers.h"
#include "record_controller.h"
#include "record_controller_finish.h"
#include "record_controller_phase.h"
#include "core/game_background.h"
#include "core/interface_startup.h"
#include "core/crt_startup.h"
#include "menus/session_result_base_empty.h"
#include "menus/session_result_empty_slot.h"
#include <cstddef>

namespace nr2003::network {
namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Action = void (__fastcall*)(Byte*, void*);

// Main 00540860.
void __fastcall clear_record_bank_priority_two_00540860(Byte* outer, void*) {
    trim_record_bank_00540e30(reinterpret_cast<RecordBankView*>(outer + 0x9f1), nullptr, 2);
}

// Main 005402A0.
void __fastcall set_record_controller_field_005402a0(Byte* outer, void*, Word value) {
    core::background_detail::background_field<Word>(outer, 0x224) = value;
}

struct RecordControllerMethods {
    Action queue_configuration;
    Action clear_priority_one;
    Action prepare;
    Action clear_priority_two;
    decltype(&menus::BaseResultSink::empty_0041b370) empty_index[4];
    Action update_track;
    Action update_phase;
    decltype(&menus::DefaultResultSink::accept_0041b3d0) accept;
    decltype(&set_record_controller_field_005402a0) set_field;
    Action finish_phase;
    Action request_phase_one;
    Action request_phase_two;
    Action request_phase_three;
    decltype(&request_record_controller_phase_four_005412c0) request_phase_four;
    Action clear_phase;
};
static_assert(sizeof(RecordControllerMethods) == 0x48);
static_assert(offsetof(RecordControllerMethods, clear_phase) == 0x44);

// Main 006ECE00–006ECE47. The environment table starts at 006ECE48.
constexpr RecordControllerMethods background_table_006ece00{
    queue_record_controller_configuration_005406e0,
    clear_record_bank_priority_one_00540740,
    prepare_record_controller_00540760,
    clear_record_bank_priority_two_00540860,
    {
        &menus::BaseResultSink::empty_0041b370,
        &menus::BaseResultSink::empty_0041b380,
        &menus::BaseResultSink::empty_0041b390,
        &menus::BaseResultSink::empty_0041b3a0,
    },
    update_record_controller_track_00540a80,
    update_record_controller_phase_00540890,
    &menus::DefaultResultSink::accept_0041b3d0,
    set_record_controller_field_005402a0,
    finish_record_controller_phase_00541120,
    request_record_controller_phase_one_005411d0,
    request_record_controller_phase_two_00541200,
    request_record_controller_phase_three_00541260,
    request_record_controller_phase_four_005412c0,
    clear_record_controller_phase_005411b0,
};
}

void __cdecl initialize_record_bank_00415050() {
    auto* outer = core::startup_background_0079c5b8;
    auto* bank = reinterpret_cast<RecordBankView*>(outer + 0x9f1);
    bank->free_bytes = 0x8000;
    bank->count = 0;
    bank->field_04 = 0;
    *reinterpret_cast<const RecordControllerMethods* volatile*>(outer) = &background_table_006ece00;
}

void __cdecl record_bank_exit_00415090() {}

std::int32_t __cdecl register_record_bank_exit_00415080() {
    return core::register_exit_006c4f40(record_bank_exit_00415090);
}

std::int32_t __cdecl start_record_bank_00415040() {
    initialize_record_bank_00415050();
    return register_record_bank_exit_00415080();
}
}
