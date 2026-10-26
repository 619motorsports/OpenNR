#include "ogl_texture_runtime.h"

namespace nr::graphics {

// rend_ogl.dll 10059555..100595D2, 126 bytes. Capture the public callback after heap callbacks.
OglExitCallback __cdecl append_ogl_exit_callback_10059555(OglExitCallback volatile callback_home) {
    auto& begin = *reinterpret_cast<OglExitCallback* volatile*>(&ogl_exit_list_begin_10195530);
    auto& current = *reinterpret_cast<OglExitCallback* volatile*>(&ogl_exit_list_current_1019552c);
    lock_ogl_exit_list_10059a2e();
    const auto capacity = size_ogl_crt_heap_1005adbb(begin);
    auto* previous = begin;
    auto* cursor = current;
    const auto required = reinterpret_cast<std::uintptr_t>(cursor)
        - reinterpret_cast<std::uintptr_t>(previous) + 4u;
    if (capacity < required) {
        const auto expanded = size_ogl_crt_heap_1005adbb(previous) + 16u;
        auto* resized = resize_ogl_crt_heap_1005aa8c(begin, expanded);
        if (!resized) {
            unlock_ogl_exit_list_10059a37();
            return nullptr;
        }
        const auto old_cursor = reinterpret_cast<std::uintptr_t>(current);
        const auto old_begin = reinterpret_cast<std::uintptr_t>(begin);
        const auto offset = old_cursor - old_begin;
        begin = static_cast<OglExitCallback*>(resized);
        // Native SAR then scaled LEA discards the low two offset bits.
        cursor = reinterpret_cast<OglExitCallback*>(reinterpret_cast<std::uintptr_t>(resized) + (offset & ~3u));
        current = cursor;
    }
    const auto callback = callback_home;
    *reinterpret_cast<OglExitCallback volatile*>(cursor) = callback;
    current = reinterpret_cast<OglExitCallback*>(reinterpret_cast<std::uintptr_t>(current) + 4u);
    unlock_ogl_exit_list_10059a37();
    return callback;
}

// rend_ogl.dll 10059A2E..10059A36, 9 bytes. Callers discard the locale helper's result.
__declspec(noinline) void __cdecl lock_ogl_exit_list_10059a2e() {
    lock_ogl_locale_1005b7e6(13);
}

// rend_ogl.dll 10059A37..10059A3F, 9 bytes. Callers discard the locale helper's result.
__declspec(noinline) void __cdecl unlock_ogl_exit_list_10059a37() {
    unlock_ogl_locale_1005b847(13);
}

}
