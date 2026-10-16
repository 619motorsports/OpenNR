#include "layout_multiline.h"
#include "bff_metrics.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FCDE0..005FCE50.
__declspec(noinline) std::uint16_t* __fastcall split_multiline_text_005fcde0(void* sprite, void*, std::uint16_t* text, std::uint16_t*, std::int32_t) {
    struct Capture { BffResource* font; std::uint16_t* text; std::uint16_t* output; std::uint32_t count, candidate, cursor; std::int32_t width, limit; std::uint16_t value; }; volatile Capture saved;
    saved.font = field<BffResource*>(sprite, 0x6F);
    saved.text = text;
    saved.count = 1;
    saved.width = text_width_005fa4d0(saved.font, nullptr, saved.text, 1, 0);
    __asm {
        mov eax, dword ptr [ebp+10h]
        mov saved.limit, eax
    }
    while (saved.width <= saved.limit) {
        saved.count += 1u;
        saved.width = text_width_005fa4d0(saved.font, nullptr, saved.text, static_cast<std::int32_t>(saved.count), 0);
    }
    saved.candidate = reinterpret_cast<std::uint32_t>(saved.text) + saved.count * 2u - 2u;
    saved.cursor = saved.candidate;
    while (saved.cursor != reinterpret_cast<std::uint32_t>(saved.text)) {
        saved.value = *reinterpret_cast<const volatile std::uint16_t*>(saved.cursor);
        if (saved.value == 0x20 || saved.value == 9) break;
        saved.cursor -= 2u;
    }
    if (saved.cursor == reinterpret_cast<std::uint32_t>(saved.text)) saved.cursor = saved.candidate;
    __asm {
        mov edx, dword ptr [ebp+0Ch]
        mov saved.output, edx
    }
    saved.value = *reinterpret_cast<const volatile std::uint16_t*>(saved.cursor);
    *reinterpret_cast<volatile std::uint16_t*>(saved.output) = saved.value;
    *reinterpret_cast<volatile std::uint16_t*>(saved.cursor) = 0;
    return reinterpret_cast<std::uint16_t*>(saved.cursor);
}

// NR2003.exe 005FCE60..005FCE7D.
__declspec(noinline) std::uint16_t* __fastcall restore_multiline_break_005fce60(void*, void*, std::uint16_t*, std::uint32_t) {
    struct Capture { std::uint16_t* cursor; std::uint16_t value; }; volatile Capture saved;
    __asm {
        movzx ecx, word ptr [ebp+0Ch]
        mov saved.value, cx
        mov eax, dword ptr [ebp+8]
        mov saved.cursor, eax
    }
    *reinterpret_cast<volatile std::uint16_t*>(saved.cursor) = saved.value;
    if (saved.value == 0x20 || saved.value == 9) return reinterpret_cast<std::uint16_t*>(reinterpret_cast<std::uint32_t>(saved.cursor) + 2u);
    return saved.cursor;
}
}
