#include "track_model_billboard.h"
#include "rts_persistent_fields.h"

namespace nr::physics {
void** __cdecl initialize_billboard_registration_005d80a0() {
    billboard_registration_00f5e880.name = billboard_registration_name_007546f4;
    billboard_registration_00f5e880.factory = create_model_billboard_005d8060;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    billboard_registration_00f5e880.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&billboard_registration_00f5e880);
    return head;
}
// Main 005D8090, 5 bytes. Return the real registration result.
void** __cdecl start_billboard_registration_005d8090() {
    return initialize_billboard_registration_005d80a0();
}
}
