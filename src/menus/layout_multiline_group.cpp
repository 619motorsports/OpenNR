#include "layout_multiline_events.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FDDC0..005FDE60.
__declspec(noinline) std::uint32_t __fastcall bind_multiline_group_child_005fddc0(void* group, void*, void* child) {
    struct Capture { void* group; void* input; void* child; void* table; void* returned; std::uint32_t lower, upper, difference, result; }; volatile Capture saved;
    std::uint32_t range[2];
    saved.input = child;
    saved.group = group;
    saved.child = multiline_child_005fdc90(saved.input);
    if (!saved.child) return 0;
    append_layout_group_child_0060a3c0(saved.group, nullptr, saved.input);
    saved.upper = field<std::uint32_t>(saved.group, 0x9BD);
    saved.lower = field<std::uint32_t>(saved.group, 0x9B9);
    saved.table = field<void*>(saved.child, 0);
    saved.difference = saved.upper - saved.lower;
    field<void*>(saved.child, 0x1AE) = saved.group;
    if (saved.difference) {
        saved.upper = field<std::uint32_t>(saved.group, 0x9BD);
        __asm {
            mov eax, saved.upper
            push eax
            push saved.lower
            mov ecx, saved.child
            mov edx, saved.table
            call dword ptr [edx+7Ch]
            mov saved.result, eax
        }
        return (saved.result & 0xFFFFFF00u) | 1u;
    }
    __asm {
        lea eax, range
        push eax
        mov ecx, saved.child
        mov edx, saved.table
        call dword ptr [edx+84h]
        mov saved.returned, eax
    }
    saved.upper = field<std::uint32_t>(saved.returned, 4);
    saved.lower = field<std::uint32_t>(saved.returned, 0);
    saved.difference = saved.upper - saved.lower;
    if (static_cast<std::int32_t>(saved.difference) > 0) {
        __asm {
            mov ecx, saved.child
            mov edx, dword ptr [ecx]
            lea eax, range
            push eax
            call dword ptr [edx+84h]
            mov saved.returned, eax
        }
        saved.lower = field<std::uint32_t>(saved.returned, 0);
        field<std::uint32_t>(saved.group, 0x9B9) = saved.lower;
        saved.upper = field<std::uint32_t>(saved.returned, 4);
        field<std::uint32_t>(saved.group, 0x9BD) = saved.upper;
    }
    return (reinterpret_cast<std::uint32_t>(saved.returned) & 0xFFFFFF00u) | 1u;
}

// NR2003.exe 005FDF00..005FDF66.
__declspec(noinline) std::uint32_t __fastcall propagate_multiline_range_005fdf00(void* group, void*, void*, std::uint32_t, std::uint32_t) {
    struct Capture { void* group; volatile std::uint32_t* packet; void* child; std::uint32_t lower, upper, remaining, cursor, result; }; volatile Capture saved;
    __asm {
        lea eax, [ebp+8]
        mov saved.packet, eax
    }
    saved.upper = saved.packet[2];
    saved.lower = saved.packet[1];
    saved.group = group;
    field<std::uint32_t>(saved.group, 0x9BD) = saved.upper;
    saved.result = field<std::uint32_t>(saved.group, 0x5AD);
    saved.remaining = saved.result;
    field<std::uint32_t>(saved.group, 0x9B9) = saved.lower;
    if (static_cast<std::int32_t>(saved.remaining) > 0) {
        saved.cursor = reinterpret_cast<std::uint32_t>(saved.group) + 0x1ADu;
        do {
            saved.result = field<std::uint32_t>(reinterpret_cast<void*>(saved.cursor), 0);
            if (saved.result != saved.packet[0]) {
                saved.child = multiline_child_005fdc90(reinterpret_cast<void*>(saved.result));
                saved.result = reinterpret_cast<std::uint32_t>(saved.child);
                if (saved.child) {
                    saved.upper = saved.packet[2];
                    __asm {
                        mov ecx, saved.upper
                        mov eax, saved.child
                        mov edx, dword ptr [eax]
                        push ecx
                        push saved.lower
                        mov ecx, eax
                        call dword ptr [edx+7Ch]
                        mov saved.result, eax
                    }
                }
            }
            saved.cursor += 4u;
            saved.remaining -= 1u;
        } while (saved.remaining);
    }
    __asm {
        mov ecx, saved.group
        mov edx, dword ptr [ecx]
        mov eax, saved.result
        call dword ptr [edx+88h]
        mov saved.result, eax
    }
    return saved.result;
}

// NR2003.exe 005FF950..005FF954. The native tail retains the public packet.
__declspec(naked) std::uint32_t __fastcall forward_multiline_group_selection_005ff950(void*, void*, std::uint32_t) {
    __asm { jmp select_multiline_row_005fdd50 }
}

// NR2003.exe 005FF960..005FF96E.
__declspec(noinline) std::uint32_t __fastcall read_multiline_group_selection_005ff960(void* group, void*, std::uint32_t*) {
    struct Capture { std::uint32_t result; std::uint32_t* output; }; volatile Capture saved;
    saved.result = field<std::uint32_t>(group, 0x9C1);
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.output, eax
    }
    field<std::uint32_t>(saved.output, 0) = saved.result;
    return saved.result;
}

// NR2003.exe 005FF970..005FF976.
__declspec(noinline) std::uint32_t __fastcall multiline_group_selection_005ff970(void* group, void*) {
    return field<std::uint32_t>(group, 0x9C1);
}

// NR2003.exe 005FF980..005FF9AC.
__declspec(noinline) std::uint32_t __fastcall clamp_multiline_group_selection_005ff980(void* group, void*) {
    struct Capture { std::uint32_t bound, selected; }; volatile Capture saved;
    saved.bound = field<std::uint32_t>(group, 0x9B9);
    saved.selected = field<std::uint32_t>(group, 0x9C1);
    if (static_cast<std::int32_t>(saved.selected) < static_cast<std::int32_t>(saved.bound)) field<std::uint32_t>(group, 0x9C1) = saved.bound;
    saved.bound = field<std::uint32_t>(group, 0x9BD);
    saved.selected = field<std::uint32_t>(group, 0x9C1);
    if (static_cast<std::int32_t>(saved.selected) > static_cast<std::int32_t>(saved.bound)) field<std::uint32_t>(group, 0x9C1) = saved.bound;
    return saved.bound;
}

// NR2003.exe 005FF9B0..005FF9D2.
__declspec(noinline) std::uint32_t __fastcall compare_multiline_group_selection_005ff9b0(void* group, void*, std::uint32_t row) {
    auto lower = field<std::uint32_t>(group, 0x9B9);
    if (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(lower)) return 0;
    return static_cast<std::int32_t>(row) <= static_cast<std::int32_t>(field<std::uint32_t>(group, 0x9BD));
}
}
