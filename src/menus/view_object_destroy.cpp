#include "menus/view_object.h"
#include "menus/view_registry_dispose.h"

namespace nr2003::menus {

void __cdecl mem_free_005cfccc(void*);

// Main 00613900..00613921 reads the public delete BYTE after disposal.
__declspec(noinline) void* __fastcall destroy_view_object_00613900(void* view, void*, std::uint32_t flags) {
    dispose_view_object_006135c0(view, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&flags) & 1) != 0 && view)
        mem_free_005cfccc(view);
    return view;
}

}
