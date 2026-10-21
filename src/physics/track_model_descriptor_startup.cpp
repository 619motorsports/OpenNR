#include "track_model_descriptor_startup.h"
#include "track_model_group.h"
#include "track_model_lod.h"
#include "rts_persistent_fields.h"

// The native import is a protected static method; no object layout is implied.
class PersistentLoadingInfo {
protected:
    __declspec(dllimport) static PersistentLoadingInfo** __cdecl getHead();
};
namespace nr::physics {
namespace {
struct LoadingHeadAccess : PersistentLoadingInfo {
    using PersistentLoadingInfo::getHead;
};
}

void** __cdecl main_loading_info_head_005cfcea() {
    return reinterpret_cast<void**>(LoadingHeadAccess::getHead());
}

void** __cdecl initialize_group_registration_005d7e70() {
    group_registration_00f6e320.name = group_registration_name_00754688;
    group_registration_00f6e320.factory = create_model_group_005d7e30;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    group_registration_00f6e320.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&group_registration_00f6e320);
    return head;
}
void** __cdecl initialize_lod_registration_005d7ee0() {
    lod_registration_00f5e8d4.name = lod_registration_name_00754698;
    lod_registration_00f5e8d4.factory = create_model_lod_005d7ea0;
    auto* head = main_loading_info_head_005cfcea();
    const auto previous = persistent_detail::word(head);
    lod_registration_00f5e8d4.next = persistent_detail::pointer(previous);
    persistent_detail::word(head) = persistent_detail::address(&lod_registration_00f5e8d4);
    return head;
}

// These native CRT entries tail-transfer into their complete registration bodies.
__declspec(naked) void** __cdecl start_group_registration_005d7e60() {
    __asm { jmp initialize_group_registration_005d7e70 }
}
__declspec(naked) void** __cdecl start_lod_registration_005d7ed0() {
    __asm { jmp initialize_lod_registration_005d7ee0 }
}
}
