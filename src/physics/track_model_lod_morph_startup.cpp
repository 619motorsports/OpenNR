#include "track_model_lod_morph.h"
#include "rts_persistent_fields.h"

namespace nr::physics {
void** __cdecl initialize_lod_morph_registration_005d8390() {
    lod_morph_registration_00f5e898.name = lod_morph_registration_name_00754790;
    lod_morph_registration_00f5e898.factory = create_lod_morph_005d8340;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    lod_morph_registration_00f5e898.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&lod_morph_registration_00f5e898);
    return head;
}
// Main 005D8380, 5 bytes. Return the real registration result.
void** __cdecl start_lod_morph_registration_005d8380() {
    return initialize_lod_morph_registration_005d8390();
}
}
