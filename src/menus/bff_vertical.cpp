#include "bff_vertical.h"

#include <cstring>
#include <intrin.h>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// Main 005FA810, 95 bytes. Keep raw metric words and the full character carrier.
__declspec(noinline) std::int32_t __fastcall text_metric_0c_005fa810(BffResource* font, void*, const std::uint16_t*) {
    using Word = std::uint32_t;
    const Word text = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    if (!text || !*reinterpret_cast<const volatile std::uint16_t*>(text))
        return *reinterpret_cast<const volatile std::int32_t*>(reinterpret_cast<const std::uint8_t*>(font) + 12);
    Word cursor = text;
    Word carrier = (text & 0xFFFF0000u) | *reinterpret_cast<const volatile std::uint16_t*>(cursor);
    Word maximum = 0xFFFF8000u;
    while (static_cast<std::uint16_t>(carrier) != 0) {
        BffGlyph glyph;
        copy_bff_glyph_005fa1a0(font, nullptr, &glyph, carrier);
        const Word metric = *reinterpret_cast<const volatile Word*>(reinterpret_cast<const std::uint8_t*>(&glyph) + 12);
        if (static_cast<std::int16_t>(metric) > static_cast<std::int16_t>(maximum)) maximum = metric;
        carrier = (metric & 0xFFFF0000u) | *reinterpret_cast<const volatile std::uint16_t*>(cursor + 2u);
        cursor += 2u;
    }
    return static_cast<std::int16_t>(maximum);
}

std::int32_t __fastcall byte_text_metric_0c_005fa870(BffResource* font, void*, const char* text) {
    std::uint16_t wide[4096];
    if (text == nullptr) {
        std::int32_t metric;
        std::memcpy(&metric, font->unknown_0c, sizeof(metric));
        return metric;
    }
    widen_font_bytes_005faa60(wide, reinterpret_cast<const std::uint8_t*>(text));
    return text_metric_0c_005fa810(font, nullptr, wide);
}

// Main 005FA8C0, 95 bytes. Keep raw metric words and the full character carrier.
__declspec(noinline) std::int32_t __fastcall text_metric_0e_005fa8c0(BffResource* font, void*, const std::uint16_t*) {
    using Word = std::uint32_t;
    const Word text = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    if (!text || !*reinterpret_cast<const volatile std::uint16_t*>(text))
        return *reinterpret_cast<const volatile std::int32_t*>(reinterpret_cast<const std::uint8_t*>(font) + 16);
    Word cursor = text;
    Word carrier = (text & 0xFFFF0000u) | *reinterpret_cast<const volatile std::uint16_t*>(cursor);
    Word maximum = 0xFFFF8000u;
    while (static_cast<std::uint16_t>(carrier) != 0) {
        BffGlyph glyph;
        copy_bff_glyph_005fa1a0(font, nullptr, &glyph, carrier);
        const Word metric = *reinterpret_cast<const volatile Word*>(reinterpret_cast<const std::uint8_t*>(&glyph) + 14);
        if (static_cast<std::int16_t>(metric) > static_cast<std::int16_t>(maximum)) maximum = metric;
        carrier = (metric & 0xFFFF0000u) | *reinterpret_cast<const volatile std::uint16_t*>(cursor + 2u);
        cursor += 2u;
    }
    return static_cast<std::int16_t>(maximum);
}

std::int32_t __fastcall byte_text_metric_0e_005fa920(BffResource* font, void*, const char* text) {
    std::uint16_t wide[4096];
    if (text == nullptr) {
        std::int32_t metric;
        std::memcpy(&metric, font->unknown_0c + 4, sizeof(metric));
        return metric;
    }
    widen_font_bytes_005faa60(wide, reinterpret_cast<const std::uint8_t*>(text));
    return text_metric_0e_005fa8c0(font, nullptr, wide);
}

}
