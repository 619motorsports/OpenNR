#include "layout_multiline.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FCCA0..005FCCBF.
__declspec(noinline) std::uint32_t __fastcall normalize_multiline_scroll_005fcca0(void* sprite, void*) {
    struct Capture { void* sprite; std::uint32_t visible, count, result; }; volatile Capture saved;
    saved.sprite = sprite;
    saved.visible = field<std::uint32_t>(saved.sprite, 0x6B);
    saved.count = field<std::uint32_t>(saved.sprite, 0x67);
    if (static_cast<std::int32_t>(saved.count) > static_cast<std::int32_t>(saved.visible)) {
        saved.result = field<std::uint32_t>(saved.sprite, 0x63) - saved.visible;
        field<std::uint32_t>(saved.sprite, 0x5F) = saved.result;
        if (static_cast<std::int32_t>(saved.result) < 0) field<std::uint32_t>(saved.sprite, 0x5F) = 0;
    } else field<std::uint32_t>(saved.sprite, 0x5F) = 0;
    __asm {
        mov ecx, saved.sprite
        mov eax, dword ptr [ecx]
        call dword ptr [eax+8]
        mov saved.result, eax
    }
    return saved.result;
}

// NR2003.exe 005FCCC0..005FCCC3. The caller keeps its comparison in EDX.
__declspec(naked) std::uint32_t __fastcall multiline_row_count_005fccc0(void*, void*) {
    __asm {
        mov eax, dword ptr [ecx+67h]
        ret
    }
}

// NR2003.exe 005FCCD0..005FCCD3. Both native receiver and EDX stay live.
__declspec(naked) std::uint32_t __fastcall multiline_scroll_row_005fccd0(void*, void*) {
    __asm {
        mov eax, dword ptr [ecx+5Fh]
        ret
    }
}

// NR2003.exe 005FCEE0..005FCF56.
__declspec(noinline) std::uint32_t __fastcall clear_multiline_rows_005fcee0(void* sprite, void*) {
    struct Capture { void* sprite; void* node; std::uint32_t count, first, end, cursor, delta, value; }; volatile Capture saved;
    saved.sprite = sprite;
    saved.count = field<std::uint32_t>(saved.sprite, 0x47);
    field<std::uint32_t>(saved.sprite, 0x5B) = 0;
    field<std::uint32_t>(saved.sprite, 0x57) = 0;
    field<std::uint32_t>(saved.sprite, 0x67) = 0;
    field<std::uint32_t>(saved.sprite, 0x63) = 0;
    field<std::uint32_t>(saved.sprite, 0x5F) = 0;
    while (static_cast<std::int32_t>(saved.count) > 0) {
        saved.first = field<std::uint32_t>(saved.sprite, 0x53);
        saved.node = *reinterpret_cast<void* volatile*>(saved.first);
        if (saved.node) {
            auto text = field<void*>(saved.node, 0);
            if (text) mem_free_005cfccc(text);
            mem_free_005cfccc(saved.node);
        }
        saved.count = field<std::uint32_t>(saved.sprite, 0x47);
        if (saved.count) {
            saved.end = field<std::uint32_t>(saved.sprite, 0x53) + saved.count * 4u;
            saved.cursor = saved.first + 4u;
            if (saved.cursor != saved.end) {
                saved.delta = saved.first - saved.cursor;
                do {
                    saved.value = *reinterpret_cast<volatile std::uint32_t*>(saved.cursor);
                    *reinterpret_cast<volatile std::uint32_t*>(saved.delta + saved.cursor) = saved.value;
                    saved.cursor += 4u;
                } while (saved.cursor != saved.end);
            }
            field<std::uint32_t>(saved.sprite, 0x47) = saved.count - 1u;
        }
        saved.count = field<std::uint32_t>(saved.sprite, 0x47);
    }
    return normalize_multiline_scroll_005fcca0(saved.sprite, nullptr);
}
}
