#include "ogl_texture_refresh.h"

namespace nr::graphics {
// rend_ogl.dll 10010D70, 166 bytes.
std::uint32_t __fastcall acquire_ogl_image_10010d70(void* image, void*, PapyFile* file, const char* name, std::uint32_t flags) {
    if (!ogl_frame_field<void*>(&renderer_10079e88, 0)) return 0;
    set_ogl_image_paths_10010bc0(image, nullptr, file, name);
    const auto directory = ogl_frame_field<const char*>(image, 0x14);
    const auto filename = ogl_frame_field<const char*>(image, 0x10);
    const auto key = make_ogl_image_name_10010ab0(file, filename, directory);
    ogl_frame_field<const char*>(image, 8) = key;
    if (key) {
        const auto renderer = ogl_frame_field<void*>(&renderer_10079e88, 0);
        const auto table = ogl_frame_field<std::uintptr_t>(renderer, 0);
        const auto acquire = *reinterpret_cast<std::uint32_t (__thiscall* volatile*)(void*, void*, const char*, std::uint32_t)>(table + 0xF8);
        if (acquire(renderer, reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(image) + 0x18u), key, flags) == 1) return 1;
        const auto previous = ogl_frame_field<void*>(image, 8);
        if (previous) ogl_mem_free_10057d08(previous);
        ogl_frame_field<void*>(image, 8) = nullptr;
    }
    auto previous = ogl_frame_field<void*>(image, 0x10);
    if (previous) ogl_mem_free_10057d08(previous);
    previous = ogl_frame_field<void*>(image, 0x14);
    if (previous) ogl_mem_free_10057d08(previous);
    ogl_frame_field<void*>(image, 0x10) = nullptr;
    ogl_frame_field<void*>(image, 0x14) = nullptr;
    return 0;
}
}
