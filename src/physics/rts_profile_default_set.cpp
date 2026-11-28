#include "rts_profile_default_set.h"
#include "rts_finder_lifecycle.h"
#include "rts_profile.h"
#include <intrin.h>

#pragma intrinsic(_AddressOfReturnAddress)
#pragma runtime_checks("", off)
#pragma optimize("", off)

namespace nr::physics {
// RTS 10025424: the complete two-slot abstract interface.
void* const rts_default_set_table_10025424[2] = {
    reinterpret_cast<void*>(&rts_delete_default_set_10012850),
    reinterpret_cast<void*>(&rts_profile_purecall_10016732)
};
// RTS 10012820, 29 bytes. Publish the initialized fields before registration.
__declspec(noinline) RtsProfileDefaultSet* __fastcall rts_construct_default_set_10012820(RtsProfileDefaultSet* value, void*) {
    volatile RtsProfileDefaultSet* view=value;
    view->next=nullptr;
    view->table=rts_default_set_table_10025424;
    rts_register_profile_defaults_10011e40(value);
    return value;
}

// RTS 10012840, 14 bytes. Restore the base table before unregistration.
__declspec(noinline) void __fastcall rts_destroy_default_set_10012840(RtsProfileDefaultSet* value, void*) {
    volatile RtsProfileDefaultSet* view=value;
    view->table=rts_default_set_table_10025424;
    rts_unregister_profile_defaults_10011e60(value);
}

// RTS 10012850, 30 bytes. Read the public delete byte after destruction.
__declspec(noinline) RtsProfileDefaultSet* __fastcall rts_delete_default_set_10012850(RtsProfileDefaultSet* value, void*, std::uint8_t) {
    auto* flag=reinterpret_cast<volatile std::uint8_t*>(_AddressOfReturnAddress())+4;
    rts_destroy_default_set_10012840(value,nullptr);
    if (*flag&1u)rts_notrack_delete_10001830(value);
    return value;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
