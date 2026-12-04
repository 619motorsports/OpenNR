#include "rts_startup_providers.h"
#include "rts_directory_change.h"
#include "rts_profile_file_open.h"
#include "rts_profile_selector.h"
#include "network/rts_runtime_startup.h"
#include "rts_profile.h"
#include "network/rts_message_format.h"
#include <cstdarg>

// === src/physics/rts_startup_directory.cpp ===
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

// === src/physics/rts_startup_profile_load.cpp ===
namespace nr::physics {

// rts.dll 10010B50, 98 bytes.
std::int32_t __cdecl rts_memory_load_profiles_10010b50(std::int32_t group, const char* filename) {
    std::int32_t loaded = 0;
    rts_restore_profile_defaults_10010ee0(group);
    void* file = nullptr;
    if (rts_profile_open_read_10008340(&file, filename) != 0) {
        if (rts_profile_load_file_10011380(group, file, 0) != 0) {
            loaded = 1;
        } else {
            rts_restore_profile_defaults_10010ee0(group);
        }
        rts_profile_close_file_10005bf0(file);
    }
    rts_profile_command_line_10011410(group);
    return loaded;
}

// rts.dll 10011380, 130 bytes.
std::uint32_t __cdecl rts_profile_load_file_10011380(std::int32_t group, void* file, std::uint32_t flags) {
    if (file == nullptr) return 0;
    const auto size = rts_profile_file_size_100069f0(file);
    if (size == 0) return 1;
    std::uint32_t ok = 0;
    void* buffer = nullptr;
    if (rts_memory_allocate_1000c530(&buffer, size + 1) != 0 && buffer != nullptr) {
        if (rts_profile_read_file_10006680(file, buffer, size) != 0) {
            static_cast<char*>(buffer)[size] = '\0';
            rts_parse_profile_text_10011790(group, static_cast<char*>(buffer), flags);
            ok = 1;
        }
        rts_memory_free_1000c5b0(buffer);
    }
    return ok;
}

}

// === src/physics/rts_startup_peak_report.cpp ===
namespace nr::physics {


// rts.dll 1000B8C0, 53 bytes. Read the peak only after the actual file-open result.
void __cdecl rts_memory_write_peak_report_1000b8c0() {
    auto* stream = rts_open_stream_100172b5(rts_peak_report_name_1002b5e0, rts_peak_report_mode_1002b5de);
    if (stream == nullptr) return;
    const auto peak = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_peak_bytes_10045128);
    rts_print_stream_10017033(stream, rts_peak_report_format_1002b5f0, peak);
    rts_fclose(stream);
}

// rts.dll 100172B5, 19 bytes.
RtsFile* __cdecl rts_open_stream_100172b5(const char* filename, const char* mode) {
    const auto* current_mode = *reinterpret_cast<const char* volatile*>(&mode);
    const auto* current_name = *reinterpret_cast<const char* volatile*>(&filename);
    return rts_open_stream_shared_10017284(current_name, current_mode, 0x40);
}

// rts.dll 10017033, 60 bytes. Preserve the formatter result across both cleanup providers.
std::int32_t __cdecl rts_print_stream_10017033(RtsFile* stream, const char* format, ...) {
    auto* file = *reinterpret_cast<RtsFile* volatile*>(&stream);
    rts_lock_file(file);
    const auto temporary = rts_stream_temporary_buffer_1001a87a(file);
    va_list arguments;
    va_start(arguments, format);
    const auto* pattern = *reinterpret_cast<const char* volatile*>(&format);
    const auto result = nr2003::network::rts_format_stream_10018459(file, pattern, arguments);
    va_end(arguments);
    rts_stream_restore_buffer_1001a907(temporary, file);
    rts_unlock_file(file);
    return result;
}

}
