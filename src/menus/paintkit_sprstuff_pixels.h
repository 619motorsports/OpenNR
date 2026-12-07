#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr2003::paintkit::play50 {
struct Dispatch;
}

namespace nr2003::paintkit::sprstuff {

using Word = std::uint32_t;
using Int = std::int32_t;
using Byte = std::uint8_t;

using Host = play50::Dispatch;

struct PixelView {
    Byte* pixels;
    Word width;
    Word height;
    Word pitch;
    Word flags;
};

struct PixelReply {
    Word status;
    PixelView view;
};

struct PixelLease {
    explicit PixelLease(Host* bus) : host(bus) {}
    ~PixelLease() noexcept(false);
    PixelLease(const PixelLease&) = delete;
    PixelLease& operator=(const PixelLease&) = delete;

    bool borrow(Word id, Word selector, Word request);
    void release();

    Word spriteId = 0;
    Word selector = 0;
    PixelView view{};
    Word updateWord = 0;
    Word pixelBytes = 4;
    Host* host;
};

Int readPixel(Host* host, Word id, Int x, Int y, Word* red, Word* green,
              Word* blue, Word* alpha);
Int updatePixel(Host* host, Word id, Int x, Int y, Int red, Int green, Int blue, Int alpha);
Int alphaBounds(Host* host, Word id, Word* x, Word* y, Word* width, Word* height,
                Int threshold);

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "PaintKit uses the Win32 x86 ABI");
NR_ASSERT_LAYOUT_32((sizeof(PixelReply) == 0x18 && offsetof(PixelReply, view) == 0x04), "");
NR_ASSERT_LAYOUT_32((sizeof(PixelView) == 0x14 && offsetof(PixelView, pitch) == 0x0c &&
              offsetof(PixelView, flags) == 0x10), "");
NR_ASSERT_LAYOUT_32((sizeof(PixelLease) == 0x28 && offsetof(PixelLease, view) == 0x08 &&
              offsetof(PixelLease, updateWord) == 0x1c && offsetof(PixelLease, pixelBytes) == 0x20 &&
              offsetof(PixelLease, host) == 0x24), "");

} // namespace nr2003::paintkit::sprstuff
