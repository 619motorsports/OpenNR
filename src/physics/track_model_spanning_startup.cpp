#include "track_model_spanning.h"
#include "rts_persistent_fields.h"

namespace nr::physics {
void** __cdecl initialize_spanning_registration_005d8490() {
    spanning_registration_00f5e8f8.name = spanning_registration_name_007547d0;
    spanning_registration_00f5e8f8.factory = create_spanning_005d8440;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    spanning_registration_00f5e8f8.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&spanning_registration_00f5e8f8);
    return head;
}
// Main 005D8480, 5 bytes. Return the real registration result.
void** __cdecl start_spanning_registration_005d8480() {
    return initialize_spanning_registration_005d8490();
}
}
