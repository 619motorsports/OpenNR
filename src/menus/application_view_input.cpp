#include "application_view_session.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 00619A30..00619A53. The rectangle is passed as four native words.
__declspec(noinline) void __fastcall set_foreground_rectangle_00619a30(void* input, void*,
    std::uint32_t left, std::uint32_t top, std::uint32_t right, std::uint32_t bottom) {
    set_input_rectangle_005d10b0(input, nullptr, left, top, right - left + 1u, bottom - top + 1u);
}

// NR2003.exe 005D10B0..005D10F3.
__declspec(noinline) void __fastcall set_input_rectangle_005d10b0(void* input, void*,
    std::uint32_t left, std::uint32_t top, std::uint32_t width, std::uint32_t height) {
    if (static_cast<std::int32_t>(width) >= 0) {
        field<std::uint32_t>(input, 0x14) = left;
        field<std::uint32_t>(input, 0x1C) = left + width - 1u;
    } else {
        field<std::uint32_t>(input, 0x1C) = left;
        field<std::uint32_t>(input, 0x14) = left + width;
    }
    if (static_cast<std::int32_t>(height) >= 0) {
        field<std::uint32_t>(input, 0x18) = top;
        field<std::uint32_t>(input, 0x20) = top + height - 1u;
    } else {
        field<std::uint32_t>(input, 0x20) = top;
        field<std::uint32_t>(input, 0x18) = top + height;
    }
}
}
