#include "rts_profile_command_line.h"
#include "rts_native_scan.h"
#include "network/rts_message_format.h"

namespace nr::physics {

// rts.dll 10011410, 352 bytes. Each scan retains its own native format and output slots.
void __cdecl rts_profile_command_line_10011410(std::int32_t identifier) {
    auto* command = GetCommandLineA();
    if (command == nullptr) return;
    std::uint32_t length = 0;
    while (*reinterpret_cast<volatile std::uint8_t*>(command + length) != 0) ++length;
    if (length == 0) return;
    auto* option = rts_profile_find_marker_100172d0(command, rts_command_first_marker_1002bab4);
    if (option == nullptr) return;
    const auto wanted = *reinterpret_cast<volatile std::int32_t*>(&identifier);
    char option_format[64];
    char file_format[64];
    char option_text[1024];
    char filename[1024];
    std::int32_t option_id;
    std::int32_t file_id;
    void* file;
    do {
        ++option;
        if (rts_profile_compare_prefix_10018240(rts_command_option_prefix_1002bab8, option, 3) == 0) {
            nr2003::network::rts_format_buffer_100166e0(option_format, rts_command_option_format_1002babc, 1023);
            if (rts_sscanf_10016938(option, option_format, &option_id, option_text) == 2) {
                const auto current = *reinterpret_cast<volatile std::int32_t*>(&option_id);
                if (current == wanted) rts_profile_command_option_10011570(current, option_text);
            }
        } else if (rts_profile_compare_prefix_10018240(rts_command_file_prefix_1002bad0, option, 3) == 0) {
            nr2003::network::rts_format_buffer_100166e0(file_format, rts_command_file_format_1002bad4, 1023);
            if (rts_sscanf_10016938(option, file_format, &file_id, filename) == 2 &&
                *reinterpret_cast<volatile std::int32_t*>(&file_id) == wanted &&
                rts_profile_open_read_10008340(&file, filename) != 0) {
                auto* input = *reinterpret_cast<void* volatile*>(&file);
                const auto current = *reinterpret_cast<volatile std::int32_t*>(&file_id);
                rts_profile_load_file_10011380(current, input, 1);
                rts_profile_close_file_10005bf0(*reinterpret_cast<void* volatile*>(&file));
            }
        }
        option = rts_profile_find_marker_100172d0(option, rts_command_next_marker_1002bae6);
    } while (option != nullptr);
}

}
