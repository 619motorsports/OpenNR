#include "ogl_texture_refresh.h"

namespace nr::graphics {

// rend_ogl.dll 10065830: one image slot.
void* const ogl_image_table_10065830[1] = {reinterpret_cast<void*>(&delete_ogl_image_1000cd10)};

// rend_ogl.dll 1000CD10, 34 bytes.
void* __fastcall delete_ogl_image_1000cd10(void* image, void*, std::uint8_t flags) {
    destroy_ogl_image_10010510(image);
    if ((flags & 1) && image) ogl_mem_free_10057d08(image);
    return image;
}

// rend_ogl.dll 10010510, 256 bytes.
void __fastcall destroy_ogl_image_10010510(void* image) {
    char name[256];
    const auto text = ogl_frame_field<const char*>(image, 8);
    ogl_frame_field<const void*>(image, 0) = ogl_image_table_10065830;
    if (text) {
        ogl_strncpy_10059c00(name, text, 256);
        void* node;
        if (ogl_frame_field<std::uint32_t>(ogl_image_cache_10079e40, 0)) {
            const auto root = ogl_frame_field<void*>(ogl_image_cache_10079e40, 0xC);
            std::uint32_t key[65];
            ogl_strncpy_10059c00(reinterpret_cast<char*>(key), name, 256);
            const auto metadata = ogl_frame_field<std::uint32_t>(root, 0x110);
            ogl_frame_field<std::uint32_t>(key, 0x100) = metadata;
            void* result;
            auto output = find_ogl_image_cache_100313d0(ogl_image_cache_10079e40, nullptr, &result, reinterpret_cast<const char*>(key));
            node = *reinterpret_cast<void* volatile*>(output);
        } else end_ogl_texture_cache_10006140(ogl_image_cache_10079e40, nullptr, &node);
        if (node != ogl_image_cache_10079e40 + 4) {
            void* next;
            erase_ogl_image_cache_10011c00(ogl_image_cache_10079e40, nullptr, &next, node);
        }
        const auto current_text = ogl_frame_field<void*>(image, 8);
        if (current_text) ogl_mem_free_10057d08(current_text);
    }
    auto allocation = ogl_frame_field<void*>(image, 0x10);
    if (allocation) ogl_mem_free_10057d08(allocation);
    allocation = ogl_frame_field<void*>(image, 0x14);
    if (allocation) ogl_mem_free_10057d08(allocation);
    const auto resource = ogl_frame_field<void*>(image, 0x18);
    if (resource) {
        const auto table = ogl_frame_field<std::uintptr_t>(resource, 0);
        const auto release = *reinterpret_cast<bool (__thiscall* volatile*)(void*)>(table + 4u);
        release(resource);
    }
    ogl_frame_field<void*>(image, 0x18) = nullptr;
    release_surface_set(static_cast<SurfaceSet*>(image));
}
}
