#include "track_model_state_switch.h"
#include "rts_persistent_fields.h"

namespace nr::physics {
void** __cdecl initialize_state_switch_registration_005d7f50() {
    state_switch_registration_00f6e338.name = state_switch_registry_name_007546ac;
    state_switch_registration_00f6e338.factory = create_model_state_switch_005d7f10;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    state_switch_registration_00f6e338.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&state_switch_registration_00f6e338);
    return head;
}
// Main 005D7F40, 5 bytes. Return the real registration result.
void** __cdecl start_state_switch_registration_005d7f40() {
    return initialize_state_switch_registration_005d7f50();
}
}
