#include "main_image.h"
#include "pixels.h"
#include "startup_image_decode.h"
#include "menus/bff_input.h"
#include "core/series_profiles.h"
#include "runtime/rts.h"

#include <cstring>

extern "C" __declspec(dllimport) unsigned long long __cdecl rdtsc();

namespace nr2003::menus {

std::int32_t __cdecl read_bitmap_surface_005d58e0(PapyFile*, void**);
std::int32_t __cdecl read_main_surface_005eb930(void**, PapyFile*);

// NR2003.exe 0x006f380c contains one deleting destructor entry.
void* image_table_006f380c[] = {reinterpret_cast<void*>(destroy_image_004e8de0)};

// NR2003.exe 0x005eba40. See docs/graphics.md.
void __cdecl release_main_surface_005eba40(void* value) {
    auto surface = static_cast<nr::graphics::PixelSurface*>(value);
    main_surface_bytes_00f6e884 -= surface->allocation_size;
    surface->allocation_size = 0;
    if (surface->pixels != nullptr) ::_memFree(surface->pixels);
    surface->pixels = nullptr;
    ::_memFree(surface);
}

// NR2003.exe 0x005d7be0. See docs/graphics.md.
void __fastcall clear_image_005d7be0(MainImage* image) {
    image->table = image_table_006f380c;
    if (image->frames != nullptr) ::_memFree(image->frames);
    image->frames = nullptr;
    if (image->surface != nullptr) release_main_surface_005eba40(image->surface);
    image->surface = nullptr;
    if (image->name != nullptr) ::_memFree(image->name);
    image->name = nullptr;
    image->frame_count = 0;
}

// NR2003.exe 0x004e8de0. The unused EDX argument retains the native destructor ABI.
MainImage* __fastcall destroy_image_004e8de0(MainImage* image, void*, std::uint32_t flags) {
    clear_image_005d7be0(image);
    if ((flags & 1) != 0 && image != nullptr) ::_memFree(image);
    return image;
}

static std::int32_t read_stp_surface(void** surface, ::PapyFile* file) {
    return read_main_surface_005eb930(surface, reinterpret_cast<PapyFile*>(file));
}

// Main 005D7B40.
std::int32_t MainImage::decode_stp_005d7b40(const char* path, PapyFile* file) {
    return graphics::detail::decode_stp<MainImage, read_stp_surface>(this, path, reinterpret_cast<::PapyFile*>(file));
}

// NR2003.exe 0x005d7da0. See docs/graphics.md.
std::int32_t MainImage::adopt_surface_005d7da0(void* pixels, std::int32_t count, void* descriptors) {
    if (surface != nullptr || frame_count > 0 || count < 1 || pixels == nullptr) return 0;
    surface = pixels;
    frame_count = count;
    void* allocation = nullptr;
    const auto allocated = ::_memAlloc(&allocation, 16);
    name = static_cast<int>(allocated) != 0 ? static_cast<char*>(allocation) : nullptr;
    if (name == nullptr) return 0;
    const auto previous = image_id_counter_00f5e878 & 0xffff;
    image_id_counter_00f5e878 = (image_id_counter_00f5e878 & 0xffff0000) | ((previous + 1) & 0xffff);
    const auto timestamp = static_cast<std::uint32_t>(::rdtsc());
    nr2003::core::format_006c4f81(name, "%08x_%u", timestamp, previous);
    frames = descriptors;
    return 1;
}

// NR2003.exe 0x005d3ad0. See docs/graphics.md.
std::int32_t __cdecl load_stp_005d3ad0(PapyFile* file, void** output) {
    *output = nullptr;
    void* allocation = nullptr;
    if (static_cast<int>(::_memAlloc(&allocation, 24)) != 0 && allocation != nullptr) {
        auto image = static_cast<MainImage*>(allocation);
        *image = {image_table_006f380c, 1, nullptr, nullptr, nullptr, 0};
        const auto path = ::fileName(reinterpret_cast<::PapyFile*>(file));
        if (image->decode_stp_005d7b40(path, file) == 1) {
            *output = image;
            return 1;
        }
        --image->references;
        if (static_cast<std::int32_t>(image->references) < 1) {
            using Destroy = MainImage* (__thiscall*)(MainImage*, std::uint32_t);
            reinterpret_cast<Destroy>(image->table[0])(image, 1);
        }
    }
    return 0;
}

// NR2003.exe 0x005d5670. See docs/graphics.md.
std::int32_t __cdecl load_bitmap_005d5670(PapyFile* file, void** output) {
    *output = nullptr;
    void* surface = nullptr;
    if (read_bitmap_surface_005d58e0(file, &surface) != 1) return 0;
    void* allocation = nullptr;
    const auto image_allocated = ::_memAlloc(&allocation, 24);
    auto image = static_cast<int>(image_allocated) != 0 ? static_cast<MainImage*>(allocation) : nullptr;
    if (image != nullptr) *image = {image_table_006f380c, 1, nullptr, nullptr, nullptr, 0};
    allocation = nullptr;
    const auto frames_allocated = ::_memAlloc(&allocation, 12);
    auto descriptor = static_cast<int>(frames_allocated) != 0 ? static_cast<std::uint16_t*>(allocation) : nullptr;
    if (image != nullptr) {
        if (descriptor != nullptr) {
            const auto pixels = static_cast<nr::graphics::PixelSurface*>(surface);
            descriptor[0] = 0;
            descriptor[1] = 0;
            descriptor[2] = static_cast<std::uint16_t>(pixels->width);
            descriptor[3] = static_cast<std::uint16_t>(pixels->height);
            descriptor[4] = 0;
            descriptor[5] = 0;
            if (image->adopt_surface_005d7da0(surface, 1, descriptor) != 0) {
                *output = image;
                return 1;
            }
        }
        --image->references;
        if (static_cast<std::int32_t>(image->references) < 1) {
            using Destroy = MainImage* (__thiscall*)(MainImage*, std::uint32_t);
            reinterpret_cast<Destroy>(image->table[0])(image, 1);
        }
    }
    if (descriptor != nullptr) ::_memFree(descriptor);
    release_main_surface_005eba40(surface);
    return 0;
}

// NR2003.exe 0x005d3930. See docs/graphics.md.
bool __cdecl bind_bitmap_005d3930(void* value, void** output) {
    if (renderer_00f5e874 == nullptr) return false;
    using Bind = std::int32_t (__thiscall*)(void*, void**, void*);
    auto table = *static_cast<void***>(renderer_00f5e874);
    const auto result = reinterpret_cast<Bind>(table[0x110 / 4])(renderer_00f5e874, output, value);
    auto image = static_cast<MainImage*>(value);
    --image->references;
    if (static_cast<std::int32_t>(image->references) < 1) {
        using Destroy = MainImage* (__thiscall*)(MainImage*, std::uint32_t);
        reinterpret_cast<Destroy>(image->table[0])(image, 1);
    }
    return result == 1;
}

}
