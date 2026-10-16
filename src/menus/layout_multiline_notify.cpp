#include "layout_multiline_interaction.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FD810..005FD82F.
__declspec(noinline) std::uint32_t __fastcall set_multiline_child_scroll_005fd810(void* control, void*, std::uint32_t row) {
    struct Capture { void* control; std::uint32_t row; }; volatile Capture saved;
    saved.control = control;
    saved.row = row;
    set_multiline_scroll_005fccf0(field<void*>(field<void*>(saved.control, 0x1B2), 0), nullptr, saved.row);
    return notify_multiline_scroll_005fd8e0(saved.control, nullptr);
}

// NR2003.exe 005FD830..005FD870.
__declspec(noinline) std::uint32_t __fastcall offset_multiline_child_scroll_005fd830(void* control, void*, std::uint32_t offset) {
    struct Capture { void* control; std::uint32_t offset; }; volatile Capture saved;
    saved.offset = offset;
    saved.control = control;
    if (static_cast<std::int32_t>(saved.offset) < 0) scroll_multiline_backward_005fcd30(field<void*>(field<void*>(saved.control, 0x1B2), 0), nullptr, 0u - saved.offset);
    else if (static_cast<std::int32_t>(saved.offset) > 0) scroll_multiline_forward_005fcd90(field<void*>(field<void*>(saved.control, 0x1B2), 0), nullptr, saved.offset);
    return notify_multiline_scroll_005fd8e0(saved.control, nullptr);
}

// NR2003.exe 005FD890..005FD89C.
__declspec(noinline) std::uint32_t __fastcall multiline_child_selection_005fd890(void* control, void*) {
    return multiline_scroll_row_005fccd0(field<void*>(field<void*>(control, 0x1B2), 0), nullptr);
}

// NR2003.exe 005FD8A0..005FD8BE.
__declspec(noinline) std::uint32_t* __fastcall multiline_scroll_range_005fd8a0(void* control, void*, std::uint32_t* output) {
    struct Capture { void* child; std::uint32_t* output; std::uint32_t result; }; volatile Capture saved;
    auto slot = field<void*>(control, 0x1B2);
    saved.output = output;
    saved.child = field<void*>(slot, 0);
    field<std::uint32_t>(saved.output, 0) = 0;
    saved.result = multiline_max_scroll_005fcce0(saved.child, nullptr);
    field<std::uint32_t>(saved.output, 4) = saved.result;
    return saved.output;
}

// NR2003.exe 005FD8C0..005FD8DC. Only AL changes after the count query.
__declspec(noinline) std::uint32_t __fastcall compare_multiline_row_005fd8c0(void* control, void*, std::uint32_t) {
    struct Capture { std::uint32_t count, row; }; volatile Capture saved;
    saved.count = multiline_row_count_005fccc0(field<void*>(field<void*>(control, 0x1B2), 0), nullptr);
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.row, eax
    }
    return (saved.count & 0xFFFFFF00u) | static_cast<std::uint32_t>(static_cast<std::int32_t>(saved.row) < static_cast<std::int32_t>(saved.count));
}

// NR2003.exe 005FD8E0..005FD920.
__declspec(noinline) std::uint32_t __fastcall notify_multiline_scroll_005fd8e0(void* control, void*) {
    struct Capture { void* control; void* returned; std::uint32_t result, first, last; }; volatile Capture saved;
    std::uint32_t range[2];
    saved.control = control;
    saved.result = field<std::uint32_t>(saved.control, 0xA);
    if (!saved.result) return saved.result;
    __asm {
        mov ecx, saved.control
        mov eax, dword ptr [ecx]
        lea edx, range
        push edx
        call dword ptr [eax+84h]
        mov saved.returned, eax
    }
    saved.last = field<std::uint32_t>(saved.returned, 4);
    saved.first = field<std::uint32_t>(saved.returned, 0);
    notify_multiline_range_005fdc20(saved.control, nullptr, saved.first, saved.last);
    __asm {
        mov ecx, saved.control
        mov edx, dword ptr [ecx]
        call dword ptr [edx+80h]
        mov saved.result, eax
    }
    return notify_multiline_selection_005fdc00(saved.control, nullptr, saved.result);
}

