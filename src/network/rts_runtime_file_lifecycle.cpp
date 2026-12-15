#include "rts_runtime_startup.h"
#include "../physics/rts_profile_construction.h"
#include <windows.h>
#include "rts_message_format.h"
#include "../physics/rts_startup_providers.h"
#include <cstdarg>
#include "../physics/rts_native_scan.h"
#include "../physics/rts_profile_command_line.h"
#include <intrin.h>
#include "../physics/rts_custom_memory.h"
#include "rts_runtime_file_lifecycle.h"
#include "../physics/rts_tree_lifecycle.h"

namespace nr2003::network {

// rts.dll 10005B60, 144 bytes. Startup succeeds only for the complete drive result one.
std::uint32_t __cdecl rts_runtime_file_begin_10005b60() {
    if (rts_file_started_1003bde4 != 0) return 0;
    reinterpret_cast<RtsOpenFilePool*>(rts_file_pool_1003bd80)->clear_10007a00();
    const auto* input = reinterpret_cast<const volatile char*>(rts_file_main_command_10012ee0());
    auto* output = reinterpret_cast<volatile char*>(nr::physics::rts_start_directory_1003c608);
    char byte;
    do {
        byte = *input++;
        *output++ = byte;
    } while (byte != '\0');
    auto* separator = const_cast<char*>(rts_file_find_last_character_100171e0(nr::physics::rts_start_directory_1003c608, '\\'));
#ifndef _WIN32
    auto* slash = const_cast<char*>(rts_file_find_last_character_100171e0(nr::physics::rts_start_directory_1003c608, '/'));
    if (slash != nullptr && (separator == nullptr || slash > separator)) separator = slash;
#endif
    if (separator != nullptr) {
        const auto offset = reinterpret_cast<std::uintptr_t>(separator) - reinterpret_cast<std::uintptr_t>(nr::physics::rts_start_directory_1003c608);
        if (static_cast<std::int32_t>(offset) > 2) *reinterpret_cast<volatile char*>(separator) = '\0';
    }
    nr::physics::rts_memory_change_directory_10007ee0(nr::physics::rts_start_directory_1003c608);
    const auto result = nr::physics::rts_file_get_drive_100062c0(reinterpret_cast<std::uint32_t*>(nr::physics::rts_file_primary_drive_1003deec));
    if (result != 1) return 0;
    const auto drive = *reinterpret_cast<volatile std::uint8_t*>(nr::physics::rts_file_primary_drive_1003deec);
    auto* prefix = reinterpret_cast<volatile std::uint8_t*>(rts_file_drive_prefix_1003c600);
    prefix[1] = ':';
    prefix[2] = 0;
    prefix[0] = static_cast<std::uint8_t>(drive + 'A');
    rts_file_started_1003bde4 = static_cast<std::uint8_t>(result);
    return result;
}

// rts.dll 10005DD0, 82 bytes. Reload the handle after both original log calls.
void __cdecl rts_runtime_file_end_10005dd0() {
    if (rts_file_started_1003bde4 != 1) return;
    if (rts_file_log_handle_1003bdec != nullptr) {
        nr::physics::rts_file_log_10007a80(rts_file_log_name_1003bdf4, rts_file_closing_message_1002b28c);
        rts_file_stop_log_10007a60(0);
        nr::physics::rts_profile_close_file_10005bf0(rts_file_log_handle_1003bdec);
        rts_file_log_handle_1003bdec = nullptr;
    }
    reinterpret_cast<RtsOpenFilePool*>(rts_file_pool_1003bd80)->released_10007a20();
    rts_file_started_1003bde4 = 0;
}

}

