#include "layout_column_byte_text.h"
#include "layout_column_cells.h"
#include "bff_metrics.h"
#include <intrin.h>

namespace nr2003::menus {
#pragma runtime_checks("", off)
// Main 00608EA0..00608EF7. The native temporary has 4096 bytes.
__declspec(noinline) __declspec(safebuffers) std::uint32_t __fastcall set_column_byte_text_default_00608ea0(
    void* control, void*, std::int32_t, std::int32_t, const std::uint8_t*) {
    using Word = std::uint32_t;
    auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word input = homes[2];
    std::uint16_t text[2048];
    *static_cast<volatile std::uint16_t*>(text) = 0;
    if (input && *reinterpret_cast<const volatile std::uint8_t*>(input)) {
        widen_font_bytes_005faa60(text, reinterpret_cast<const std::uint8_t*>(input));
    }
    const Word column = homes[1];
    const Word row = homes[0];
    return set_column_cell_default_00608e50(control, nullptr,
        static_cast<std::int32_t>(row), static_cast<std::int32_t>(column), text);
}
// Main 00608F00..00608F5F. Read style, column, and row after widening.
__declspec(noinline) __declspec(safebuffers) std::uint32_t __fastcall set_column_byte_text_00608f00(
    void* control, void*, std::int32_t, std::int32_t, const std::uint8_t*, std::int32_t) {
    using Word = std::uint32_t;
    auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word input = homes[2];
    std::uint16_t text[2048];
    *static_cast<volatile std::uint16_t*>(text) = 0;
    if (input && *reinterpret_cast<const volatile std::uint8_t*>(input)) {
        widen_font_bytes_005faa60(text, reinterpret_cast<const std::uint8_t*>(input));
    }
    const Word style = homes[3];
    const Word column = homes[1];
    const Word row = homes[0];
    return set_column_cell_00608e80(control, nullptr,
        static_cast<std::int32_t>(row), static_cast<std::int32_t>(column), text,
        static_cast<std::int32_t>(style));
}
#pragma runtime_checks("", restore)
}
