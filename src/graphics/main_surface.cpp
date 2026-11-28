#include "main_image.h"
#include "main_surface_validation.h"
#include "startup_image_decode.h"

namespace nr2003::menus {

using graphics::detail::create_surface;
using graphics::detail::SurfaceReadContext;
using graphics::detail::read_surface;

std::int32_t __cdecl create_main_surface_005eaa10(void** output, std::uint32_t format,
    std::int32_t width, std::int32_t height) {
    return create_surface(output, format, width, height, main_surface_bytes_00f6e884);
}

// Main 005EBBB0.
std::int32_t __cdecl main_surface_reject_005ebbb0(void* context, unsigned long id, unsigned long version,
    long size, ::PapyFile* file) {
    return graphics::detail::reject_surface_palette(context, id, version, size, file);
}

// Main 005EB930.
std::int32_t __cdecl read_main_surface_005eb930(void** output, PapyFile* file) {
    SurfaceReadContext context{};
    if (read_surface<main_surface_bytes_00f6e884>(context, reinterpret_cast<::PapyFile*>(file))) {
        *output = context.surface;
        return 1;
    }
    if (context.surface != nullptr) release_main_surface_005eba40(context.surface);
    return 0;
}

}
