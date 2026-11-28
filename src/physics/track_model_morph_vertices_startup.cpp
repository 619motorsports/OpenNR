#include "track_model_morph_vertices.h"
#include "rts_persistent_fields.h"

namespace nr::physics {
void** __cdecl initialize_morph_vertices_registration_005d8310() {
    morph_vertices_registration_00f5e8bc.name = morph_vertices_registration_name_00754774;
    morph_vertices_registration_00f5e8bc.factory = create_model_morph_vertices_005d82c0;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    morph_vertices_registration_00f5e8bc.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&morph_vertices_registration_00f5e8bc);
    return head;
}
// Main 005D8300, 5 bytes. Return the real registration result.
void** __cdecl start_morph_vertices_registration_005d8300() {
    return initialize_morph_vertices_registration_005d8310();
}
}
