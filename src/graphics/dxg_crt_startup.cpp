#include <windows.h>
#include <cstdint>

namespace nr::graphics {
using Word = std::uint32_t;
using Initializer = void (__cdecl*)();
using DllCallback = BOOL (WINAPI*)(HINSTANCE, DWORD, LPVOID);

std::int32_t __cdecl dxg_crt_initialize_heap_1008cea3(std::int32_t);
void __cdecl dxg_crt_destroy_heap_1008cf00();
std::uint32_t __cdecl dxg_crt_initialize_thread_data_1008c76a();
void __cdecl dxg_crt_shutdown_thread_data_1008c7be();
void __cdecl dxg_crt_free_thread_data_1008c856(void*);
void __cdecl dxg_crt_initialize_descriptors_1008b31e();
void __cdecl dxg_crt_release_descriptors_1008b4da();
char* __cdecl dxg_crt_capture_environment_1008cbfc();
void __cdecl dxg_crt_make_argv_1008c9af();
void __cdecl dxg_crt_make_environ_1008c8f6();
void __cdecl dxg_crt_initialize_exit_list_10085cb5();
void __cdecl dxg_crt_initialize_streams_1008673b();
void __cdecl dxg_crt_initialize_multibyte_10092823();
void __cdecl dxg_crt_install_filter_10092b2a();
void __cdecl dxg_crt_cexit_1008661f();
void __cdecl dxg_crt_initialize_float_10085bcc();
void __cdecl run_dxg_crt_initializers_100866e5(const volatile Initializer*, const volatile Initializer*);
BOOL WINAPI dxg_dll_main_10008e00(HINSTANCE, DWORD, LPVOID);

extern const Initializer dxg_cpp_initializers_100a3000[202];
extern volatile std::int32_t dxg_crt_exit_started_100c7d4c;
extern const char* volatile dxg_crt_command_line_100e18cc;
extern char* volatile dxg_crt_environment_block_100c7d5c;

volatile Word dxg_crt_windows_build_100c7d14;
volatile Word dxg_crt_windows_version_100c7d18;
volatile Word dxg_crt_windows_major_100c7d1c;
volatile Word dxg_crt_windows_minor_100c7d20;
volatile std::int32_t dxg_crt_process_attaches_100c7d58;
DllCallback volatile dxg_raw_dll_callback_100e18d0;
Initializer volatile dxg_float_initializer_100b1904 = dxg_crt_initialize_float_10085bcc;

namespace {
// 100865D0. The native C++ table follows the CRT's own initializers.
void initialize_dxg_module_100865d0() {
    constexpr Initializer c_initializers_100a332c[]{
        nullptr, dxg_crt_initialize_exit_list_10085cb5, dxg_crt_initialize_streams_1008673b,
        dxg_crt_initialize_multibyte_10092823, dxg_crt_install_filter_10092b2a,
    };
    if (const auto initializer = dxg_float_initializer_100b1904) initializer();
    run_dxg_crt_initializers_100866e5(c_initializers_100a332c, c_initializers_100a332c + 5);
    run_dxg_crt_initializers_100866e5(dxg_cpp_initializers_100a3000, dxg_cpp_initializers_100a3000 + 202);
}

// 10086B54. An unsuccessful thread setup rolls back the heap, not the whole CRT.
BOOL dispatch_dxg_crt_10086b54(DWORD reason) {
    switch (reason) {
    case DLL_PROCESS_ATTACH: {
        #pragma warning(suppress : 4996)
        dxg_crt_windows_build_100c7d14 = GetVersion();
        if (!dxg_crt_initialize_heap_1008cea3(1)) return FALSE;
        const auto major = dxg_crt_windows_build_100c7d14 & 0xffu;
        const auto minor = (dxg_crt_windows_build_100c7d14 >> 8) & 0xffu;
        dxg_crt_windows_build_100c7d14 >>= 16;
        dxg_crt_windows_major_100c7d1c = major;
        dxg_crt_windows_minor_100c7d20 = minor;
        dxg_crt_windows_version_100c7d18 = (major << 8) | minor;
        if (!dxg_crt_initialize_thread_data_1008c76a()) {
            dxg_crt_destroy_heap_1008cf00();
            return FALSE;
        }
        dxg_crt_command_line_100e18cc = GetCommandLineA();
        dxg_crt_environment_block_100c7d5c = dxg_crt_capture_environment_1008cbfc();
        dxg_crt_initialize_descriptors_1008b31e();
        dxg_crt_make_argv_1008c9af();
        dxg_crt_make_environ_1008c8f6();
        initialize_dxg_module_100865d0();
        ++dxg_crt_process_attaches_100c7d58;
        break;
    }
    case DLL_PROCESS_DETACH:
        if (dxg_crt_process_attaches_100c7d58 <= 0) return FALSE;
        --dxg_crt_process_attaches_100c7d58;
        if (!dxg_crt_exit_started_100c7d4c) dxg_crt_cexit_1008661f();
        dxg_crt_release_descriptors_1008b4da();
        dxg_crt_shutdown_thread_data_1008c7be();
        dxg_crt_destroy_heap_1008cf00();
        break;
    case DLL_THREAD_DETACH:
        dxg_crt_free_thread_data_1008c856(nullptr);
        break;
    }
    return TRUE;
}
}

// 10086C2D. Raw attach hooks run before the CRT; detach reverses that order.
extern "C" BOOL WINAPI dxg_crt_dll_entry_10086c2d(HINSTANCE module, DWORD reason, LPVOID reserved) {
    if (reason == DLL_PROCESS_DETACH && dxg_crt_process_attaches_100c7d58 == 0) return FALSE;
    if (reason == DLL_PROCESS_ATTACH || reason == DLL_THREAD_ATTACH) {
        if (const auto callback = dxg_raw_dll_callback_100e18d0)
            if (!callback(module, reason, reserved)) return FALSE;
        if (!dispatch_dxg_crt_10086b54(reason)) return FALSE;
    }
    auto result = dxg_dll_main_10008e00(module, reason, reserved);
    if (reason == DLL_PROCESS_ATTACH && !result) dispatch_dxg_crt_10086b54(DLL_PROCESS_DETACH);
    if (reason == DLL_PROCESS_DETACH || reason == DLL_THREAD_DETACH) {
        if (!dispatch_dxg_crt_10086b54(reason)) return FALSE;
        if (result)
            if (const auto callback = dxg_raw_dll_callback_100e18d0) result = callback(module, reason, reserved);
    }
    return result;
}
}
