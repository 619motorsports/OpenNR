#include "../platform/ptr32.h"
#include "main_bitmap.h"
#include <intrin.h>

namespace nr2003::menus {

// Main 00446E70, 31 bytes. Capture the last two bytes before either final store.
__declspec(noinline) void* __thiscall BitmapColorView::copy_bitmap_color_00446e70(const void*) {
    using Byte = std::uint8_t;
    const auto* home = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress());
    const auto* source = reinterpret_cast<const volatile Byte*>(home[1]);
    auto* output = reinterpret_cast<volatile Byte*>(this);
    output[0] = source[0];
    output[1] = source[1];
    const Byte blue = source[2];
    const Byte alpha = source[3];
    output[2] = blue;
    output[3] = alpha;
    return this;
}

// Main 005D54C0, 43 bytes. The high color word stays live after the first two stores.
__declspec(noinline) void __fastcall write_bitmap_bgra_005d54c0(void* bitmap, void*, std::uint32_t, std::int32_t, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(bitmap);
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress());
    const Word stride = *reinterpret_cast<const volatile Word*>(self + 12u);
    const Word x = home[2];
    const Word y = home[3];
    const Word buffer = *reinterpret_cast<const volatile Word*>(self + 16u);
    const Word color = home[1];
    const Word pixel = stride * y + x * 4u + buffer;
    *reinterpret_cast<volatile std::uint8_t*>(pixel) = static_cast<std::uint8_t>(color);
    *reinterpret_cast<volatile std::uint8_t*>(pixel + 1u) = static_cast<std::uint8_t>(color >> 8u);
    const auto high = *reinterpret_cast<const volatile std::uint16_t*>(reinterpret_cast<const volatile std::uint8_t*>(home) + 6u);
    *reinterpret_cast<volatile std::uint8_t*>(pixel + 2u) = static_cast<std::uint8_t>(high);
    *reinterpret_cast<volatile std::uint8_t*>(pixel + 3u) = static_cast<std::uint8_t>(high >> 8u);
}

// Main 005D54F0, 71 bytes. The red byte is a separate original-home read.
__declspec(noinline) void __fastcall write_bitmap_rgb565_005d54f0(void* bitmap, void*, std::uint32_t, std::int32_t, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(bitmap);
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress());
    const Word color = home[1];
    const Word red = *reinterpret_cast<const volatile std::uint8_t*>(reinterpret_cast<const volatile std::uint8_t*>(home) + 6u);
    const Word x = home[2];
    const Word stride = *reinterpret_cast<const volatile Word*>(self + 12u);
    const Word y = home[3];
    const Word buffer = *reinterpret_cast<const volatile Word*>(self + 16u);
    const Word packed = ((red & 0xf8u) << 8u) | ((color >> 5u) & 0x7e0u) | ((color >> 3u) & 0x1fu);
    *reinterpret_cast<volatile std::uint16_t*>(stride * y + x * 2u + buffer) = static_cast<std::uint16_t>(packed);
}

// Main 005D5540, 85 bytes. Read the high color word before the complete color word.
__declspec(noinline) void __fastcall write_bitmap_argb1555_005d5540(void* bitmap, void*, std::uint32_t, std::int32_t, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(bitmap);
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress());
    const Word high = *reinterpret_cast<const volatile std::uint16_t*>(reinterpret_cast<const volatile std::uint8_t*>(home) + 6u);
    const Word color = home[1];
    const Word x = home[2];
    const Word stride = *reinterpret_cast<const volatile Word*>(self + 12u);
    const Word y = home[3];
    const Word buffer = *reinterpret_cast<const volatile Word*>(self + 16u);
    const Word packed = (high & 0x8000u) | ((high & 0xf8u) << 7u) | ((color >> 6u) & 0x3e0u) | ((color >> 3u) & 0x1fu);
    *reinterpret_cast<volatile std::uint16_t*>(stride * y + x * 2u + buffer) = static_cast<std::uint16_t>(packed);
}

// Main 005D55A0, 82 bytes. Preserve the two distinct original color reads.
__declspec(noinline) void __fastcall write_bitmap_argb4444_005d55a0(void* bitmap, void*, std::uint32_t, std::int32_t, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(bitmap);
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress());
    const Word high = *reinterpret_cast<const volatile std::uint16_t*>(reinterpret_cast<const volatile std::uint8_t*>(home) + 6u);
    const Word color = home[1];
    const Word x = home[2];
    const Word stride = *reinterpret_cast<const volatile Word*>(self + 12u);
    const Word y = home[3];
    const Word buffer = *reinterpret_cast<const volatile Word*>(self + 16u);
    const Word packed = (high & 0xf000u) | ((high & 0xf0u) << 4u) | ((color >> 8u) & 0xf0u) | ((color >> 4u) & 0xfu);
    *reinterpret_cast<volatile std::uint16_t*>(stride * y + x * 2u + buffer) = static_cast<std::uint16_t>(packed);
}

