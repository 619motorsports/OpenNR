#pragma once
#include "../platform/msvc_alias.h"

#include "menus/rts_profile_defaults.h"

namespace nr::physics {
struct RtsProfileDefaultSet {
    void* const* table;
    RtsProfileDefaultSet* next;
};
NR_ASSERT_LAYOUT_32((sizeof(RtsProfileDefaultSet) == 8), "");
extern void* const rts_default_set_table_10025424[2];
RtsProfileDefaultSet* __fastcall rts_construct_default_set_10012820(RtsProfileDefaultSet*, void*);
void __fastcall rts_destroy_default_set_10012840(RtsProfileDefaultSet*, void*);
RtsProfileDefaultSet* __fastcall rts_delete_default_set_10012850(RtsProfileDefaultSet*, void*, std::uint8_t);
}
