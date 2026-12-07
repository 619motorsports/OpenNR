#include "../platform/msvc_alias.h"
#include "session_result_native_construction.h"
#include "recording_session_results.h"
#include "session_results_table.h"
#include "menus/resource_objects.h"
#include "menus/session_result_base_empty.h"
#include "menus/session_result_empty_slot.h"

namespace nr2003::network {
// Main 00539830.
void __cdecl empty_result_phase_00539830() {}

struct SessionResultBaseMethods {
    decltype(&SessionResults::reset_results_00539730) reset_results;
    decltype(&SessionResultTransport::clear_mode_flags_005397d0) clear_mode_flags;
    decltype(&SessionResults::reset_clocks_005397e0) reset_clocks;
    decltype(&empty_result_phase_00539830) empty_phase;
    decltype(&menus::BaseResultSink::empty_0041b370) empty_index[4];
    decltype(&menus::BaseResultSink::empty_0041b3b0) empty[2];
    decltype(&menus::DefaultResultSink::accept_0041b3d0) accept;
    decltype(&menus::pure_call_006c4ac0) pure_call[11];
};
NR_ASSERT_LAYOUT_32((sizeof(SessionResultBaseMethods) == 88), "");

// Main 006ECC20.
const SessionResultBaseMethods session_result_base_table_006ecc20{
    &SessionResults::reset_results_00539730,
    &SessionResultTransport::clear_mode_flags_005397d0,
    &SessionResults::reset_clocks_005397e0,
    &empty_result_phase_00539830,
    {
        &menus::BaseResultSink::empty_0041b370,
        &menus::BaseResultSink::empty_0041b380,
        &menus::BaseResultSink::empty_0041b390,
        &menus::BaseResultSink::empty_0041b3a0,
    },
    {&menus::BaseResultSink::empty_0041b3b0, &menus::BaseResultSink::empty_0041b3c0},
    &menus::DefaultResultSink::accept_0041b3d0,
    {
        &menus::pure_call_006c4ac0, &menus::pure_call_006c4ac0, &menus::pure_call_006c4ac0,
        &menus::pure_call_006c4ac0, &menus::pure_call_006c4ac0, &menus::pure_call_006c4ac0,
        &menus::pure_call_006c4ac0, &menus::pure_call_006c4ac0, &menus::pure_call_006c4ac0,
        &menus::pure_call_006c4ac0, &menus::pure_call_006c4ac0,
    },
};

}
