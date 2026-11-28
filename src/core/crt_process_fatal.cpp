#include "crt_process_startup.h"

#pragma runtime_checks("", off)
// Keep the native return path without reusing the public argument home.
#pragma optimize("", off)
namespace nr2003::core {

// Main 006C672D..006C6750. Read the error home after the optional banner.
__declspec(noinline) void __cdecl crt_fatal_exit_006c672d(volatile std::int32_t code) {
    if (*static_cast<const volatile std::int32_t*>(&crt_error_mode_00f9f1f8) == 1)
        crt_error_banner_006d102a();
    crt_error_write_006d1063(code);
    using Exit = void (WINAPI*)(UINT);
    auto* const volatile exit_process = reinterpret_cast<Exit>(&ExitProcess);
    exit_process(255);
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
