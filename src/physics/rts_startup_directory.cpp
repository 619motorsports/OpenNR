#include "rts_startup_providers.h"
#include "rts_directory_change.h"
#include "rts_profile_file_open.h"
#include "rts_profile_selector.h"
#include "network/rts_runtime_startup.h"

namespace nr::physics {

// rts.dll 10008040, 6 bytes. The enclosing directory-buffer extent remains unproven.
const char* __cdecl rts_memory_start_directory_10008040() {
    return rts_start_directory_1003c608;
}

// RTS 10007ED0 and 10008030 share the archive's alternate drive state.
std::uint8_t __cdecl rts_file_cdrom_present_10007ed0() {
    return *static_cast<volatile std::uint8_t*>(rts_file_alternate_enabled_1003def0);
}

const char* __cdecl rts_file_cdrom_home_10008030() {
    return rts_directory_alternate_root_1003bdf8;
}

// RTS 10012EF0 returns the startup directory, not the current file home.
const char* __cdecl rts_main_startup_directory_10012ef0() {
    return nr2003::network::rts_runtime_directory_1004ce90;
}

namespace {
void copy_path(volatile char* destination, const volatile char* source) {
    for (;;) {
        const auto c = *source++;
        *destination++ = c;
        if (c == '\0') return;
    }
}
}

// RTS 10008050. Set the shared home only after both directory calls succeed.
std::uint32_t __cdecl rts_file_set_home_10008050(const char* path) {
    char directory[0x404];
    const auto* input = static_cast<const volatile char*>(path);
    if (input[1] != ':' || input[2] != '\\') return 0;
    copy_path(directory, input);
    auto* const first_separator = static_cast<volatile char*>(rts_strchr(directory, '\\'));
    if (first_separator[1] == '\0') {
        *first_separator = '\0';
        static_cast<volatile char*>(directory)[2] = '\\';
    }
    if (rts_memory_change_directory_10007ee0(directory) != 1) return 0;
    auto* const drive = reinterpret_cast<std::uint32_t*>(rts_file_primary_drive_1003deec);
    if (rts_file_get_drive_100062c0(drive) != 1) return 0;

    const auto letter = static_cast<char>('A' + *static_cast<volatile std::uint8_t*>(rts_file_primary_drive_1003deec));
    auto* const prefix = static_cast<volatile char*>(nr2003::network::rts_file_drive_prefix_1003c600);
    prefix[1] = ':';
    prefix[2] = '\0';
    prefix[0] = letter;
    copy_path(rts_start_directory_1003c608, directory);
    return 1;
}

}
