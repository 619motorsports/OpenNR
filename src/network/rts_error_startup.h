#pragma once
#include "../platform/msvc_alias.h"

#include "rts_error_console.h"

namespace nr2003::network {
using RtsErrorRoutine = void (__cdecl*)();

// Native PUSHAD order. These words retain the custom callback register interface.
// The ESP slot is bookkeeping. POPAD does not restore it.
struct RtsErrorRegisters {
    std::uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax, flags;
};
NR_ASSERT_LAYOUT_32((sizeof(RtsErrorRegisters) == 36), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsErrorRegisters, eax) == 28), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsErrorRegisters, flags) == 32), "");

extern volatile std::uint32_t rts_error_kind_1002b238;
extern char rts_error_newline_1002b240[2];
extern volatile std::uint8_t rts_error_window_1002bcac[];
extern const volatile std::uint8_t rts_error_hex_1002bcb1[];
extern volatile std::uint8_t rts_error_disabled_1002bcc1[];
extern RtsErrorRoutine volatile rts_error_callback_1003bd30;
extern RtsErrorRoutine volatile rts_error_callback_1003bd34;
extern RtsErrorRoutine volatile rts_error_callback_1003bd38;
extern RtsErrorRoutine volatile rts_error_callback_1003bd3c;
extern RtsErrorRoutine volatile rts_error_callback_1003bd40;
extern RtsErrorRoutine volatile rts_error_callback_1003bd44;
extern RtsErrorRoutine volatile rts_error_callback_1003bd48;
extern RtsErrorRoutine volatile rts_error_callback_1003bd4c;
extern RtsErrorRoutine volatile rts_error_callback_1003bd50;
extern RtsErrorRoutine volatile rts_error_callback_1003bd58;
extern RtsErrorRoutine volatile rts_error_callback_1003bd5c;
extern RtsErrorRoutine volatile rts_error_callback_1003bd60;
extern RtsErrorRoutine volatile rts_error_callback_1003bd64;
extern RtsErrorRoutine volatile rts_error_callback_1003bd68;
extern RtsErrorRoutine volatile rts_error_callback_1003bd6c;
extern RtsErrorRoutine volatile rts_error_callback_1003bd70;

extern thread_local RtsErrorRegisters* rts_error_active_registers;
void __cdecl rts_error_invoke(RtsErrorRoutine, RtsErrorRegisters*);
void __cdecl rts_error_format_10014e90(RtsErrorRoutine, std::uint32_t, volatile std::uint32_t*);
void __cdecl rts_error_print_10015018(const char*, ...);
void __cdecl rts_error_offset_print_1001503b(std::uint32_t, const char*, ...);
void __cdecl rts_error_xy_print_10015056(std::uint32_t, std::uint32_t, const char*, ...);
void __cdecl rts_error_xy_attribute_print_10015080(std::uint32_t, std::uint32_t, std::uint32_t, const char*, ...);
void __cdecl rts_error_buffer_print_100150bb(std::uint32_t, const char*, ...);
void __cdecl rts_error_debugger_print_10004ed0(const char*, ...);
void __cdecl rts_error_window_10015345(std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl rts_error_clear_10015377();
void __cdecl rts_error_cursor_10015325();
void __cdecl rts_error_output_100150d6();
void __cdecl rts_error_offset_output_1001510c();
void __cdecl rts_error_attribute_output_10015127();
void __cdecl rts_error_raw_output_10015143();
void __cdecl rts_error_hex_upper_10015149();
void __cdecl rts_error_hex_lower_10015163();
void __cdecl rts_error_unsigned_1001517f();
void __cdecl rts_error_signed_100151ad();
void __cdecl rts_error_signed_wide_100151e7();
void __cdecl rts_error_unsigned_wide_10015241();
void __cdecl rts_error_character_10015289();
void __cdecl rts_error_return_10015017();
void __cdecl rts_error_return_10004f10();
void __cdecl rts_error_return_10004f20();
void __cdecl rts_error_return_10004f30();
void __cdecl rts_error_return_10004f40();
void __cdecl rts_error_return_10004f50();
void __cdecl rts_error_return_10004f60();
void __cdecl rts_error_return_10004f70();
void __cdecl rts_error_return_10004f80();
void __cdecl rts_error_return_10004f90();
void __cdecl rts_error_return_10004fa0();
void __cdecl rts_error_return_10004fb0();
void __cdecl rts_error_return_10004fc0();
void __cdecl rts_error_return_10004fd0();
}
