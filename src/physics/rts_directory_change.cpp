#include "rts_directory_change.h"

namespace nr::physics {
namespace {

std::uint32_t scan_directory_text(const char* text) {
    std::uint32_t remaining = UINT32_MAX;
    std::uint8_t byte;
    do {
        byte = *reinterpret_cast<const volatile std::uint8_t*>(text++);
        --remaining;
    } while (remaining != 0 && byte != 0);
    return ~remaining;
}

void copy_directory_prefix(char* output, const char* input) {
    std::uint8_t byte;
    do {
        byte = *reinterpret_cast<const volatile std::uint8_t*>(input++);
        *reinterpret_cast<volatile std::uint8_t*>(output++) = byte;
    } while (byte != 0);
}

void append_directory_text(char* output, const char* input) {
    auto bytes = scan_directory_text(input);
    auto destination = reinterpret_cast<std::uintptr_t>(output) + scan_directory_text(output) - 1u;
    auto source = reinterpret_cast<std::uintptr_t>(input);
    auto words = bytes >> 2;
    while (words != 0) {
        *reinterpret_cast<volatile std::uint32_t*>(destination) = *reinterpret_cast<const volatile std::uint32_t*>(source);
        destination += 4u;
        source += 4u;
        --words;
    }
    bytes &= 3u;
    while (bytes != 0) {
        *reinterpret_cast<volatile std::uint8_t*>(destination++) = *reinterpret_cast<const volatile std::uint8_t*>(source++);
        --bytes;
    }
}

}

char rts_directory_log_operation_1002b3cc[6] = "chdir";

// rts.dll 10007BB0, 678 bytes. Retain the native alternate-drive paths and late state reads.
std::int32_t __cdecl rts_change_directory_direct_10007bb0(const char* path) {
    const auto* input = *reinterpret_cast<const char* volatile*>(&path);
    const auto first = static_cast<std::int32_t>(*reinterpret_cast<const volatile std::int8_t*>(input));
    std::uint32_t drive = UINT32_MAX;
    std::uint32_t result = 1;
    bool alternate = false;
    char directory[1028];
    if (rts_toupper(first) >= 'A' && *reinterpret_cast<const volatile char*>(input + 1) == ':')
        drive = static_cast<std::uint32_t>(rts_toupper(first)) - static_cast<std::uint32_t>('A');
    if (*reinterpret_cast<volatile std::uint8_t*>(rts_file_alternate_enabled_1003def0) != 0) {
        if (drive != UINT32_MAX) {
            const auto prefix_letter = static_cast<std::int32_t>(*reinterpret_cast<const volatile std::int8_t*>(nr2003::network::rts_file_drive_prefix_1003c600));
            const auto prefix = rts_toupper(prefix_letter);
            if (prefix == rts_toupper(first)) {
                const auto compared = rts_profile_compare_prefix_10018240(input, rts_start_directory_1003c608,
                    scan_directory_text(rts_start_directory_1003c608) - 1u);
                alternate = true;
                if (compared == 0) {
                    copy_directory_prefix(directory, rts_directory_alternate_root_1003bdf8);
                    append_directory_text(directory, reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(input) + scan_directory_text(rts_start_directory_1003c608) - 1u));
                } else {
                    copy_directory_prefix(directory, rts_directory_alternate_base_1003c1fc);
                    append_directory_text(directory, input + 2);
                }
            } else {
                alternate = false;
                *reinterpret_cast<volatile std::uint8_t*>(rts_file_alternate_active_1003def8) = 0;
            }
        } else {
            std::uint32_t current;
            if (rts_file_get_drive_100062c0(&current) == 1) {
                if (*reinterpret_cast<volatile std::uint32_t*>(&current) ==
                    *reinterpret_cast<volatile std::uint32_t*>(rts_file_primary_drive_1003deec)) {
                    const auto compared = rts_profile_compare_prefix_10018240(input, rts_start_directory_1003c608 + 2,
                        scan_directory_text(rts_start_directory_1003c608) - 3u);
                    alternate = true;
                    if (compared == 0) {
                        copy_directory_prefix(directory, rts_directory_alternate_root_1003bdf8);
                        append_directory_text(directory, reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(input) + scan_directory_text(rts_start_directory_1003c608) - 3u));
                    } else {
                        copy_directory_prefix(directory, rts_directory_alternate_base_1003c1fc);
                        append_directory_text(directory, input);
                    }
                } else {
                    alternate = false;
                    *reinterpret_cast<volatile std::uint8_t*>(rts_file_alternate_active_1003def8) = 0;
                }
            }
        }
    }
    if (*reinterpret_cast<volatile std::uint8_t*>(rts_file_alternate_enabled_1003def0) != 0 && alternate) {
        if (rts_change_directory_crt_100181b0(directory) == 0) {
            const auto primary = *reinterpret_cast<volatile std::uint32_t*>(rts_file_primary_drive_1003deec);
            *reinterpret_cast<volatile std::uint8_t*>(rts_file_alternate_active_1003def8) = 1;
            rts_file_set_drive_10006980(primary);
        } else *reinterpret_cast<volatile std::uint8_t*>(rts_file_alternate_active_1003def8) = 0;
    }
    const auto changed = rts_change_directory_crt_100181b0(input);
    if (rts_file_log_enabled_10007a70() != 0) rts_file_log_10007a80(rts_directory_log_operation_1002b3cc, input);
    if (changed != 0) return 0;
    if (drive != UINT32_MAX) result = rts_file_set_drive_10006980(drive);
    return static_cast<std::int32_t>(result);
}

}
