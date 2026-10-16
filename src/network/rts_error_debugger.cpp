#include "rts_error_startup.h"
#include "rts_message_format.h"
#include <windows.h>

namespace nr2003::network {
namespace {
void __cdecl debugger(char* buffer, const char* pattern, const void* arguments) {
    struct {
        decltype(&::OutputDebugStringA) volatile output;
        char* volatile buffer;
    } captured;
    captured.buffer = buffer;
    rts_format_buffer_arguments_10016e7c(captured.buffer, pattern, arguments);
    captured.output = &::OutputDebugStringA;
    captured.output(captured.buffer);
    captured.output(rts_error_newline_1002b240);
}
}

// rts.dll 10004ED0, 61 bytes. Keep the actual 256-byte stack buffer and variadic argument address.
__declspec(naked) void __cdecl rts_error_debugger_print_10004ed0(const char*, ...) {
    __asm {
        mov ecx, [esp + 4]
        sub esp, 100h
        lea eax, [esp + 108h]
        lea edx, [esp]
        push esi
        push eax
        push ecx
        push edx
        call debugger
        add esp, 12
        pop esi
        add esp, 100h
        ret
    }
}

// rts.dll 10016E7C, 81 bytes. Only four fields of the native 32-byte stream receive initial values.
std::int32_t __cdecl rts_format_buffer_arguments_10016e7c(char* output, const char* pattern, const void* arguments) {
    struct {
        nr::physics::RtsFile stream;
        volatile std::int32_t result;
    } captured;
    auto& stream = captured.stream;
    const auto target = static_cast<char* volatile&>(output);
    const auto actual_arguments = static_cast<const void* volatile&>(arguments);
    stream.base = target;
    stream.cursor = target;
    const auto actual_pattern = static_cast<const char* volatile&>(pattern);
    stream.flags = 0x42;
    stream.count = 0x7FFFFFFF;
    captured.result = rts_format_stream_10018459(&stream, actual_pattern, actual_arguments);
    const auto remaining = static_cast<std::uint32_t>(stream.count) - 1u;
    stream.count = static_cast<std::int32_t>(remaining);
    if (static_cast<std::int32_t>(remaining) >= 0) {
        *reinterpret_cast<volatile std::uint8_t*>(stream.cursor) &= 0;
    } else {
        rts_flush_character_10018341(0, &stream);
    }
    return captured.result;
}
}
