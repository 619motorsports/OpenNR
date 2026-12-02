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

namespace nr::physics {

extern char* volatile rts_stream_temporary_buffers_10058c08[];

// rts.dll 1001A87A, 141 bytes. Keep the stream and buffer-slot identities across allocation.
std::int32_t __cdecl rts_stream_temporary_buffer_1001a87a(RtsFile* stream) {
    struct {
        RtsFile* volatile file;
        char* volatile* volatile slot;
    } captured;
    captured.file = static_cast<RtsFile* volatile&>(stream);
    if (nr2003::network::rts_descriptor_terminal_1001cc9f(captured.file->descriptor) == 0) return 0;
    std::uint32_t index;
    if (captured.file == &rts_iob_1002c860[1]) index = 0;
    else if (captured.file == &rts_iob_1002c860[2]) index = 1;
    else return 0;
    ++rts_stream_buffer_requests_10058ba0;
    if ((*reinterpret_cast<volatile std::uint16_t*>(&captured.file->flags) & 0x10Cu) != 0) return 0;
    captured.slot = &rts_stream_temporary_buffers_10058c08[index];
    if (*captured.slot == nullptr) {
        const auto allocation = static_cast<char*>(rts_profile_crt_malloc_100191be(0x1000));
        *captured.slot = allocation;
        if (allocation == nullptr) {
            auto* fallback = reinterpret_cast<char*>(captured.file) + offsetof(RtsFile, character_buffer);
            captured.file->base = fallback;
            captured.file->cursor = fallback;
            captured.file->buffer_size = 2;
            captured.file->count = 2;
            goto flags;
        }
    }
    {
        auto* buffer = *captured.slot;
        captured.file->buffer_size = 0x1000;
        captured.file->base = buffer;
        captured.file->cursor = buffer;
        captured.file->count = 0x1000;
    }
flags:
    *reinterpret_cast<volatile std::uint16_t*>(&captured.file->flags) |= 0x1102;
    return 1;
}

// rts.dll 1001A907, 42 bytes. The zeroing operations retain their native reads and store order.
void __cdecl rts_stream_restore_buffer_1001a907(std::int32_t temporary, RtsFile* stream) {
    if (static_cast<volatile std::int32_t&>(temporary) == 0) return;
    struct {
        RtsFile* volatile file;
        volatile std::uint8_t* volatile flags;
        volatile std::uint32_t* volatile size;
    } captured;
    captured.file = static_cast<RtsFile* volatile&>(stream);
    captured.flags = reinterpret_cast<volatile std::uint8_t*>(&captured.file->flags) + 1;
    if ((*captured.flags & 0x10u) == 0) return;
    rts_flush(captured.file);
    *captured.flags &= 0xEE;
    captured.size = reinterpret_cast<volatile std::uint32_t*>(&captured.file->buffer_size);
    *captured.size &= 0;
    *reinterpret_cast<volatile std::uint32_t*>(&captured.file->cursor) &= 0;
    *reinterpret_cast<volatile std::uint32_t*>(&captured.file->base) &= 0;
}

}

