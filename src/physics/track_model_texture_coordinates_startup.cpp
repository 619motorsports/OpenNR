#include "track_model_texture_coordinates.h"
#include "rts_persistent_fields.h"

namespace nr::physics {
void** __cdecl initialize_texture_coordinates_registration_005d8190() {
    texture_coordinates_registration_00f6e374.name = texture_coordinates_registration_name_00754720;
    texture_coordinates_registration_00f6e374.factory = create_model_texture_coordinates_005d8150;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    texture_coordinates_registration_00f6e374.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&texture_coordinates_registration_00f6e374);
    return head;
}
__declspec(naked) void** __cdecl start_texture_coordinates_registration_005d8180() {
    __asm { jmp initialize_texture_coordinates_registration_005d8190 }
}
}
