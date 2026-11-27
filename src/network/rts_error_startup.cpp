#include "rts_error_startup.h"
#include "physics/rts_custom_memory.h"

namespace nr2003::network {
namespace {
void __cdecl begin(volatile std::uint8_t* scratch) {
    rts_error_callback_1003bd6c = reinterpret_cast<RtsErrorRoutine>(rts_runtime_set_debug_memory_10014fe5);
    rts_error_callback_1003bd58 = reinterpret_cast<RtsErrorRoutine>(rts_console_get_memory_10015011);
    rts_error_callback_1003bd70 = reinterpret_cast<RtsErrorRoutine>(rts_error_print_10015018);
    rts_error_callback_1003bd3c = rts_error_return_10004f10;
    rts_error_callback_1003bd5c = reinterpret_cast<RtsErrorRoutine>(rts_error_offset_print_1001503b);
    rts_error_callback_1003bd50 = reinterpret_cast<RtsErrorRoutine>(rts_error_buffer_print_100150bb);
    rts_error_callback_1003bd4c = rts_error_return_10015017;
    rts_error_callback_1003bd44 = rts_error_return_10004f50;
    rts_error_callback_1003bd40 = reinterpret_cast<RtsErrorRoutine>(rts_error_window_10015345);
    rts_error_callback_1003bd64 = rts_error_clear_10015377;
    rts_error_callback_1003bd60 = reinterpret_cast<RtsErrorRoutine>(rts_console_set_attribute_100153ba);
    rts_error_callback_1003bd30 = reinterpret_cast<RtsErrorRoutine>(rts_error_xy_print_10015056);
    rts_error_callback_1003bd48 = reinterpret_cast<RtsErrorRoutine>(rts_error_xy_attribute_print_10015080);
    rts_error_callback_1003bd34 = reinterpret_cast<RtsErrorRoutine>(rts_console_xy_attribute_100153da);
    rts_error_callback_1003bd38 = reinterpret_cast<RtsErrorRoutine>(rts_console_xy_character_10015408);
    rts_error_callback_1003bd68 = reinterpret_cast<RtsErrorRoutine>(rts_console_xy_character_attribute_10015435);
    std::uint32_t index = 0;
    std::uint8_t value;
    do {
        value = *reinterpret_cast<volatile std::uint8_t*>(rts_error_device_1002b234 + index);
        *reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uint32_t>(scratch) + index) = value;
        ++index;
    } while (value != 0);
    switch (*scratch) {
    case 'A': case 'a': rts_error_kind_1002b238 = 1; break;
    case 'C': case 'c': rts_error_kind_1002b238 = 3; break;
    case 'F': case 'f': rts_error_kind_1002b238 = 2; break;
    case 'N': case 'n': rts_error_kind_1002b238 = 0; break;
    default: break;
    }
    if (nr::physics::rts_memory_windows_version_10014b60() != 3) return;
    const auto getter = reinterpret_cast<std::uint32_t (__cdecl*)()>(rts_error_callback_1003bd58);
    if (getter() != 0xB0000) return;
    rts_error_callback_1003bd70 = reinterpret_cast<RtsErrorRoutine>(rts_error_debugger_print_10004ed0);
    rts_error_callback_1003bd3c = rts_error_return_10004f10;
    rts_error_callback_1003bd5c = rts_error_return_10004f20;
    rts_error_callback_1003bd50 = rts_error_return_10004f30;
    rts_error_callback_1003bd4c = rts_error_return_10004f40;
    rts_error_callback_1003bd44 = rts_error_return_10004f50;
    rts_error_callback_1003bd40 = rts_error_return_10004f60;
    rts_error_callback_1003bd64 = rts_error_return_10004f70;
    rts_error_callback_1003bd60 = rts_error_return_10004f80;
    rts_error_callback_1003bd30 = rts_error_return_10004f90;
    rts_error_callback_1003bd48 = rts_error_return_10004fa0;
    rts_error_callback_1003bd34 = rts_error_return_10004fb0;
    rts_error_callback_1003bd38 = rts_error_return_10004fc0;
    rts_error_callback_1003bd68 = rts_error_return_10004fd0;
}
}

// rts.dll 10004CD0, 437 bytes. This normal cdecl entry retains its actual four-byte copy scratch and ECX pop.
__declspec(naked) std::uint32_t __cdecl rts_runtime_error_begin_10004cd0() {
    __asm {
        push ecx
        mov eax, esp
        push eax
        call begin
        add esp, 4
        mov eax, 1
        pop ecx
        _emit 0c3h
    }
}

// These fourteen complete native bodies are genuine one-byte RET callbacks.
#define RTS_ERROR_RETURN(name) __declspec(naked) void __cdecl name() { __asm _emit 0c3h }
RTS_ERROR_RETURN(rts_error_return_10015017)
void __cdecl rts_error_return_10004f10() {}
void __cdecl rts_error_return_10004f20() {}
void __cdecl rts_error_return_10004f30() {}
void __cdecl rts_error_return_10004f40() {}
void __cdecl rts_error_return_10004f50() {}
void __cdecl rts_error_return_10004f60() {}
void __cdecl rts_error_return_10004f70() {}
void __cdecl rts_error_return_10004f80() {}
void __cdecl rts_error_return_10004f90() {}
RTS_ERROR_RETURN(rts_error_return_10004fa0)
RTS_ERROR_RETURN(rts_error_return_10004fb0)
RTS_ERROR_RETURN(rts_error_return_10004fc0)
RTS_ERROR_RETURN(rts_error_return_10004fd0)
#undef RTS_ERROR_RETURN
}
