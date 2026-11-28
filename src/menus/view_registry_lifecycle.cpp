#include "view_registry.h"
#include "runtime/rts.h"

namespace nr2003::menus {

// Main 00610890.
ViewRegistry* __cdecl get_view_registry_00610890() {
    return load_registry<::_memAlloc>(view_registry_00f728a4, view_registry_array_00f728d0);
}

// Main 00610B90.
ViewRegistry* __fastcall initialize_view_registry_00610b90(ViewRegistry* registry, void*) {
    return initialize_registry_fields<::_memAlloc>(registry, view_registry_array_00f728d0);
}

}
