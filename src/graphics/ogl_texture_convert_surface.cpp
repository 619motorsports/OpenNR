#include "ogl_texture_dimensions.h"
#include "ogl_texture_budget.h"
#include "ogl_framebuffer.h"
#include <GL/gl.h>
#include "ogl_texture_create.h"
#include "ogl_texture_upload.h"
#include "ogl_texture_convert.h"
#include "ogl_texture_pressure.h"
#include "ogl_texture_refresh.h"
#include "ogl_texture_residency.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_startup_fallback.h"
#include <intrin.h>
#include "ogl_texture_interface.h"
#include "ogl_texture_runtime.h"
#include <Windows.h>

namespace nr::graphics {
// rend_ogl.dll 10001420, 188 bytes.
PixelSurface* __fastcall convert_ogl_upload_surface_10001420(PixelSurface* image, void*, std::uint32_t format) {
    PixelSurface* output = nullptr;
    const auto height = ogl_frame_field<std::int32_t>(image, 8);
    const auto width = ogl_frame_field<std::int32_t>(image, 4);
    if (!create_surface(&output, format, width, height)) return output;
    const auto source_format = ogl_frame_field<std::uint32_t>(image, 0);
    auto block = ogl_frame_field<std::uintptr_t>(image, 0x10);
    auto current_height = ogl_frame_field<std::int32_t>(image, 8);
    std::uint32_t y = 0;
    if (current_height > 0) {
        auto current_width = ogl_frame_field<std::int32_t>(image, 4);
        do {
            std::uint32_t x = 0;
            if (current_width > 0) {
                do {
                    if (source_format == 10) decode_ogl_upload_block_10008ea0(reinterpret_cast<void*>(block), output, static_cast<std::int32_t>(x), static_cast<std::int32_t>(y));
                    else decode_ogl_upload_alpha_block_10009340(reinterpret_cast<void*>(block), output, static_cast<std::int32_t>(x), static_cast<std::int32_t>(y));
                    current_width = ogl_frame_field<std::int32_t>(image, 4);
                    x += 4u;
                    block += source_format == 10 ? 8u : 16u;
                } while (static_cast<std::int32_t>(x) < current_width);
            }
            current_height = ogl_frame_field<std::int32_t>(image, 8);
            y += 4u;
        } while (static_cast<std::int32_t>(y) < current_height);
    }
    return output;
}
}

