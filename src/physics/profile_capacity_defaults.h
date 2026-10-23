#pragma once

#include "rts_profile_default_set.h"
#include "menus/session_profile.h"

namespace nr::physics {
extern RtsProfileDefaultSet capacity_default_set_008d35fc;
extern void* const capacity_default_table_006f244c[2];
extern volatile std::int32_t capacity_default_limit_00743934;
// These two fields belong to an unresolved enclosing profile.
extern std::uint8_t capacity_profile_destination_008d39ea[];
extern std::uint8_t capacity_profile_parsed_008d39ee[];
extern "C" void* const default_set_constructor_import_006e963c;
extern "C" void* const default_set_destructor_import_006e9638;
void __cdecl initialize_capacity_default_004ccc50();
void __cdecl construct_capacity_default_004ccc60();
void __cdecl register_capacity_default_exit_004ccc80();
void __cdecl destroy_capacity_default_004ccc90();
void __fastcall reset_capacity_default_004cd650(RtsProfileDefaultSet*, void*);
RtsProfileDefaultSet* __fastcall delete_capacity_default_004cd6a0(RtsProfileDefaultSet*, void*, std::uint8_t);
std::uint8_t* __cdecl capacity_session_state_004552c0();
RtsProfileDefaultSet* __fastcall construct_default_set_005cfde0(RtsProfileDefaultSet*, void*);
void __fastcall destroy_default_set_005cfde6(RtsProfileDefaultSet*, void*);
}
