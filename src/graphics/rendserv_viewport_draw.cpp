#include "../platform/msvc_alias.h"
#include "rendserv_viewport_draw.h"

#include "rendserv_renderer_state.h"

#include <utility>

namespace nr::graphics {

extern "C" {
extern RendservRenderer* volatile rendserv_active_renderer_10042244;
}

namespace {
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

const volatile RendservGdiSurface* selected_surface(const RendservRenderer* renderer) {
    const auto* selection = static_cast<const GdiSelection*>(renderer->selection);
    return selection ? selection->surface : nullptr;
}

std::int32_t add32(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}

std::int32_t sub32(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) - static_cast<std::uint32_t>(b));
}

struct Bounds {
    std::int32_t left, top, right, bottom;
};

Bounds draw_bounds(const RendservRenderer* renderer, const volatile RendservGdiSurface& surface) {
    Bounds bounds{0, 0, surface.width, surface.height};
    if (renderer->flag_5d) {
        const auto x = static_cast<std::int32_t>(renderer->word_4d);
        const auto y = static_cast<std::int32_t>(renderer->word_51);
        const auto right = add32(x, static_cast<std::int32_t>(renderer->word_55));
        const auto bottom = add32(y, static_cast<std::int32_t>(renderer->word_59));
        if (x > 0) bounds.left = x;
        if (y > 0) bounds.top = y;
        if (right < bounds.right) bounds.right = right;
        if (bottom < bounds.bottom) bounds.bottom = bottom;
    }
    return bounds;
}

std::int32_t clamp_endpoint(std::int32_t value, std::int32_t low, std::int32_t high) {
    if (value < low) value = low;
    if (value > high) value = high;
    return value;
}

void clip_extent(std::int32_t& start, std::int32_t& extent, std::int32_t low, std::int32_t high) {
    if (start < low) {
        extent = sub32(extent, sub32(low, start));
        start = low;
    }
    if (add32(start, extent) > high) extent = sub32(high, start);
}

// Native addressing uses three bytes per pixel and the stored pitch, not DIB padding.
std::uintptr_t pixel_at(std::uintptr_t base, std::uint32_t pitch, std::int32_t x, std::int32_t y) {
    return base + pitch * static_cast<std::uint32_t>(y) + 3u * static_cast<std::uint32_t>(x);
}

// 10038328: 128x128 coverage atlas. Each mask packs eight 0/255 samples, leftmost in bit 0.
constexpr std::uint8_t glyph_atlas[128 * 16] = {
#include "clean_debug_font_packed.inc"
};
} // namespace

