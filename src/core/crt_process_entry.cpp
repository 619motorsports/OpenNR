#include "crt_process_startup.h"
#include "crt_heap_startup.h"
#include "crt_descriptor_startup.h"
#include "application.h"
#include "network/crt_thread.h"

using MainVersionImport = DWORD (WINAPI*)();
extern "C" MainVersionImport volatile main_GetVersion_006e9128;

namespace nr2003::core {

// Main 006C6600; scope 006FFA78, filter 006C66E9, handler 006C66FD.
void __cdecl crt_process_entry_006c6600() {
    const auto version = main_GetVersion_006e9128();
    const auto minor = (version >> 8) & 0xffu;
    const auto major = version & 0xffu;
    static_cast<volatile std::uint32_t&>(crt_os_minor_00f9f20c) = minor;
    static_cast<volatile std::uint32_t&>(crt_os_major_00f9f208) = major;
    static_cast<volatile std::uint32_t&>(crt_os_version_00f9f204) = (major << 8) + minor;
    static_cast<volatile std::uint32_t&>(crt_os_build_00f9f200) = version >> 16;
    if (crt_initialize_heap_006d0f25(1) == 0) {
        crt_fatal_exit_006c672d(28);
    }
    if (initialize_thread_tls_006cfa74() == 0) {
        crt_fatal_exit_006c672d(16);
    }
    volatile DWORD status_code = 0;
    __try {
        initialize_crt_descriptors_006d0ba0();
        crt_command_line_00fafcb4 = GetCommandLineA();
        crt_environment_block_00f9f1f0 = crt_get_environment_006d0a6e();
        crt_initialize_arguments_006d0821();
        crt_initialize_environment_006d0768();
        crt_run_initializers_006c7a92();
        STARTUPINFOA startup;
        startup.dwFlags = 0;
        GetStartupInfoA(&startup);
        const auto command = crt_argument_tail_006d0710();
        const auto show = (startup.dwFlags & STARTF_USESHOWWINDOW) != 0
            ? static_cast<int>(startup.wShowWindow) : 10;
        const auto instance = GetModuleHandleA(nullptr);
        const auto result = win_main_005f5180(instance, nullptr, command, show);
        crt_normal_exit_006c7abf(static_cast<std::int32_t>(result));
    } __except (crt_exception_filter_006d0598(
        status_code = GetExceptionCode(), GetExceptionInformation())) {
        crt_immediate_exit_006c7ad0(static_cast<std::int32_t>(status_code));
    }
}

}
