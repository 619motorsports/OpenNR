#include "rts_startup_providers.h"
#include "network/rts_message_format.h"
#include <cstdarg>

namespace nr::physics {

char rts_peak_report_mode_1002b5de[2] = "w";
char rts_peak_report_name_1002b5e0[13] = "memstats.txt";
char rts_peak_report_format_1002b5f0[26] = "Max memory allocated: %d\n";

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
