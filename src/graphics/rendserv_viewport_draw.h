#pragma once

#include <cstdint>

namespace nr::graphics {

struct RendservRenderer;

extern "C" {
void __fastcall rendserv_enable_clip_100061e0(RendservRenderer*);
void __fastcall rendserv_set_clip_10006440(
    RendservRenderer*, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height);
void __fastcall rendserv_draw_axis_line_10006590(
    RendservRenderer*, void*, std::int32_t x0, std::int32_t y0,
    std::int32_t x1, std::int32_t y1, const std::uint8_t* bgr);
void __fastcall rendserv_fill_rect_10006700(
    RendservRenderer*, void*, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, const std::uint8_t* bgra);
void __fastcall rendserv_draw_bitmap_text_10006f70(
    RendservRenderer*, void*, std::int32_t x, std::int32_t y,
    const char* text, std::uint32_t bgra, std::uint32_t unused);
void __fastcall rendserv_present_10006240(RendservRenderer*, void*, std::uint32_t, std::uint32_t);
}

} // namespace nr::graphics