// NR2003.exe 005FDA00..005FDA0D.
__declspec(noinline) std::uint32_t __fastcall multiline_state_005fda00(void* control, void*) {
    return field<std::uint8_t>(control, 0x90) == 0;
}

// NR2003.exe 005FDC00..005FDC19.
__declspec(noinline) std::uint32_t __fastcall notify_multiline_selection_005fdc00(void* control, void*, std::uint32_t) {
    struct Capture { void* control; void* parent; std::uint32_t row; }; volatile Capture saved;
    saved.control = control;
    saved.parent = field<void*>(saved.control, 0x1AE);
    if (!saved.parent) return reinterpret_cast<std::uint32_t>(saved.control);
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.row, eax
    }
    return propagate_multiline_selection_005fde70(saved.parent, nullptr, saved.control, saved.row);
}

// NR2003.exe 005FDC20..005FDC43.
__declspec(noinline) std::uint32_t __fastcall notify_multiline_range_005fdc20(void* control, void*, std::uint32_t, std::uint32_t) {
    struct Capture { void* control; void* parent; std::uint32_t result; }; volatile Capture saved;
    saved.control = control;
    saved.parent = field<void*>(saved.control, 0x1AE);
    if (!saved.parent) return 0;
    __asm {
        mov eax, saved.parent
        mov edx, dword ptr [eax]
        push dword ptr [ebp+0Ch]
        push dword ptr [ebp+8]
        push saved.control
        mov ecx, eax
        call dword ptr [edx+90h]
        mov saved.result, eax
    }
    return saved.result;
}

// NR2003.exe 005FDE70..005FDEF1.
__declspec(noinline) std::uint32_t __fastcall propagate_multiline_selection_005fde70(void* control, void*, void*, std::uint32_t row) {
    struct Capture { void* control; void* child; void* sender; std::uint32_t result, row, remaining, cursor, value; }; volatile Capture saved;
    saved.row = row;
    saved.control = control;
    __asm {
        mov ecx, saved.control
        mov eax, dword ptr [ecx]
        push saved.row
        call dword ptr [eax+8Ch]
        mov saved.result, eax
    }
    if (!static_cast<std::uint8_t>(saved.result)) return saved.result;
    saved.remaining = field<std::uint32_t>(saved.control, 0x5AD);
    field<std::uint32_t>(saved.control, 0x9C1) = saved.row;
    if (static_cast<std::int32_t>(saved.remaining) > 0) {
        saved.cursor = reinterpret_cast<std::uint32_t>(saved.control) + 0x1ADu;
        do {
            saved.value = field<std::uint32_t>(reinterpret_cast<void*>(saved.cursor), 0);
            __asm {
                mov eax, dword ptr [ebp+8]
                mov saved.sender, eax
            }
            if (saved.value != reinterpret_cast<std::uint32_t>(saved.sender)) {
                saved.child = multiline_child_005fdc90(reinterpret_cast<void*>(saved.value));
                if (saved.child) {
                    __asm {
                        mov ecx, saved.child
                        mov edx, dword ptr [ecx]
                        push saved.row
                        call dword ptr [edx+74h]
                    }
                }
            }
            saved.cursor += 4u;
            saved.remaining -= 1u;
        } while (saved.remaining);
    }
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.sender, eax
    }
    if (saved.sender) {
        __asm {
            mov ecx, saved.control
            mov eax, dword ptr [ecx]
            call dword ptr [eax+88h]
        }
    }
    saved.value = field<std::uint32_t>(saved.control, 0x9C1);
    saved.child = field<void*>(saved.control, 0xA);
    __asm {
        push saved.value
        push 0AAA2000h
        mov ecx, saved.child
        mov edx, dword ptr [ecx]
        push saved.control
        call dword ptr [edx+40h]
        mov saved.result, eax
    }
    return saved.result;
}
}
