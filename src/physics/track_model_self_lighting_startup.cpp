#include "track_model_self_lighting.h"
#include "rts_persistent_fields.h"

namespace nr::physics {
void** __cdecl initialize_self_lighting_registration_005d8120() {
    self_lighting_registration_00f6e35c.name = self_lighting_registration_name_00754708;
    self_lighting_registration_00f6e35c.factory = create_model_self_lighting_005d80d0;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    self_lighting_registration_00f6e35c.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&self_lighting_registration_00f6e35c);
    return head;
}
// Main 005D8110, 5 bytes. Return the real registration result.
void** __cdecl start_self_lighting_registration_005d8110() {
    return initialize_self_lighting_registration_005d8120();
}
}
