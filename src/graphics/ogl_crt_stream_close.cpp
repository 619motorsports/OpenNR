#include "ogl_crt_stream.h"

namespace nr::graphics {

// rend_ogl.dll 1005C46A, 129 bytes.
std::int32_t __cdecl ogl_close_all_1005c46a() {
    std::int32_t successful = 0;
    lock_ogl_locale_1005b7e6(2);
    for (std::int32_t index = 3; index < ogl_stream_count_10195520; ++index) {
        auto stream = ogl_stream_table_1019450c[index];
        if (!stream) continue;
        if ((ogl_stream_flag_byte(stream) & 0x83) && ogl_close_stream_10061e45(stream) != -1) ++successful;
        if (index >= 20) {
            DeleteCriticalSection(ogl_stream_lock_address(ogl_stream_table_1019450c[index]));
            free_ogl_crt_heap_100618c5(ogl_stream_table_1019450c[index]);
            *reinterpret_cast<volatile std::uintptr_t*>(&ogl_stream_table_1019450c[index]) &= 0;
        }
    }
    unlock_ogl_locale_1005b847(2);
    return successful;
}

// rend_ogl.dll 10061E45, 49 bytes.
std::int32_t __cdecl ogl_close_stream_10061e45(OglCrtStream* stream) {
    if (ogl_stream_flag_byte(stream) & 0x40) {
        stream->flags &= 0;
        return -1;
    }
    ogl_lock_stream_10059b52(stream);
    const auto result = ogl_fclose_lk_10061e76(stream);
    ogl_unlock_stream_10059ba4(stream);
    return result;
}

// rend_ogl.dll 10061E76, 76 bytes.
std::int32_t __cdecl ogl_fclose_lk_10061e76(OglCrtStream* stream) {
    std::int32_t result = -1;
    if (ogl_stream_flag_byte(stream) & 0x83) {
        result = ogl_flush_stream_buffer_1005c519(stream);
        ogl_free_stream_buffer_10063997(stream);
        if (ogl_close_descriptor_100638b7(static_cast<std::uint32_t>(stream->descriptor)) < 0) result = -1;
        else {
            const auto name = stream->temporary_name;
            if (name) {
                free_ogl_crt_heap_100618c5(name);
                stream->temporary_name = nullptr;
            }
        }
    }
    stream->flags &= 0;
    return result;
}

// rend_ogl.dll 10063997, 43 bytes.
void __cdecl ogl_free_stream_buffer_10063997(OglCrtStream* stream) {
    const auto flags = stream->flags;
    if ((flags & 0x83) && (flags & 8)) {
        free_ogl_crt_heap_100618c5(stream->base);
        *reinterpret_cast<volatile std::uint16_t*>(&stream->flags) &= 0xfbf7;
        stream->cursor = nullptr;
        stream->base = nullptr;
        stream->count = 0;
    }
}

}
