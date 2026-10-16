#include "application_view_session.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 00619A30..00619A53. The rectangle is passed as four native words.
__declspec(noinline) void __fastcall set_foreground_rectangle_00619a30(void* input, void*,
    std::uint32_t left, std::uint32_t top, std::uint32_t right, std::uint32_t bottom) {
    struct Capture { std::uint32_t height, top, width, left; void* input; };
    volatile Capture saved;
    saved.height = bottom - top + 1u;
    saved.top = top;
    saved.width = right - left + 1u;
    saved.left = left;
    saved.input = input;
    set_input_rectangle_005d10b0(saved.input, nullptr, saved.left, saved.top, saved.width, saved.height);
    // Keep the setter's fresh argument frame instead of a tail-call merge.
    __asm { nop }
}

// NR2003.exe 005D10B0..005D10F3.
__declspec(noinline) void __fastcall set_input_rectangle_005d10b0(void* input, void*,
    std::uint32_t left, std::uint32_t top, std::uint32_t width, std::uint32_t height) {
    struct Capture { std::uint32_t extent, origin; };
    volatile Capture saved;
    __asm {
        mov eax, dword ptr [ebp+10h]
        mov saved.extent, eax
        mov eax, dword ptr [ebp+8]
        mov saved.origin, eax
    }
    if (static_cast<std::int32_t>(saved.extent) >= 0) {
        auto right = saved.origin + saved.extent - 1u;
        field<std::uint32_t>(input, 0x14) = saved.origin;
        field<std::uint32_t>(input, 0x1C) = right;
    } else {
        auto right = saved.origin + saved.extent;
        field<std::uint32_t>(input, 0x1C) = saved.origin;
        field<std::uint32_t>(input, 0x14) = right;
    }
    __asm {
        mov eax, dword ptr [ebp+14h]
        mov saved.extent, eax
        mov eax, dword ptr [ebp+0Ch]
        mov saved.origin, eax
    }
    if (static_cast<std::int32_t>(saved.extent) >= 0) {
        field<std::uint32_t>(input, 0x18) = saved.origin;
        field<std::uint32_t>(input, 0x20) = saved.origin + saved.extent - 1u;
    } else {
        auto bottom = saved.origin + saved.extent;
        field<std::uint32_t>(input, 0x20) = saved.origin;
        field<std::uint32_t>(input, 0x18) = bottom;
    }
}
}
