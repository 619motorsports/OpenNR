#include "track_model_transform.h"
#include "rts_persistent_fields.h"

namespace nr::physics {
void** __cdecl initialize_transform_registration_005d8030() {
    transform_registration_00f6e3c8.name = transform_registration_name_007546e0;
    transform_registration_00f6e3c8.factory = create_model_transform_005d7ff0;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    transform_registration_00f6e3c8.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&transform_registration_00f6e3c8);
    return head;
}
__declspec(naked) void** __cdecl start_transform_registration_005d8020() {
    __asm { jmp initialize_transform_registration_005d8030 }
}
}
