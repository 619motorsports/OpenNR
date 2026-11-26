#include "renderer_texture_cache.h"
#include "main_image.h"
#include "menus/bff_input.h"

namespace nr2003::menus {
namespace {
template<class T> volatile T& field(void* image, unsigned offset) {
    return *reinterpret_cast<volatile T*>(static_cast<std::uint8_t*>(image) + offset);
}
}

// 005E9F60 dispatches the live renderer's bind slot before releasing the mip surfaces.
void __fastcall finish_texture_image_005e9f60(void* image, void*, std::uint32_t flags) {
    auto* const renderer = static_cast<void* volatile&>(renderer_00f5e874);
    if (!renderer) return;
    auto* table = *static_cast<void***>(renderer);
    auto** output = const_cast<void**>(&field<void*>(image, 0x18));
    using Bind = std::uint32_t (__fastcall*)(void*, void*, void**, void*, std::uint32_t);
    const auto bind = reinterpret_cast<Bind>(table[0xf4 / sizeof(void*)]);
    if (bind(renderer, output, output, image, flags) == 1) clear_texture_image_surfaces_005e92a0(image);
}

// 005E92A0 releases surfaces in reverse order and reloads the array after each call.
void __fastcall clear_texture_image_surfaces_005e92a0(void* image) {
    auto& count = field<std::uint32_t>(image, 0x28);
    auto& surfaces = field<void* volatile*>(image, 0x30);
    for (auto index = static_cast<std::int32_t>(count - 1u); index >= 0; --index) {
        if (auto* surface = surfaces[index]) release_main_surface_005eba40(surface);
    }
    auto* array = surfaces;
    count = 0;
    if (array) ::_memFree(const_cast<void**>(array));
    surfaces = nullptr;
}

}
