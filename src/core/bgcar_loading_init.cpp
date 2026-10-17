#include "bgcar_loading_init.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::core {
// NR2003.exe 005BEEC0..005BEEE7. The receiver link precedes head publication.
__declspec(noinline) void** __cdecl initialize_bgcar_loading_005beec0() {
    *reinterpret_cast<const char* volatile*>(bgcar_loading_info_00ee1058 + 4) = bgcar_descriptor_name_00752f24;
    *reinterpret_cast<BgCarLoadingFactory volatile*>(bgcar_loading_info_00ee1058 + 8) = create_bgcar_descriptor_005bede0;
    auto* head = loading_info_head_005cfcea();
    void* old_head = *static_cast<void* volatile*>(head);
    *reinterpret_cast<void* volatile*>(bgcar_loading_info_00ee1058) = old_head;
    *static_cast<void* volatile*>(head) = bgcar_loading_info_00ee1058;
    return head;
}

// NR2003.exe 005BEEB0..005BEEB4. The native wrapper is a direct tail jump.
void** __cdecl begin_bgcar_loading_005beeb0() {
    return initialize_bgcar_loading_005beec0();
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
