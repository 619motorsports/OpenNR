#include "game_startup_text.h"
#include "game_main.h"
#include "task_thread.h"
#include "crt_formatted_output.h"

namespace nr2003::core {

volatile LONG startup_log_signal_007566fc[1]{-1};

// The first formatting call turns this into the wide format "%.63S".
const std::uint16_t startup_log_format_007567f0[] = {'%', '%', '.', '%', 'd', 'S', 0};

// Main 0061CD40..0061CDD1 retains both formatting calls and the native empty-path read.
void __cdecl begin_0061cd40(const char* name, const char* directory) {
    std::uint16_t format[32];
    initialize_task_signal_005f8f30(startup_log_signal_007566fc);
    const auto* saved_name = static_cast<const char* volatile&>(name);
    copy_n_006c4b00(startup_log_name_00f78698, saved_name, 0x3F);
    *reinterpret_cast<volatile char*>(startup_log_name_00f78698 + 0x3F) = 0;
    format_wide_006c5990(format, startup_log_format_007567f0, 0x3F);
    format_wide_006c5990(startup_log_wide_name_00f85188, format, saved_name);
    const auto* saved_directory = static_cast<const char* volatile&>(directory);
    copy_n_006c4b00(startup_log_directory_00f78868, saved_directory, 0x102);
    *reinterpret_cast<volatile char*>(startup_log_directory_00f78868 + 0x102) = 0;
    std::uint32_t length = 0;
    while (*reinterpret_cast<const volatile char*>(startup_log_directory_00f78868 + length) != 0) ++length;
    const auto end = reinterpret_cast<std::uintptr_t>(startup_log_directory_00f78868) + length;
    if (*reinterpret_cast<const volatile char*>(end - 1u) != '\\') {
        *reinterpret_cast<volatile char*>(end) = '\\';
        *reinterpret_cast<volatile char*>(end + 1u) = 0;
    }
}

// Main 0061CDE0..0061CDE5.
char* __cdecl startup_product_name_0061cde0() {
    return startup_log_name_00f78698;
}

// Main 0055D540..0055D54D returns a complete zero-or-one DWORD.
std::uint32_t __cdecl value_0055d540() {
    return static_cast<volatile std::uint8_t&>(modem_disabled_00c081a8) == 0;
}
}
