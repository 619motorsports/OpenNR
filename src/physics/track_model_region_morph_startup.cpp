#include "track_model_region_morph_internal.h"

namespace nr::physics {
void** __cdecl initialize_region_morph_registration_005d8290() {
    region_morph_registration_00f6e344.name = region_morph_registration_name_00754754;
    region_morph_registration_00f6e344.factory = create_region_morph_005d8240;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    region_morph_registration_00f6e344.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&region_morph_registration_00f6e344);
    return head;
}
// Main 005D8280, 5 bytes. Return the real registration result.
void** __cdecl start_region_morph_registration_005d8280() {
    return initialize_region_morph_registration_005d8290();
}
}
