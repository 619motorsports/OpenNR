#include "track_model_animated_transform.h"
#include "rts_persistent_fields.h"

namespace nr::physics {
void** __cdecl initialize_animated_transform_registration_005d7fc0() {
    animated_transform_registration_00f5e88c.name = animated_transform_registration_name_007546c4;
    animated_transform_registration_00f5e88c.factory = create_animated_transform_005d7f80;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    animated_transform_registration_00f5e88c.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&animated_transform_registration_00f5e88c);
    return head;
}
// Main 005D7FB0, 5 bytes. Return the real registration result.
void** __cdecl start_animated_transform_registration_005d7fb0() {
    return initialize_animated_transform_registration_005d7fc0();
}
}
