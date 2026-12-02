#include "crt_process_startup.h"

// === src/core/crt_process_fatal.cpp ===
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
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/crt_process_initializers.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::core {

// Main 006C7A92..006C7ABE. Capture the optional callback before either table.
__declspec(noinline) void __cdecl crt_run_initializers_006c7a92() {
    const auto optional = *static_cast<ExitFunction volatile*>(&crt_optional_initializer_0075cb98);
    if (optional) optional();
    crt_run_table_006c7bb6(crt_c_initializers_0071e7b4, crt_c_initializers_0071e7b4 + 6);
    auto* const begin = crt_cpp_initializers_0071b000;
    crt_run_table_006c7bb6(begin, begin + 0x37b0u / sizeof(ExitFunction));
}

}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/crt_process_argument_tail.cpp ===
namespace nr2003::core {

// Main 006D0710..006D0767. Multibyte trail bytes can contain a quote.
__declspec(noinline) char* __cdecl crt_argument_tail_006d0710() {
    if (*static_cast<const volatile std::int32_t*>(&crt_multibyte_initialized_00fafca8) == 0) {
        crt_initialize_multibyte_006d63b9();
    }
    auto* cursor = reinterpret_cast<const volatile unsigned char*>(
        *static_cast<char* const volatile*>(&crt_command_line_00fafcb4));
    unsigned char value = *cursor;
    if (value == '"') {
        for (;;) {
            value = cursor[1];
            ++cursor;
            if (value == '"' || value == 0) break;
            if (crt_is_lead_byte_006d753e(value) != 0) ++cursor;
        }
        if (*cursor == '"') ++cursor;
    } else if (value > 0x20) {
        do {
            ++cursor;
        } while (*cursor > 0x20);
    }
    while ((value = *cursor) != 0 && value <= 0x20) ++cursor;
    return reinterpret_cast<char*>(const_cast<unsigned char*>(cursor));
}

}

// === src/core/crt_process_startup_data.cpp ===
namespace nr2003::core {

ExitFunction crt_optional_initializer_0075cb98 = crt_initialize_math_006c4e62;

}
