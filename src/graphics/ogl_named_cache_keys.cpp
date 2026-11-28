#include "ogl_named_cache.h"

namespace nr::graphics {

alignas(4) std::uint8_t ogl_named_cache_allocator_1018ee60[0x116]{};

// rend_ogl.dll 10031720, 42 bytes. Read the payload only after the actual bounded text copy.
void* __fastcall copy_ogl_named_cache_key_10031720(void* target, void*, const void* source) {
    ogl_strncpy_10059c00(static_cast<char*>(target), static_cast<const char*>(source), 256);
    const auto payload = *reinterpret_cast<const volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(source) + 256u);
    ogl_frame_field<std::uint32_t>(target, 256) = payload;
    return target;
}

// rend_ogl.dll 10031780, 42 bytes. The predicate occupies AL without discarding the other native EAX bytes.
std::uint32_t __fastcall less_ogl_named_cache_key_10031780(const void* first, void*, const void* second) {
    if (first == second) return (reinterpret_cast<std::uintptr_t>(second) & 0xffffff00u) | 1u;
    const auto compared = compare_ogl_image_bytes_10059db0(static_cast<const char*>(first), static_cast<const char*>(second), 256);
    const auto bits = static_cast<std::uint32_t>(compared) & 0xffffff00u;
    return compared < 0 ? bits | 1u : bits;
}

// rend_ogl.dll 10031750, 41 bytes. Set the guard before registering the callback.
void* __cdecl get_ogl_named_cache_allocator_10031750() {
    const auto guard = ogl_frame_field<std::uint8_t>(ogl_named_cache_allocator_1018ee60, ogl_named_cache_guard_offset);
    if ((guard & 1) == 0) {
        ogl_frame_field<std::uint8_t>(ogl_named_cache_allocator_1018ee60, ogl_named_cache_guard_offset) = guard | 1;
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
    return ogl_named_cache_allocator_1018ee60;
}

}
