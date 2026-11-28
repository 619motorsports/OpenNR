#pragma once

#include <cstdint>

namespace nr2003::paintkit::spriteeng {

struct SpriteView {
    std::int32_t left, top, right, bottom;
    std::uint32_t id;
    std::uint16_t depth;
    const std::uint8_t* pixels;
    std::uint32_t format;
    double scalePercent;
    std::uint32_t width, height;
    SpriteView* next;
    SpriteView* previous;
    std::uint32_t selector = 0;
};

std::uint32_t viewAtPoint(const SpriteView* first, std::int32_t x, std::int32_t y);
SpriteView* findView(SpriteView* first, std::uint32_t id, std::uint32_t selector);
void checkPoint(SpriteView* first, std::int32_t width, std::int32_t height,
                std::uint32_t id, std::uint32_t selector, std::int32_t x, std::int32_t y,
                std::uint32_t& result);
void setAlphaMode(SpriteView& view, std::uint32_t mode);

} // namespace nr2003::paintkit::spriteeng
