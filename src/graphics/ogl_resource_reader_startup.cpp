#include "ogl_resource_reader_cache.h"

namespace nr::graphics {

// rend_ogl.dll 10194110, one loader-zero byte.
std::uint8_t ogl_resource_reader_startup_guard_10194110{};

// rend_ogl.dll 10005E50, 10 bytes. The initializer caller ignores EAX.
void __cdecl initialize_ogl_resource_reader_10005e50() {
    initialize_ogl_resource_reader_cache_10005e60();
    register_ogl_resource_reader_cleanup_10005e90();
}

// rend_ogl.dll 100060E0, 25 bytes. Registration also runs when the guard is set.
void __cdecl initialize_ogl_resource_reader_startup_100060e0() {
    auto& guard = static_cast<volatile std::uint8_t&>(ogl_resource_reader_startup_guard_10194110);
    const auto value = guard;
    if ((value & 1) == 0) guard = value | 1;
    register_ogl_resource_reader_startup_10006100();
}

// rend_ogl.dll 10006100, 12 bytes.
std::int32_t __cdecl register_ogl_resource_reader_startup_10006100() {
    return register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
}

}
