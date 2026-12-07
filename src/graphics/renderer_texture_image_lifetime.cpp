#include "renderer_texture_image_lifetime.h"
#include "core/task_thread.h"
#if defined(NR2003_SERVER_FOREGROUND)
#include "server_startup_image.h"
#endif

using nr2003::core::copy_n_006c4b00;

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {

using menus::RendererTextureCacheKey;
using menus::ResourceNodeBase;

// server.exe 005EA3C0..005EA3CB.
static __declspec(noinline) void* __fastcall texture_image_cache_end_005ea3c0(void* tree, void*, void* output) {
    *static_cast<ResourceNodeBase**>(output) = &static_cast<menus::ResourceTree*>(tree)->sentinel;
    return output;
}

// server.exe 006F75D8..006F75DB, one deleting destructor.
#pragma section(".rdata$texture_image_server", read)
__declspec(allocate(".rdata$texture_image_server")) void* texture_image_table_006f75d8[1] = {
    reinterpret_cast<void*>(&destroy_texture_image_005d4e70),
};

static constexpr auto image_table = texture_image_table_006f75d8;
static auto& cache_state = texture_cache_state_00f6d4d8;
static constexpr auto cache_find = texture_cache_find_005e40c0;
static constexpr auto cache_end = texture_image_cache_end_005ea3c0;
static constexpr auto cache_erase = texture_image_cache_erase_005ea3d0;
static constexpr auto clear_surfaces = clear_texture_image_surfaces_005e8db0;
static constexpr auto dispose_image = dispose_texture_image_005e8cb0;
#else
namespace nr2003::menus {

// NR2003.exe 0x006f85d8; the next object table starts at 0x006f85dc.
#pragma section(".rdata$texture_image", read)
__declspec(allocate(".rdata$texture_image")) void* texture_image_table_006f85d8[1] = {
    reinterpret_cast<void*>(&destroy_texture_image_005d5360),
};

static constexpr auto image_table = texture_image_table_006f85d8;
static auto& cache_state = texture_cache_state_00f6e468;
static constexpr auto cache_find = texture_cache_find_005e45b0;
static constexpr auto cache_end = texture_image_cache_end_005ea8b0;
static constexpr auto cache_erase = texture_image_cache_erase_005ea8c0;
static constexpr auto clear_surfaces = clear_texture_image_surfaces_005e92a0;
static constexpr auto dispose_image = dispose_texture_image_005e91a0;
#endif

#pragma optimize("", off)
#if defined(NR2003_SERVER_FOREGROUND)
// server.exe 005D4E70..005D4E91, 34 bytes.
__declspec(noinline) void* __fastcall destroy_texture_image_005d4e70(
#else
// NR2003.exe 005D5360..005D5381, 34 bytes. Read the actual late deletion flag.
__declspec(noinline) void* __fastcall destroy_texture_image_005d5360(
#endif
    void* object, void*, std::uint32_t volatile flags_home) {
    dispose_image(object);
    const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(&flags_home);
    if ((flags & 1u) != 0 && object) _memFree(object);
    return object;
}
#pragma optimize("", on)

#pragma runtime_checks("", off)
#pragma optimize("gt", on)
#if defined(NR2003_SERVER_FOREGROUND)
// server.exe 005E8CB0..005E8DAF, 256 bytes. Use the Server cache and clear routine.
__declspec(noinline) void __fastcall dispose_texture_image_005e8cb0(void* object) {
#else
// NR2003.exe 005E91A0..005E929F, 256 bytes. Keep late fields and the genuine clear call.
__declspec(noinline) void __fastcall dispose_texture_image_005e91a0(void* object) {
#endif
    auto* base = static_cast<std::uint8_t*>(object);
    auto* name = *reinterpret_cast<const char* volatile*>(base + 8);
    *reinterpret_cast<void** volatile*>(base) = image_table;
    if (name) {
        char copied_name[0x100];
        copy_n_006c4b00(copied_name, name, 0x100);
        ResourceNodeBase* volatile found;
        ResourceNodeBase* volatile temporary;
        const auto count = static_cast<volatile menus::ResourceTree&>(cache_state).count;
        if (count != 0) {
            auto* root = static_cast<volatile menus::ResourceTree&>(cache_state).sentinel.left;
            RendererTextureCacheKey volatile key;
            copy_n_006c4b00(const_cast<char*>(key.filename), copied_name, 0x100);
            key.image = *reinterpret_cast<void* volatile*>(reinterpret_cast<std::uint8_t*>(root) + 0x110);
            auto* output = const_cast<ResourceNodeBase**>(&temporary);
            auto* cell = cache_find(&cache_state,
                output, output, const_cast<const char*>(key.filename));
            found = *static_cast<ResourceNodeBase* volatile*>(cell);
        } else {
            cache_end(&cache_state, nullptr,
                const_cast<ResourceNodeBase**>(&found));
        }
        auto* selected = found;
        auto* end = &cache_state.sentinel;
        if (selected != end) {
            cache_erase(&cache_state, nullptr,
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
    clear_surfaces(object);
}

#if defined(NR2003_SERVER_FOREGROUND)
// server.exe 005E8DB0..005E8DF0. Reload the surface array for each release.
__declspec(noinline) void __fastcall clear_texture_image_surfaces_005e8db0(void* object) {
    using nr::graphics::PixelSurface;
    auto* base = static_cast<std::uint8_t*>(object);
    auto& count = *reinterpret_cast<volatile std::uint32_t*>(base + 0x28);
    auto& surfaces = *reinterpret_cast<PixelSurface* volatile* volatile*>(base + 0x30);
    for (auto index = count - 1u; static_cast<std::int32_t>(index) >= 0; --index) {
        if (auto* surface = surfaces[index]) release_startup_surface_005eb550(surface);
    }
    auto* array = surfaces;
    count = 0;
    if (array) _memFree(const_cast<PixelSurface**>(array));
    surfaces = nullptr;
}
#endif
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
