#include "game_server.h"
#include "task_thread.h"
#include "crt_formatted_output.h"
#include "../network/session_queues.h"

namespace nr2003::core {

// NR2003.exe 00546860, 337 bytes. Preserve the native unbounded scan and format buffers.
void __cdecl update_game_server_state_00546860(std::uint8_t* context) {
    char message[128], report[128], channel[128], name[256];
    if (!network::read_context_report_005c2fd0(context, message, 128)) return;
    auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    auto record = reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7) + index * 1004u;
    if (*reinterpret_cast<volatile std::uintptr_t*>(record) == 0) {
        index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        format_006c4f81(report, game_server_channel_number_0074c87c, message, index);
    } else {
        index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        record = reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7) + index * 1004u;
        const auto model = *reinterpret_cast<volatile std::uintptr_t*>(record);
        auto* cursor = reinterpret_cast<volatile const char*>(model + 0x11AAu);
        std::uint32_t remaining = 0xFFFFFFFFu;
        while (remaining != 0) {
            --remaining;
            if (*cursor++ == 0) break;
        }
        if (~remaining - 1u != 0) {
            format_006c4f81(name, game_server_name_format_00722324, reinterpret_cast<const char*>(model + 0x11AAu));
        } else {
            const auto prefix = *reinterpret_cast<volatile const signed char*>(model + 0x1186u);
            const auto* suffix = reinterpret_cast<const char*>(model + 0x1196u);
            if (prefix == 0) format_006c4f81(name, game_server_name_format_00722324, suffix);
            else format_006c4f81(name, game_server_prefix_format_0072231c, static_cast<int>(prefix), suffix);
        }
        copy_n_006c4b00(channel, name, 127);
        channel[127] = 0;
        format_006c4f81(report, game_server_channel_name_0074c890, message, channel);
    }
    write_game_server_report_004fabc0(1, report);
}

// NR2003.exe 004FABC0, 35 bytes. The real imported queue method remains the boundary.
std::int32_t __cdecl write_game_server_report_004fabc0(unsigned long type, const char* text) {
    auto* queue = *reinterpret_cast<::messageQueue* volatile*>(game_server_reset_00bebe46);
    return queue != nullptr && queue->write(type, text);
}

}
