#include "layout_multiline.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FDC50..005FDC70. Only AL changes after the wrapped subtraction.
__declspec(noinline) std::uint32_t __cdecl multiline_kind_005fdc50(std::uint32_t kind) {
    auto raw = (kind - 8u) & 0xFFFFFF00u;
    switch (kind) {
    case 8: case 12: case 13: case 16: case 19: case 26: return raw | 1u;
    default: return raw;
    }
}

// NR2003.exe 005FDC90..005FDCAC.
__declspec(noinline) void* __cdecl multiline_child_005fdc90(void* child) {
    struct Capture { void* child; std::uint32_t kind; }; volatile Capture saved;
    saved.child = child;
    saved.kind = layout_control_kind_00609e80(saved.child, nullptr);
    return static_cast<std::uint8_t>(multiline_kind_005fdc50(saved.kind)) ? saved.child : nullptr;
}

// NR2003.exe 005FDD50..005FDDB4.
__declspec(noinline) std::uint32_t __fastcall select_multiline_row_005fdd50(void* control, void*, std::uint32_t row) {
    struct Capture { void* control; void* child; std::uint32_t row, result, remaining, cursor; }; volatile Capture saved;
    saved.row = row;
    saved.control = control;
    __asm {
        push saved.row
        mov ecx, saved.control
        mov eax, dword ptr [ecx]
        call dword ptr [eax+8Ch]
        mov saved.result, eax
    }
    if (!static_cast<std::uint8_t>(saved.result) || field<std::uint32_t>(saved.control, 0x9C1) == saved.row) return saved.result;
    saved.remaining = field<std::uint32_t>(saved.control, 0x5AD);
    field<std::uint32_t>(saved.control, 0x9C1) = saved.row;
    if (static_cast<std::int32_t>(saved.remaining) > 0) {
        saved.cursor = reinterpret_cast<std::uint32_t>(saved.control) + 0x1ADu;
        do {
            saved.child = multiline_child_005fdc90(*reinterpret_cast<void* volatile*>(saved.cursor));
            if (saved.child) {
                __asm {
                    mov ecx, saved.child
                    mov edx, dword ptr [ecx]
                    push saved.row
                    call dword ptr [edx+74h]
                }
            }
            saved.cursor += 4u;
            saved.remaining -= 1u;
        } while (saved.remaining);
    }
    __asm {
        mov ecx, saved.control
        mov eax, dword ptr [ecx]
        call dword ptr [eax+88h]
        mov saved.result, eax
    }
    return saved.result;
}

// NR2003.exe 005FCF60..005FCFEC.
__declspec(noinline) std::uint32_t __fastcall set_layout_text_005fcf60(void* control, void*, const std::uint16_t*) {
    struct Capture { void* control; void* child; void* slot; void* coordinates; std::uint16_t* text; std::uint32_t result, difference, selected, x, y; bool at_end; }; volatile Capture saved;
    std::uint32_t origin[2];
    saved.control = control;
    saved.slot = field<void*>(saved.control, 0x1B2);
    saved.child = field<void*>(saved.slot, 0);
    if (!saved.child) return reinterpret_cast<std::uint32_t>(saved.slot);
    saved.result = multiline_row_count_005fccc0(saved.child, nullptr);
    saved.difference = saved.result - field<std::uint32_t>(saved.child, 0x6B);
    saved.selected = multiline_scroll_row_005fccd0(saved.child, nullptr);
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.text, eax
    }
    saved.at_end = saved.selected == saved.difference;
    append_multiline_text_005fd1f0(saved.child, nullptr, saved.text);
    saved.child = field<void*>(saved.control, 0x1AE);
    if (!saved.child) return 0;
    __asm {
        mov ecx, saved.control
        mov edx, dword ptr [ecx]
        lea eax, origin
        push eax
        call dword ptr [edx+84h]
        mov saved.coordinates, eax
    }
    saved.child = field<void*>(saved.control, 0x1AE);
    saved.y = field<std::uint32_t>(saved.coordinates, 4);
    saved.x = field<std::uint32_t>(saved.coordinates, 0);
    __asm {
        push saved.y
        mov ecx, saved.child
        mov edx, dword ptr [ecx]
        push saved.x
        push 0
        call dword ptr [edx+90h]
        mov saved.result, eax
    }
    if (saved.at_end) {
        saved.slot = field<void*>(saved.control, 0x1B2);
        saved.slot = field<void*>(saved.slot, 0);
        saved.result = multiline_row_count_005fccc0(saved.slot, nullptr);
        saved.difference = saved.result - field<std::uint32_t>(saved.slot, 0x6B);
        saved.result = select_multiline_row_005fdd50(saved.child, nullptr, saved.difference);
    }
    return saved.result;
}
}
