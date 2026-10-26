#include "renderer_texture_image_lifetime.h"
#include "core/task_thread.h"

using nr2003::core::copy_n_006c4b00;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

// NR2003.exe 0x006f85d8; the next object table starts at 0x006f85dc.
#pragma section(".rdata$texture_image", read)
__declspec(allocate(".rdata$texture_image")) void* texture_image_table_006f85d8[1] = {
    reinterpret_cast<void*>(&destroy_texture_image_005d5360),
};

#pragma optimize("", off)
// NR2003.exe 005D5360..005D5381, 34 bytes. Read the actual late deletion flag.
__declspec(noinline) void* __fastcall destroy_texture_image_005d5360(
    void* object, void*, std::uint32_t volatile flags_home) {
    dispose_texture_image_005e91a0(object);
    const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(&flags_home);
    if ((flags & 1u) != 0 && object) _memFree(object);
    return object;
}
#pragma optimize("", on)

#pragma runtime_checks("", off)
#pragma optimize("gt", on)
// NR2003.exe 005E91A0..005E929F, 256 bytes. Keep late fields and the genuine clear call.
__declspec(noinline) void __fastcall dispose_texture_image_005e91a0(void* object) {
    auto* base = static_cast<std::uint8_t*>(object);
    auto* name = *reinterpret_cast<const char* volatile*>(base + 8);
    *reinterpret_cast<void** volatile*>(base) = texture_image_table_006f85d8;
    if (name) {
        char copied_name[0x100];
        copy_n_006c4b00(copied_name, name, 0x100);
        ResourceNodeBase* volatile found;
        ResourceNodeBase* volatile temporary;
        const auto count = *reinterpret_cast<const volatile std::uint32_t*>(&texture_cache_state_00f6e468);
        if (count != 0) {
            auto* root = *reinterpret_cast<void* volatile*>(reinterpret_cast<std::uint8_t*>(&texture_cache_state_00f6e468) + 0x0C);
            RendererTextureCacheKey volatile key;
            copy_n_006c4b00(const_cast<char*>(key.filename), copied_name, 0x100);
            key.image = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(root) + 0x110);
            auto* output = const_cast<ResourceNodeBase**>(&temporary);
            auto* cell = texture_cache_find_005e45b0(&texture_cache_state_00f6e468,
                output, output, const_cast<const char*>(key.filename));
            found = *static_cast<ResourceNodeBase* volatile*>(cell);
        } else {
            texture_image_cache_end_005ea8b0(&texture_cache_state_00f6e468, nullptr,
                const_cast<ResourceNodeBase**>(&found));
        }
        auto* selected = found;
        auto* end = reinterpret_cast<ResourceNodeBase*>(reinterpret_cast<std::uint8_t*>(&texture_cache_state_00f6e468) + 4);
        if (selected != end) {
            texture_image_cache_erase_005ea8c0(&texture_cache_state_00f6e468, nullptr,
                const_cast<ResourceNodeBase**>(&temporary), selected);
        }
        auto* current_name = *reinterpret_cast<void* volatile*>(base + 8);
        if (current_name) _memFree(current_name);
    }
    auto* secondary_name = *reinterpret_cast<void* volatile*>(base + 0x10);
    if (secondary_name) _memFree(secondary_name);
    auto* directory = *reinterpret_cast<void* volatile*>(base + 0x14);
    if (directory) _memFree(directory);
    auto* renderer_object = *reinterpret_cast<void* volatile*>(base + 0x18);
    if (renderer_object) {
        auto* table = *reinterpret_cast<void** volatile*>(renderer_object);
        using Release = void (__fastcall*)(void*, void*);
        auto release = *reinterpret_cast<Release volatile*>(reinterpret_cast<std::uint8_t*>(table) + 4);
        release(renderer_object, table);
    }
    *reinterpret_cast<void* volatile*>(base + 0x18) = nullptr;
    clear_texture_image_surfaces_005e92a0(object);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
