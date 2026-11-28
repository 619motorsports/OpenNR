#include <cstdint>
#include <windows.h>

namespace nr::graphics {
using Word = std::uint32_t;
using Int = std::int32_t;
using Initializer = void (__cdecl*)();
using DllCallback = BOOL (WINAPI*)(HINSTANCE, DWORD, LPVOID);

extern "C" {
Int __cdecl rendserv_crt_initialize_heap_1002e344(Int);
void __cdecl rendserv_crt_destroy_heap_1002e3a1();
Int __cdecl rendserv_crt_init_tls_1002dc0b();
void __cdecl rendserv_crt_delete_tls_1002dc5f();
void __cdecl rendserv_crt_free_thread_data_1002dcf7(void*);
void __cdecl rendserv_crt_lowio_init_1002c704();
void __cdecl rendserv_crt_lowio_drop_1002c8c0();
void __cdecl rendserv_crt_detach_exit_1002976e();
void __cdecl rendserv_crt_make_argv_1002de50();
void __cdecl rendserv_crt_make_environ_1002dd97();
char* __cdecl rendserv_crt_capture_environment_1002e09d();
BOOL WINAPI rendserv_dll_main_10005d50(HINSTANCE, DWORD, LPVOID);
void __cdecl rendserv_crt_initialize_math_10029110();
void __cdecl rendserv_crt_init_exit_100291f9();
void __cdecl rendserv_crt_stream_init_1002988a();
void __cdecl rendserv_crt_initialize_acp_10031a8d();
}

extern const char* rendserv_command_line_10057904;
extern char* rendserv_environment_block_10042e38;
extern volatile Int rendserv_exit_in_progress_10042e28;

volatile Word rendserv_version_build_10042df0;
volatile Word rendserv_version_major_minor_10042df4;
volatile Word rendserv_version_major_10042df8;
volatile Word rendserv_version_minor_10042dfc;
volatile Int rendserv_process_attaches_10042e34;
DllCallback volatile rendserv_raw_dll_callback_10057908;

// 10029834. Skip null cells, but keep reads live across callbacks.
extern "C" void __cdecl rendserv_call_initializers_10029834(
    const volatile Initializer* first, const volatile Initializer* end) {
    for (; first < end; ++first)
        if (const auto init = *first) init();
}

// 1002971F. Run math and C setup before the supplied C++ range.
extern "C" void __cdecl rendserv_initialize_module_1002971f(
    const volatile Initializer* cpp_first, const volatile Initializer* cpp_end) {
    constexpr Initializer c_initializers_100382a4[]{
        nullptr, rendserv_crt_init_exit_100291f9, rendserv_crt_stream_init_1002988a,
        rendserv_crt_initialize_acp_10031a8d,
    };
    rendserv_crt_initialize_math_10029110();
    rendserv_call_initializers_10029834(c_initializers_100382a4, c_initializers_100382a4 + 4);
    rendserv_call_initializers_10029834(cpp_first, cpp_end);
}

namespace {
#pragma warning(push)
#pragma warning(disable: 4996) // Keep the original GetVersion result.
Word read_legacy_version() { return GetVersion(); }
#pragma warning(pop)

// 10029D6A. The PE entry supplies the complete module initializer group.
BOOL crt_dispatch(DWORD reason, Initializer initialize_module) {
    switch (reason) {
    case DLL_PROCESS_ATTACH: {
        rendserv_version_build_10042df0 = read_legacy_version();
        if (!rendserv_crt_initialize_heap_1002e344(1)) return FALSE;
        const auto major = rendserv_version_build_10042df0 & 0xffu;
        const auto minor = (rendserv_version_build_10042df0 >> 8) & 0xffu;
        rendserv_version_build_10042df0 = rendserv_version_build_10042df0 >> 16;
        rendserv_version_major_10042df8 = major;
        rendserv_version_minor_10042dfc = minor;
        rendserv_version_major_minor_10042df4 = (major << 8) | minor;
        if (!rendserv_crt_init_tls_1002dc0b()) {
            rendserv_crt_destroy_heap_1002e3a1();
            return FALSE;
        }
        rendserv_command_line_10057904 = GetCommandLineA();
        rendserv_environment_block_10042e38 = rendserv_crt_capture_environment_1002e09d();
        rendserv_crt_lowio_init_1002c704();
        rendserv_crt_make_argv_1002de50();
        rendserv_crt_make_environ_1002dd97();
        initialize_module();
        rendserv_process_attaches_10042e34 = rendserv_process_attaches_10042e34 + 1;
        break;
    }
    case DLL_PROCESS_DETACH:
        if (rendserv_process_attaches_10042e34 <= 0) return FALSE;
        rendserv_process_attaches_10042e34 = rendserv_process_attaches_10042e34 - 1;
        if (!rendserv_exit_in_progress_10042e28) rendserv_crt_detach_exit_1002976e();
        rendserv_crt_lowio_drop_1002c8c0();
        rendserv_crt_delete_tls_1002dc5f();
        rendserv_crt_destroy_heap_1002e3a1();
        break;
    case DLL_THREAD_DETACH:
        rendserv_crt_free_thread_data_1002dcf7(nullptr);
        break;
    }
    return TRUE;
}

} // namespace

// 10029E43 with an explicit dependency on the module's initializer group.
extern "C" BOOL __cdecl rendserv_dispatch_dll_event_10029e43(
    HINSTANCE module, DWORD reason, LPVOID reserved, Initializer initialize_module) {
    if (reason == DLL_PROCESS_DETACH && rendserv_process_attaches_10042e34 == 0) return FALSE;
    if (reason == DLL_PROCESS_ATTACH || reason == DLL_THREAD_ATTACH) {
        if (const auto callback = rendserv_raw_dll_callback_10057908)
            if (!callback(module, reason, reserved)) return FALSE;
        if (!crt_dispatch(reason, initialize_module)) return FALSE;
    }
    auto result = rendserv_dll_main_10005d50(module, reason, reserved);
    if (reason == DLL_PROCESS_ATTACH && !result) crt_dispatch(DLL_PROCESS_DETACH, initialize_module);
    if (reason == DLL_PROCESS_DETACH || reason == DLL_THREAD_DETACH) {
        if (!crt_dispatch(reason, initialize_module)) return FALSE;
        if (result)
            if (const auto callback = rendserv_raw_dll_callback_10057908)
                result = callback(module, reason, reserved);
    }
    return result;
}

} // namespace nr::graphics
