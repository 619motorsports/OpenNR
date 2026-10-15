#include "ogl_named_resource_runtime.h"

namespace nr::graphics {

// rend_ogl.dll 1002E8E0, 33 bytes. Initialize only the actual five native cache words.
std::uint32_t __cdecl initialize_ogl_named_resource_cache_1002e8e0() {
    ogl_frame_field<void*>(ogl_named_resource_cache_1016d990, 8) = ogl_named_resource_cache_1016d990 + 4;
    ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 0) = 0;
    ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 4) = 0;
    ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 12) = 0;
    ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 16) = 0;
    return 0;
}

// rend_ogl.dll 10005F30, 4 bytes. Retain the native single unprefixed memory increment.
void __fastcall retain_ogl_named_reference_10005f30(void* object) {
    __asm {
        mov ecx, object
        inc dword ptr [ecx + 4]
    }
}

// rend_ogl.dll 10005F40, 26 bytes. Only AL changes after the actual delete callback.
std::uint32_t __fastcall release_ogl_named_reference_10005f40(void* object) {
    const auto count = ogl_frame_field<std::uint32_t>(object, 4) - 1u;
    ogl_frame_field<std::uint32_t>(object, 4) = count;
    if (static_cast<std::int32_t>(count) > 0) return count & 0xffffff00u;
    auto* table = ogl_frame_field<void*>(object, 0);
    using Delete = std::uint32_t (__thiscall*)(void*, std::uint32_t);
    const auto target = reinterpret_cast<Delete>(ogl_frame_field<void*>(table, 8));
    const auto result = target(object, 1);
    return (result & 0xffffff00u) | 1u;
}

// rend_ogl.dll 10055410/8 bytes and 10055420/8 bytes. The native subobject adjustment is four.
void __fastcall retain_ogl_named_resource_10055410(void* object) {
    retain_ogl_named_reference_10005f30(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object) + 4u));
}

std::uint32_t __fastcall release_ogl_named_resource_10055420(void* object) {
    return release_ogl_named_reference_10005f40(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object) + 4u));
}

}
