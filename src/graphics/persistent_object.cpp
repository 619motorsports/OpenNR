#include "renderer_clone_methods.h"

namespace nr2003::menus {

void __cdecl mem_free_005cfccc(void*);

void* persistent_object_table_006e97e4[3] = {
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(delete_persistent_object_00401d60)
};

// Main 00401D60.
void* __fastcall delete_persistent_object_00401d60(void* object, void*, std::uint8_t flags) {
    *reinterpret_cast<void** volatile*>(object) = persistent_object_table_006e97e4;
    if ((flags & 1u) != 0) {
        mem_free_005cfccc(object);
    }
    return object;
}

}