// Main 005D5600, 27 bytes. Stride and buffer precede both coordinate reads.
__declspec(noinline) void __fastcall write_bitmap_alpha_005d5600(void* bitmap, void*, std::uint32_t, std::int32_t, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(bitmap);
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress());
    const Word stride = *reinterpret_cast<const volatile Word*>(self + 12u);
    const Word buffer = *reinterpret_cast<const volatile Word*>(self + 16u);
    const Word y = home[3];
    const Word x = home[2];
    const auto alpha = *reinterpret_cast<const volatile std::uint8_t*>(reinterpret_cast<const volatile std::uint8_t*>(home) + 7u);
    *reinterpret_cast<volatile std::uint8_t*>(stride * y + x + buffer) = alpha;
}

// Main 005D74E0, 27 bytes. The intensity is the original color's third byte.
__declspec(noinline) void __fastcall write_bitmap_intensity_005d74e0(void* bitmap, void*, std::uint32_t, std::int32_t, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(bitmap);
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress());
    const Word stride = *reinterpret_cast<const volatile Word*>(self + 12u);
    const Word buffer = *reinterpret_cast<const volatile Word*>(self + 16u);
    const Word y = home[3];
    const Word x = home[2];
    const auto intensity = *reinterpret_cast<const volatile std::uint8_t*>(reinterpret_cast<const volatile std::uint8_t*>(home) + 6u);
    *reinterpret_cast<volatile std::uint8_t*>(stride * y + x + buffer) = intensity;
}

// Main 005D7500, 501 bytes. Only valid formats copy the four-byte private color.
__declspec(noinline) void __fastcall write_bitmap_color_005d7500(void* bitmap, void*, std::uint32_t, std::int32_t, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(bitmap);
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress());
    const Word format = *reinterpret_cast<const volatile Word*>(self);
    if (format - 3u > 6u) return;
    std::uint8_t color[4];
    reinterpret_cast<BitmapColorView*>(color)->copy_bitmap_color_00446e70(const_cast<const Word*>(home + 1));
    if (format == 6u || format == 7u) {
        const Word stride = *reinterpret_cast<const volatile Word*>(self + 12u);
        const Word x = home[2];
        const Word y = home[3];
        const Word buffer = *reinterpret_cast<const volatile Word*>(self + 16u);
        const Word pixel = stride * y + x * (format == 6u ? 3u : 4u) + buffer;
        if (format == 6u) {
            *reinterpret_cast<volatile std::uint8_t*>(pixel) = color[2];
            *reinterpret_cast<volatile std::uint8_t*>(pixel + 1u) = color[1];
            *reinterpret_cast<volatile std::uint8_t*>(pixel + 2u) = color[0];
        } else {
            *reinterpret_cast<volatile std::uint8_t*>(pixel) = color[0];
            *reinterpret_cast<volatile std::uint8_t*>(pixel + 1u) = color[1];
            *reinterpret_cast<volatile std::uint8_t*>(pixel + 2u) = color[2];
            *reinterpret_cast<volatile std::uint8_t*>(pixel + 3u) = color[3];
        }
    } else if (format >= 8u) {
        const Word stride = *reinterpret_cast<const volatile Word*>(self + 12u);
        const Word buffer = *reinterpret_cast<const volatile Word*>(self + 16u);
        const Word y = home[3];
        const Word x = home[2];
        *reinterpret_cast<volatile std::uint8_t*>(stride * y + x + buffer) = color[format == 8u ? 2u : 3u];
    } else {
        Word packed;
        if (format == 3u) packed = ((Word(color[2]) & 0xf8u) << 8u) | ((Word(color[1]) & 0xfcu) << 3u) | (Word(color[0]) >> 3u);
        else if (format == 4u) packed = ((Word(color[3]) & 0x80u) << 8u) | ((Word(color[2]) & 0xf8u) << 7u) | ((Word(color[1]) & 0xf8u) << 2u) | (Word(color[0]) >> 3u);
        else packed = ((Word(color[3]) & 0xf0u) << 8u) | ((Word(color[2]) & 0xf0u) << 4u) | (Word(color[1]) & 0xf0u) | (Word(color[0]) >> 4u);
        const Word stride = *reinterpret_cast<const volatile Word*>(self + 12u);
        const Word y = home[3];
        const Word x = home[2];
        const Word buffer = *reinterpret_cast<const volatile Word*>(self + 16u);
        *reinterpret_cast<volatile std::uint16_t*>(stride * y + x * 2u + buffer) = static_cast<std::uint16_t>(packed);
    }
}

// Main 005D7720, 41 bytes. Read the low color word again after the red-byte store.
__declspec(noinline) void __fastcall write_bitmap_rgb_005d7720(void* bitmap, void*, std::uint32_t, std::int32_t, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(bitmap);
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress());
    const Word stride = *reinterpret_cast<const volatile Word*>(self + 12u);
    const Word x = home[2];
    const Word y = home[3];
    const Word buffer = *reinterpret_cast<const volatile Word*>(self + 16u);
    const auto red = *reinterpret_cast<const volatile std::uint8_t*>(reinterpret_cast<const volatile std::uint8_t*>(home) + 6u);
    const Word pixel = stride * y + x * 3u + buffer;
    *reinterpret_cast<volatile std::uint8_t*>(pixel) = red;
    const Word color = home[1];
    *reinterpret_cast<volatile std::uint8_t*>(pixel + 1u) = static_cast<std::uint8_t>(color >> 8u);
    *reinterpret_cast<volatile std::uint8_t*>(pixel + 2u) = static_cast<std::uint8_t>(color);
}

}
