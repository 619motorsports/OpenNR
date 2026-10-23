#include "profile_capacity_defaults.h"
#include "rts_profile.h"

namespace nr::physics {
// RTS 10025424: the complete two-slot abstract interface.
void* const rts_default_set_table_10025424[2] = {
    reinterpret_cast<void*>(&rts_delete_default_set_10012850),
    reinterpret_cast<void*>(&rts_profile_purecall_10016732)
};
// Main 006F244C: the complete two-slot concrete interface.
void* const capacity_default_table_006f244c[2] = {
    reinterpret_cast<void*>(&delete_capacity_default_004cd6a0),
    reinterpret_cast<void*>(&reset_capacity_default_004cd650)
};
// Main 008D35FC: eight writable loader-zero bytes before the independent float.
RtsProfileDefaultSet capacity_default_set_008d35fc{};
// Main 00743934: one signed DWORD, initially twenty.
volatile std::int32_t capacity_default_limit_00743934 = 20;
// Main IAT cells 006E963C and 006E9638: implementation glue, eight bytes.
extern "C" void* const default_set_constructor_import_006e963c = reinterpret_cast<void*>(&rts_construct_default_set_10012820);
extern "C" void* const default_set_destructor_import_006e9638 = reinterpret_cast<void*>(&rts_destroy_default_set_10012840);
}
