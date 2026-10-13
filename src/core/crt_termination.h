#pragma once

#include "crt_error.h"

namespace nr2003::core {

extern std::uint8_t crt_exit_returns_00f9f234;
extern std::int32_t crt_exit_started_00f9f238;
extern std::int32_t crt_exit_finished_00f9f23c;
extern ExitFunction crt_preterminators_0071e7d0[4];
extern ExitFunction crt_terminators_0071e7e0[3];
void __cdecl crt_run_table_006c7bb6(ExitFunction*, ExitFunction*);
void __cdecl crt_normal_exit_006c7abf(std::int32_t);
void __cdecl crt_cleanup_exit_006c7ae1();
void __cdecl crt_quick_cleanup_exit_006c7af0();
void check_crt_termination_walker();

}
