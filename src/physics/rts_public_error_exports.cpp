#include "rts_startup_providers.h"
#include "network/rts_message_format.h"
#include <cstdarg>

#ifdef _WIN32
extern "C" void (WINAPI* volatile rts_public_exit_process_import)(UINT);
#pragma comment(linker, "/alternatename:_rts_public_exit_process_import=__imp__ExitProcess@4")
extern "C" decltype(&::OutputDebugStringA) volatile rts_public_output_debug_string_import;
#pragma comment(linker, "/alternatename:_rts_public_output_debug_string_import=__imp__OutputDebugStringA@4")
#else
static constexpr void (WINAPI* rts_public_exit_process_import)(UINT) = &::ExitProcess;
static constexpr decltype(&::OutputDebugStringA) rts_public_output_debug_string_import = &::OutputDebugStringA;
#endif

namespace nr::physics {

extern "C" {
extern volatile std::uint32_t rts_public_error_mode_1002b238;
extern RtsFile* volatile rts_public_error_stream_1003bd54;
extern char rts_public_error_newline_1002b242[2];
extern char rts_public_error_caption_1002b244[9];
extern char rts_public_error_line_format_1002b250[4];
extern char rts_public_fatal_newline_1002b254[2];
extern char rts_public_fatal_caption_1002b258[14];
}

namespace {

// 10016ECD, fflush. The second stream load can select the null-stream path.
int flush_error_stream(RtsFile* stream) {
    if (stream == nullptr) return rts_flushall_mode(0);
    rts_lock_file(stream);
    const int result = rts_fflush_lk(stream);
    rts_unlock_file(stream);
    return result;
}

// 10005040. The message box and the stream are mutually exclusive.
int show_error(const char* caption, const char* text) {
    auto* stream = rts_public_error_stream_1003bd54;
    if (stream == nullptr) return ::MessageBoxA(nullptr, text, caption, MB_OK);
    rts_print_stream_10017033(stream, rts_public_error_line_format_1002b250, text);
    return flush_error_stream(rts_public_error_stream_1003bd54);
}

int __cdecl report_error(char* buffer, const char* format, const void* arguments,
                         const char* newline, const char* caption) {
    nr2003::network::rts_format_buffer_arguments_10016e7c(buffer, format, arguments);
    const auto output = rts_public_output_debug_string_import;
    output(buffer);
    output(newline);
    return show_error(caption, buffer);
}

}

// 10004C90, AppErrMessageBox. EAX is the full MessageBoxA result.
extern "C" int __cdecl rts_app_err_message_box_10004c90(const char* caption, const char* text) {
    return ::MessageBoxA(nullptr, text, caption, MB_OK | MB_ICONERROR);
}

// 10004FE0, PapyExitProcess. Ignore the bool and keep the RET after the IAT call.
__declspec(noinline) void __cdecl rts_papy_exit_process_10004fe0(unsigned int code, bool) {
    rts_public_exit_process_import(code);
}

// 10004FF0, _Error. Keep the actual scratch space and original variadic stack address.
extern "C" int __cdecl rts_error_10004ff0(const char* format, ...) {
    char buffer[256];
    std::va_list arguments;
    va_start(arguments, format);
    const auto result = report_error(buffer, format, arguments,
        rts_public_error_newline_1002b242, rts_public_error_caption_1002b244);
    va_end(arguments);
    return result;
}

// 10005080, _Stamp. Stock leaves the arguments and EAX untouched.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
extern "C" void __cdecl rts_stamp_10005080() {}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

// 10005090, _FatalError. The exit call follows the report, including any dialog.
extern "C" void __cdecl rts_fatal_error_10005090(const char* format, ...) {
    char buffer[256];
    std::va_list arguments;
    va_start(arguments, format);
    report_error(buffer, format, arguments, rts_public_fatal_newline_1002b254, rts_public_fatal_caption_1002b258);
    va_end(arguments);
    rts_papy_exit_process_10004fe0(1, true);
}

// 10005150, _Quit. No report or dialog precedes the exit.
extern "C" void __cdecl rts_quit_10005150() {
    rts_papy_exit_process_10004fe0(1, true);
}

// RTS 100051E0. The mode controls the return, not the stream load.
extern "C" RtsFile* __cdecl rts_err_get_file_100051e0() {
    const auto mode = rts_public_error_mode_1002b238;
    auto* stream = rts_public_error_stream_1003bd54;
    return mode == 2 ? stream : nullptr;
}

}
