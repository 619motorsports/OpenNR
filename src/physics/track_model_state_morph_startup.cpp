#include "track_model_state_morph.h"
#include "rts_persistent_fields.h"

namespace nr::physics {
void** __cdecl initialize_state_morph_registration_005d8410() {
    state_morph_registration_00f6e398.name = state_morph_registration_name_007547b0;
    state_morph_registration_00f6e398.factory = create_state_morph_005d83c0;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    state_morph_registration_00f6e398.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&state_morph_registration_00f6e398);
    return head;
}
// Main 005D8400, 5 bytes. Return the real registration result.
void** __cdecl start_state_morph_registration_005d8400() {
    return initialize_state_morph_registration_005d8410();
}
}
