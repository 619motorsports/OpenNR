#include "ogl_crt_stream.h"

namespace nr::graphics {

// rend_ogl.dll 10059B52, 47 bytes.
void __cdecl ogl_lock_stream_10059b52(OglCrtStream* stream) {
    const auto address = reinterpret_cast<std::uintptr_t>(stream);
    const auto first = reinterpret_cast<std::uintptr_t>(ogl_static_streams_100724d8);
    if (address >= first && address <= first + 0x260) {
        lock_ogl_locale_1005b7e6(static_cast<std::int32_t>((address - first) >> 5) + 0x1c);
        return;
    }
    EnterCriticalSection(ogl_stream_lock_address(stream));
}

// rend_ogl.dll 10059BA4, 47 bytes.
void __cdecl ogl_unlock_stream_10059ba4(OglCrtStream* stream) {
    const auto address = reinterpret_cast<std::uintptr_t>(stream);
    const auto first = reinterpret_cast<std::uintptr_t>(ogl_static_streams_100724d8);
    if (address >= first && address <= first + 0x260) {
        unlock_ogl_locale_1005b847(static_cast<std::int32_t>((address - first) >> 5) + 0x1c);
        return;
    }
    LeaveCriticalSection(ogl_stream_lock_address(stream));
}

// rend_ogl.dll 10059B81, 35 bytes.
void __cdecl ogl_lock_stream_index_10059b81(std::int32_t index, OglCrtStream* stream) {
    if (index < 20) { lock_ogl_locale_1005b7e6(index + 0x1c); return; }
    EnterCriticalSection(ogl_stream_lock_address(stream));
}

// rend_ogl.dll 10059BD3, 35 bytes.
void __cdecl ogl_unlock_stream_index_10059bd3(std::int32_t index, OglCrtStream* stream) {
    if (index < 20) { unlock_ogl_locale_1005b847(index + 0x1c); return; }
    LeaveCriticalSection(ogl_stream_lock_address(stream));
}

}
