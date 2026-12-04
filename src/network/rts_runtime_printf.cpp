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

// rts.dll 10017BEE, 65 bytes. Read the actual format word after both buffer callbacks.
std::int32_t __cdecl rts_runtime_printf_10017bee(const char* format, ...) {
    struct {
        nr::physics::RtsFile* volatile stream;
        volatile std::int32_t temporary;
        volatile std::int32_t result;
    } captured;
    captured.stream = &nr::physics::rts_iob_1002c860[1];
    nr::physics::rts_lock_file_index(1, captured.stream);
    captured.temporary = nr::physics::rts_stream_temporary_buffer_1001a87a(captured.stream);
    va_list arguments;
    va_start(arguments, format);
    const auto* pattern = static_cast<const char* volatile&>(format);
    captured.result = rts_format_stream_10018459(captured.stream, pattern, arguments);
    va_end(arguments);
    nr::physics::rts_stream_restore_buffer_1001a907(captured.temporary, captured.stream);
    nr::physics::rts_unlock_file_index(1, captured.stream);
    return captured.result;
}

}

