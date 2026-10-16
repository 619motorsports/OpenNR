#include "rts_error_startup.h"

namespace nr2003::network {
// Complete native DWORD scalars and the two-byte debugger line ending.
volatile std::uint32_t rts_error_kind_1002b238 = 1;
char rts_error_newline_1002b240[2] = "\n";
RtsErrorRoutine volatile rts_error_callback_1003bd30 = nullptr;
RtsErrorRoutine volatile rts_error_callback_1003bd34 = nullptr;
RtsErrorRoutine volatile rts_error_callback_1003bd38 = nullptr;
RtsErrorRoutine volatile rts_error_callback_1003bd3c = nullptr;
RtsErrorRoutine volatile rts_error_callback_1003bd40 = nullptr;
RtsErrorRoutine volatile rts_error_callback_1003bd44 = nullptr;
RtsErrorRoutine volatile rts_error_callback_1003bd48 = nullptr;
RtsErrorRoutine volatile rts_error_callback_1003bd4c = nullptr;
RtsErrorRoutine volatile rts_error_callback_1003bd50 = nullptr;
RtsErrorRoutine volatile rts_error_callback_1003bd58 = nullptr;
RtsErrorRoutine volatile rts_error_callback_1003bd5c = nullptr;
RtsErrorRoutine volatile rts_error_callback_1003bd60 = nullptr;
RtsErrorRoutine volatile rts_error_callback_1003bd64 = nullptr;
RtsErrorRoutine volatile rts_error_callback_1003bd68 = nullptr;
RtsErrorRoutine volatile rts_error_callback_1003bd6c = nullptr;
RtsErrorRoutine volatile rts_error_callback_1003bd70 = nullptr;
}
