#include "../platform/ptr32.h"
#include "layout_multiline.h"
#include "bff_metrics.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FCDE0..005FCE50.
__declspec(noinline) std::uint16_t* __fastcall split_multiline_text_005fcde0(void* sprite, void*, std::uint16_t* text, std::uint16_t* output, std::int32_t limit) {
    auto* font = field<BffResource*>(sprite, 0x6F);
    std::uint32_t count = 1;
    std::int32_t width = text_width_005fa4d0(font, nullptr, text, 1, 0);
    while (width <= limit) {
        count += 1u;
        width = text_width_005fa4d0(font, nullptr, text, static_cast<std::int32_t>(count), 0);
    }
    const auto candidate = nr::platform::ptr_to_u32(text) + count * 2u - 2u;
    auto cursor = candidate;
    while (cursor != nr::platform::ptr_to_u32(text)) {
        const auto value = *reinterpret_cast<const volatile std::uint16_t*>(cursor);
        if (value == 0x20 || value == 9) break;
        cursor -= 2u;
    }
    if (cursor == nr::platform::ptr_to_u32(text)) cursor = candidate;
    const auto value = *reinterpret_cast<const volatile std::uint16_t*>(cursor);
    *reinterpret_cast<volatile std::uint16_t*>(output) = value;
    *reinterpret_cast<volatile std::uint16_t*>(cursor) = 0;
    return reinterpret_cast<std::uint16_t*>(cursor);
}

// NR2003.exe 005FCE60..005FCE7D.
__declspec(noinline) std::uint16_t* __fastcall restore_multiline_break_005fce60(void*, void*, std::uint16_t* cursor, std::uint32_t raw_value) {
    const auto value = static_cast<std::uint16_t>(raw_value);
    *reinterpret_cast<volatile std::uint16_t*>(cursor) = value;
    if (value == 0x20 || value == 9) return reinterpret_cast<std::uint16_t*>(nr::platform::ptr_to_u32(cursor) + 2u);
    return cursor;
}
}
