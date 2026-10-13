#include "surface_allocation.h"

enum success : int;
__declspec(dllimport) success __cdecl _memAlloc(void** output, unsigned long size);
__declspec(dllimport) void __cdecl _memFree(void* memory);

namespace nr::graphics {

// rend_ogl.dll 0x10075c14 starts at zero.
std::uint32_t allocated_surface_bytes = 0;

// rend_ogl.dll 0x10001250. See docs/graphics.md.
std::int32_t create_surface(PixelSurface** output, std::uint32_t format,
    std::int32_t width, std::int32_t height) {
    void* memory = nullptr;
    const auto allocated = _memAlloc(&memory, 24);
    *output = static_cast<int>(allocated) != 0 ? static_cast<PixelSurface*>(memory) : nullptr;
    if (*output == nullptr) return 0;

    auto surface = *output;
    surface->allocation_size = 0;
    const auto columns = static_cast<std::uint32_t>(width);
    const auto rows = static_cast<std::uint32_t>(height);
    switch (format) {
    case 3: case 4: case 5: case 12: case 13: case 17:
        surface->stride = (columns * 2 + 2) & 0xfffffffc;
        surface->allocation_size = surface->stride * rows;
        break;
    case 6: case 15:
        surface->stride = (columns * 3 + 3) & 0xfffffffc;
        surface->allocation_size = surface->stride * rows;
        break;
    case 7: case 14: case 16:
        surface->stride = columns * 4;
        surface->allocation_size = surface->stride * rows;
        break;
    case 8: case 9:
        surface->stride = (columns + 3) & 0xfffffffc;
        surface->allocation_size = surface->stride * rows;
        break;
    case 10:
        surface->stride = static_cast<std::uint32_t>((width < 4 ? 4 : width) >> 1);
        surface->allocation_size = surface->stride * static_cast<std::uint32_t>(height < 4 ? 4 : height);
        break;
    case 11:
        surface->stride = static_cast<std::uint32_t>(width < 4 ? 4 : width);
        surface->allocation_size = surface->stride * static_cast<std::uint32_t>(height < 4 ? 4 : height);
        break;
    default:
        // The original branch passes the output address to _memFree.
        _memFree(output);
        return 0;
    }

    memory = nullptr;
    const auto pixels_allocated = _memAlloc(&memory, surface->allocation_size);
    surface = *output;
    surface->pixels = static_cast<int>(pixels_allocated) != 0 ? static_cast<std::uint8_t*>(memory) : nullptr;
    if (surface->pixels != nullptr) {
        surface->format = format;
        surface->width = width;
        surface->height = height;
        allocated_surface_bytes += surface->allocation_size;
        return 1;
    }
    if (surface != nullptr) _memFree(surface);
    *output = nullptr;
    return 0;
}

// rend_ogl.dll 0x10001f50. See docs/graphics.md.
void release_surface(PixelSurface* surface) {
    const auto size = surface->allocation_size;
    surface->allocation_size = 0;
    allocated_surface_bytes -= size;
    if (surface->pixels != nullptr) _memFree(surface->pixels);
    surface->pixels = nullptr;
    _memFree(surface);
}

}
