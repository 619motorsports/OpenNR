#include "view_manager.h"

namespace nr2003::menus {

void* __cdecl get_view_registry_00610890();
void __fastcall remove_registry_resource_00610f50(void*, void*, void*);

void __fastcall notify_view_resource_removed_00613740(void* resource, void*) {
    if (get_view_registry_00610890()) {
        auto* identity = static_cast<void**>(resource)[1];
        remove_registry_resource_00610f50(get_view_registry_00610890(), nullptr, identity);
    }
}

}