extern "C" {

void __fastcall rendserv_enable_clip_100061e0(RendservRenderer* renderer) {
    renderer->flag_5d = 1;
}

void __fastcall rendserv_set_clip_10006440(
    RendservRenderer* renderer, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) {
    renderer->word_4d = x;
    renderer->word_51 = y;
    renderer->word_55 = width;
    renderer->word_59 = height;
    rendserv_enable_clip_100061e0(rendserv_active_renderer_10042244);
}

void __fastcall rendserv_draw_axis_line_10006590(
    RendservRenderer* renderer, void*, std::int32_t x0, std::int32_t y0,
    std::int32_t x1, std::int32_t y1, const std::uint8_t* bgr) {
    const auto* surface = selected_surface(renderer);
    if (!surface) return;

    const auto bounds = draw_bounds(renderer, *surface);
    x0 = clamp_endpoint(x0, bounds.left, bounds.right);
    x1 = clamp_endpoint(x1, bounds.left, bounds.right);
    y0 = clamp_endpoint(y0, bounds.top, bounds.bottom);
    y1 = clamp_endpoint(y1, bounds.top, bounds.bottom);
    if (x0 == x1 && y0 == y1) return;

    const auto pixels = reinterpret_cast<std::uintptr_t>(surface->pixels);
    const auto pitch = static_cast<std::uint32_t>(surface->row_bytes);
    std::uint32_t step, count;
    if (x0 == x1) {
        if (y0 > y1) std::swap(y0, y1);
        step = pitch;
        count = static_cast<std::uint32_t>(sub32(y1, y0));
    } else if (y0 == y1) {
        if (x0 > x1) std::swap(x0, x1);
        step = 3;
        count = static_cast<std::uint32_t>(sub32(x1, x0));
    } else {
        return;
    }

    auto address = pixel_at(pixels, pitch, x0, y0);
    const volatile std::uint8_t* color = bgr;
    const auto green = color[1];
    const auto blue = color[0];
    const auto red = color[2];
    do {
        auto* pixel = reinterpret_cast<std::uint8_t*>(address);
        pixel[0] = blue;
        pixel[1] = green;
        pixel[2] = red;
        address += step;
    } while (--count);
}

void __fastcall rendserv_fill_rect_10006700(
    RendservRenderer* renderer, void*, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, const std::uint8_t* bgra) {
    const auto* surface = selected_surface(renderer);
    if (!surface) return;

    const auto bounds = draw_bounds(renderer, *surface);
    clip_extent(x, width, bounds.left, bounds.right);
    clip_extent(y, height, bounds.top, bounds.bottom);
    if (width <= 0 || height <= 0) return;

    const auto pitch = static_cast<std::uint32_t>(surface->row_bytes);
    auto row = pixel_at(reinterpret_cast<std::uintptr_t>(surface->pixels), pitch, x, y);
    const unsigned alpha = static_cast<const volatile std::uint8_t*>(bgra)[3];
    if (alpha <= 5 || add32(y, height) <= y || add32(x, width) <= x) return;

    if (alpha >= 251) {
        do {
            auto address = row;
            auto remaining = width;
            do {
                auto* pixel = reinterpret_cast<std::uint8_t*>(address);
                // The opaque loop reloads the source bytes for each pixel.
                pixel[0] = bgra[0];
                pixel[1] = bgra[1];
                pixel[2] = bgra[2];
                address += 3;
            } while (--remaining);
            row += pitch;
        } while (--height);
        return;
    }

    const unsigned inverse = 255 - alpha;
    do {
        // The blended loop samples the color once per row.
        const unsigned blue = bgra[0] * alpha;
        const unsigned green = bgra[1] * alpha;
        const unsigned red = bgra[2] * alpha;
        auto address = row;
        auto remaining = width;
        do {
            auto* pixel = reinterpret_cast<std::uint8_t*>(address);
            pixel[0] = static_cast<std::uint8_t>((pixel[0] * inverse + blue) >> 8);
            pixel[1] = static_cast<std::uint8_t>((pixel[1] * inverse + green) >> 8);
            pixel[2] = static_cast<std::uint8_t>((pixel[2] * inverse + red) >> 8);
            address += 3;
        } while (--remaining);
        row += pitch;
    } while (--height);
}

void __fastcall rendserv_draw_bitmap_text_10006f70(
    RendservRenderer* renderer, void*, std::int32_t x, std::int32_t y,
    const char* text, std::uint32_t bgra, std::uint32_t) {
    const auto* surface = selected_surface(renderer);
    if (!surface) return;

    const auto pixels = reinterpret_cast<std::uintptr_t>(surface->pixels);
    const auto pitch = static_cast<std::uint32_t>(surface->row_bytes);
    if (!text) return;

    const auto blue = static_cast<std::uint8_t>(((bgra & 0xff) * 255) >> 8);
    const auto green = static_cast<std::uint8_t>(((bgra >> 8 & 0xff) * 255) >> 8);
    const auto red = static_cast<std::uint8_t>(((bgra >> 16 & 0xff) * 255) >> 8);
    auto* cursor = reinterpret_cast<const std::uint8_t*>(text);
    while (const auto code = *cursor++) {
        const auto bounds = draw_bounds(renderer, *surface);
        std::int32_t width = 8, height = 8;
        clip_extent(x, width, bounds.left, bounds.right);
        clip_extent(y, height, bounds.top, bounds.bottom);
        const std::int32_t atlas_x = (code & 15) * 8;
        const std::int32_t atlas_y = (code >> 4) * 8;
        if (width > 0 && height > 0 && add32(atlas_y, height) > atlas_y && add32(atlas_x, width) > atlas_x) {
            auto row = pixel_at(pixels, pitch, x, y);
            auto atlas_row = atlas_y * 16 + (code & 15);
            do {
                auto address = row;
                auto remaining = width;
                auto atlas_column = atlas_row;
                do {
                    auto mask = glyph_atlas[atlas_column++];
                    const auto chunk = remaining < 8 ? remaining : 8;
                    for (auto i = 0; i < chunk; ++i, address += 3, mask >>= 1) {
                        auto* pixel = reinterpret_cast<std::uint8_t*>(address);
                        const bool covered = (mask & 1) != 0;
                        pixel[0] = covered ? blue : 0;
                        pixel[1] = covered ? green : 0;
                        pixel[2] = covered ? red : 0;
                    }
                    remaining -= chunk;
                } while (remaining);
                row += pitch;
                atlas_row += 16;
            } while (--height);
        }
        // Left/top clipping changes the destination pen, not the source glyph origin.
        x = add32(x, 8);
    }
}

} // extern "C"
} // namespace nr::graphics
