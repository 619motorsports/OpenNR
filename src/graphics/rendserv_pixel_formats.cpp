#include "../platform/msvc_alias.h"
#include <cstddef>
#include <cstdint>

namespace nr::graphics {
namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;

enum class Format : unsigned { rgb565 = 3, xrgb1555 = 4, bgr24 = 6, bgra32 = 7 };

struct PixelFormat {
    const void* const* volatile table;
};

struct Point { Word x, y; };
struct PixelSpan {
    Byte* colors;
    const Point* points;
    Int count;
};

#pragma pack(push, 1)
template<class T> struct Unaligned { T value; };
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(PixelFormat) == 4 && sizeof(Point) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(PixelSpan) == 0xc && offsetof(PixelSpan, count) == 8), "");

template<class T> T read(const volatile Byte* address) {
    return reinterpret_cast<const volatile Unaligned<T>*>(address)->value;
}

template<class T> void write(volatile Byte* address, T word) {
    reinterpret_cast<volatile Unaligned<T>*>(address)->value = word;
}

template<Format F, class Pixels>
Pixels* pixel(Pixels* pixels, Word stride, Word x, Word y) {
    constexpr Word bytes = F == Format::bgr24 ? 3 : F == Format::bgra32 ? 4 : 2;
    const auto address = reinterpret_cast<std::uintptr_t>(pixels) + y * stride + x * bytes;
    return reinterpret_cast<Pixels*>(address);
}

template<Format F>
void read_color(const volatile Byte* source, volatile Byte* color) {
    if constexpr (F == Format::bgr24) {
        color[2] = source[2];
        const auto green = source[1];
        const auto blue = source[0];
        color[1] = green;
        color[0] = blue;
    } else if constexpr (F == Format::bgra32) {
        const auto packed = read<Word>(source);
        color[2] = static_cast<Byte>(packed >> 16);
        color[1] = static_cast<Byte>(packed >> 8);
        color[0] = static_cast<Byte>(packed);
    } else {
        const auto packed = read<std::uint16_t>(source);
        if constexpr (F == Format::rgb565) {
            color[2] = static_cast<Byte>((packed >> 8) & 0xf8u);
            color[1] = static_cast<Byte>((packed >> 3) & 0xfcu);
        } else {
            color[2] = static_cast<Byte>((packed >> 7) & 0xf8u);
            color[1] = static_cast<Byte>((packed >> 2) & 0xf8u);
        }
        color[0] = static_cast<Byte>(packed << 3);
    }
}

template<Format F>
std::uint16_t pack_word(const volatile Byte* color) {
    const Word red = color[2] & 0xf8u;
    const Word green = color[1];
    const Word blue = color[0] >> 3;
    if constexpr (F == Format::rgb565)
        return static_cast<std::uint16_t>((red << 8) | ((green & 0xfcu) << 3) | blue);
    else
        return static_cast<std::uint16_t>(0x8000u | (red << 7) | ((green & 0xf8u) << 2) | blue);
}

template<Format F>
void __fastcall read_pixel(PixelFormat*, void*, const Byte* pixels, Word y, Word x, Word stride, Byte* color) {
    read_color<F>(pixel<F>(pixels, stride, x, y), color);
}

template<Format F>
void __fastcall read_span(PixelFormat*, void*, const Byte* pixels, Word stride, const PixelSpan* span) {
    const auto count = span->count;
    if (count <= 0) return;
    auto* color = span->colors;
    const auto* points = span->points;
    for (Int i = 0; i != count; ++i, color += 4)
        read_color<F>(pixel<F>(pixels, stride, points[i].x, points[i].y), color);
}

template<Format F>
void __fastcall write_pixel(PixelFormat*, void*, Byte* pixels, Word y, Word x, Word stride,
                            const volatile Byte* color) {
    auto* const output = pixel<F>(pixels, stride, x, y);
    if constexpr (F == Format::bgr24) {
        read_color<F>(color, output);
    } else if constexpr (F == Format::bgra32) {
        write(output, read<Word>(color));
    } else {
        write(output, pack_word<F>(color));
    }
}

template<Format F>
void __fastcall write_span(PixelFormat*, void*, Byte* pixels, Word stride, const PixelSpan* span) {
    const auto count = span->count;
    if (count <= 0) return;
    const volatile Byte* color = span->colors;
    const auto* points = span->points;
    for (Int i = 0; i != count; ++i, color += 4) {
        volatile Byte* const output = pixel<F>(pixels, stride, points[i].x, points[i].y);
        if constexpr (F == Format::bgr24) {
            output[2] = color[2];
            output[1] = color[1];
            output[0] = color[0];
        } else if constexpr (F == Format::bgra32) {
            write(output, read<Word>(color));
        } else {
            write(output, pack_word<F>(color));
        }
    }
}

template<Format F>
void __fastcall fill_span(PixelFormat*, void*, Byte* pixels, Word stride, const PixelSpan* span,
                          const volatile Byte* color) {
    const auto count = span->count;
    if (count <= 0) return;
    const auto* points = span->points;
    if constexpr (F == Format::bgr24) {
        const auto green = color[1];
        const auto red = color[2];
        const auto blue = color[0];
        for (Int i = 0; i != count; ++i) {
            volatile Byte* const output = pixel<F>(pixels, stride, points[i].x, points[i].y);
            output[1] = green;
            output[2] = red;
            output[0] = blue;
        }
    } else {
        const auto packed = [&] {
            if constexpr (F == Format::bgra32) return read<Word>(color);
            else return pack_word<F>(color);
        }();
        for (Int i = 0; i != count; ++i)
            write(pixel<F>(pixels, stride, points[i].x, points[i].y), packed);
    }
}

// 1003523C, 10035250, 10035264, and 10035278 have the same order.
template<Format F> const void* const methods[]{
    reinterpret_cast<const void*>(read_span<F>),
    reinterpret_cast<const void*>(read_pixel<F>),
    reinterpret_cast<const void*>(fill_span<F>),
    reinterpret_cast<const void*>(write_span<F>),
    reinterpret_cast<const void*>(write_pixel<F>),
};

PixelFormat rgb565_10042c40, bgra32_10042c3c, xrgb1555_10042c54, bgr24_10042c44;

} // namespace

extern "C" {
void __cdecl rendserv_rgb565_init_1001a0b0() { rgb565_10042c40.table = methods<Format::rgb565>; }
void __cdecl rendserv_bgra32_init_1001a0d0() { bgra32_10042c3c.table = methods<Format::bgra32>; }
void __cdecl rendserv_xrgb1555_init_1001a0f0() { xrgb1555_10042c54.table = methods<Format::xrgb1555>; }
void __cdecl rendserv_bgr24_init_1001a110() { bgr24_10042c44.table = methods<Format::bgr24>; }

void* __fastcall rendserv_find_pixel_format_1001a130(void*, void*, Word format) {
    switch (static_cast<Format>(format)) {
    case Format::rgb565: return &rgb565_10042c40;
    case Format::xrgb1555: return &xrgb1555_10042c54;
    case Format::bgr24: return &bgr24_10042c44;
    case Format::bgra32: return &bgra32_10042c3c;
    }
    return nullptr;
}
}

} // namespace nr::graphics
