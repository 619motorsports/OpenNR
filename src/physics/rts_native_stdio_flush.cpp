#include "rts_native_stdio.h"

namespace nr::physics {

// rts.dll 0x10016f86, nine bytes (_flushall).
std::int32_t __cdecl rts_flushall() { return rts_flushall_mode(1); }

// rts.dll 0x10016f8f, 164 bytes. Reload the real table after each native lock/callee.
std::int32_t __cdecl rts_flushall_mode(std::int32_t mode) {
    std::int32_t flushed = 0;
    std::int32_t result = 0;
    rts_profile_lock_1001a7ec(2);
    for (std::int32_t index = 0; index < rts_stream_limit_1005a380; ++index) {
        auto* stream = rts_stream_table_10059364[index];
        if (stream != nullptr && (*reinterpret_cast<const volatile std::uint8_t*>(&stream->flags) & 0x83) != 0) {
            rts_lock_file_index(index, stream);
            stream = rts_stream_table_10059364[index];
            const auto flags = stream->flags;
            if ((flags & 0x83) != 0) {
                if (mode == 1) {
                    if (rts_fflush_lk(stream) != -1) ++flushed;
                } else if (mode == 0 && (flags & 2) != 0) {
                    if (rts_fflush_lk(stream) == -1) result = -1;
                }
            }
            rts_unlock_file_index(index, rts_stream_table_10059364[index]);
        }
    }
    rts_profile_unlock_1001a84d(2);
    return mode == 1 ? flushed : result;
}

// rts.dll 0x10016efc, 46 bytes (_fflush_lk).
std::int32_t __cdecl rts_fflush_lk(RtsFile* stream) {
    if (rts_flush(stream) != 0) return -1;
    const auto flag_byte = reinterpret_cast<const volatile std::uint8_t*>(&stream->flags)[1];
    if ((flag_byte & 0x40) != 0) return rts_commit(stream->descriptor) != 0 ? -1 : 0;
    return 0;
}

// rts.dll 0x10016f2a, 92 bytes (_flush).
std::int32_t __cdecl rts_flush(RtsFile* stream) {
    std::int32_t result = 0;
    const auto flags = stream->flags;
    if ((flags & 3) == 2 && (flags & 0x108) != 0) {
        const auto base = stream->base;
        const auto pending = reinterpret_cast<std::uint32_t>(stream->cursor) - reinterpret_cast<std::uint32_t>(base);
        if (static_cast<std::int32_t>(pending) > 0) {
            const auto written = rts_write_1001a567(stream->descriptor, base, pending);
            if (static_cast<std::uint32_t>(written) == pending) {
                const auto current_flags = stream->flags;
                if ((current_flags & 0x80) != 0) stream->flags = current_flags & 0xfffffffd;
            } else {
                stream->flags |= 0x20;
                result = -1;
            }
        }
    }
    const auto reset_base = stream->base;
    stream->count = 0;
    stream->cursor = reset_base;
    return result;
}

}
