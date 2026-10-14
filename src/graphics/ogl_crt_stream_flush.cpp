#include "ogl_crt_stream.h"

namespace nr::graphics {

// rend_ogl.dll 1005C575, 9 bytes.
std::int32_t __cdecl ogl_flush_all_1005c575() {
    return ogl_flush_stream_table_1005c57e(1);
}

// rend_ogl.dll 1005C57E, 164 bytes.
std::int32_t __cdecl ogl_flush_stream_table_1005c57e(std::int32_t mode) {
    std::int32_t successful = 0;
    std::int32_t result = 0;
    lock_ogl_locale_1005b7e6(2);
    for (std::int32_t index = 0; index < ogl_stream_count_10195520; ++index) {
        auto stream = ogl_stream_table_1019450c[index];
        if (!stream || !(ogl_stream_flag_byte(stream) & 0x83)) continue;
        ogl_lock_stream_index_10059b81(index, stream);
        stream = ogl_stream_table_1019450c[index];
        const auto flags = stream->flags;
        if (flags & 0x83) {
            if (mode == 1) {
                if (ogl_flush_stream_1005c4eb(stream) != -1) ++successful;
            } else if (mode == 0 && (flags & 2)) {
                if (ogl_flush_stream_1005c4eb(stream) == -1) result = -1;
            }
        }
        ogl_unlock_stream_index_10059bd3(index, ogl_stream_table_1019450c[index]);
    }
    unlock_ogl_locale_1005b847(2);
    return mode == 1 ? successful : result;
}

// rend_ogl.dll 1005C4EB, 46 bytes.
std::int32_t __cdecl ogl_flush_stream_1005c4eb(OglCrtStream* stream) {
    if (ogl_flush_stream_buffer_1005c519(stream)) return -1;
    if (ogl_stream_flag_byte(stream, 1) & 0x40)
        return ogl_commit_descriptor_10061ec2(static_cast<std::uint32_t>(stream->descriptor)) ? -1 : 0;
    return 0;
}

// rend_ogl.dll 1005C519, 92 bytes.
std::int32_t __cdecl ogl_flush_stream_buffer_1005c519(OglCrtStream* stream) {
    std::int32_t result = 0;
    const auto flags = stream->flags;
    if ((flags & 3) == 2 && (flags & 0x108)) {
        const auto base = stream->base;
        const auto amount = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(stream->cursor) -
            reinterpret_cast<std::uintptr_t>(base));
        if (amount > 0) {
            const auto written = ogl_write_descriptor_10061f55(static_cast<std::uint32_t>(stream->descriptor),
                base, static_cast<std::uint32_t>(amount));
            if (written == amount) {
                const auto current_flags = stream->flags;
                if (current_flags & 0x80) stream->flags = current_flags & ~2u;
            } else {
                stream->flags |= 0x20;
                result = -1;
            }
        }
    }
    const auto base = stream->base;
    stream->count &= 0;
    stream->cursor = base;
    return result;
}

}
