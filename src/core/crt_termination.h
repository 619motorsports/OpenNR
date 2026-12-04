#pragma once

#include "crt_error.h"

namespace nr2003::core {

extern std::uint8_t crt_exit_returns_00f9f234;
extern std::int32_t crt_exit_started_00f9f238;
extern std::int32_t crt_exit_finished_00f9f23c;
extern ExitFunction crt_preterminators_0071e7d0[4];
extern ExitFunction crt_terminators_0071e7e0[3];
extern HANDLE crt_exit_handle_00760b24;
extern HANDLE crt_exit_handle_00760b28;
extern LPTOP_LEVEL_EXCEPTION_FILTER crt_previous_exception_filter_00f9f4e4;
void __cdecl crt_stream_cleanup_006c7c78();
void __cdecl crt_handle_cleanup_006dad79();
void __cdecl crt_restore_exception_filter_006d3b67();
std::int32_t __cdecl crt_flush_all_006d2fa6();
std::int32_t __cdecl crt_close_all_006d2e6c();
void __cdecl crt_run_table_006c7bb6(ExitFunction*, ExitFunction*);
void __cdecl crt_normal_exit_006c7abf(std::int32_t);
void __cdecl crt_cleanup_exit_006c7ae1();
void __cdecl crt_quick_cleanup_exit_006c7af0();
void check_crt_termination_walker();
void check_crt_exit_handles();

}
