#include "layout_multiline_events.h"

namespace nr2003::menus {
using pump_detail::field;
namespace multiline_events_detail {
__declspec(noinline) std::uint32_t __fastcall acquire_focus_body(void* control, void*, std::uint32_t incoming, volatile std::uint32_t*) {
    struct Capture { void* parent; std::uint32_t result; }; volatile Capture saved;
    saved.result = (incoming & 0xFFFFFF00u) | field<std::uint8_t>(control, 0x8F);
    if (static_cast<std::uint8_t>(saved.result)) field<std::uint8_t>(control, 9) = 1;
    saved.parent = field<void*>(control, 4);
    if (!saved.parent) return saved.result;
    saved.result = (saved.result & 0xFFFFFF00u) | field<std::uint8_t>(saved.parent, 9);
    if (static_cast<std::uint8_t>(saved.result)) return saved.result;
    __asm {
        mov ecx, saved.parent
        mov eax, dword ptr [ecx]
        call dword ptr [eax+14h]
        mov saved.result, eax
    }
    return saved.result;
}

__declspec(noinline) std::uint32_t __fastcall release_focus_body(void* control, void*, std::uint32_t incoming, volatile std::uint32_t* packet) {
    struct Capture { void* parent; void* input; std::uint32_t result; }; volatile Capture saved;
    saved.parent = field<void*>(control, 4);
    field<std::uint8_t>(control, 9) = 0;
    if (!saved.parent) return incoming;
    saved.input = reinterpret_cast<void*>(packet[1]);
    saved.result = layout_parent_chain_contains_0060a410(saved.parent, nullptr, saved.input);
    if (!static_cast<std::uint8_t>(saved.result)) {
        __asm {
            mov ecx, saved.parent
            mov eax, dword ptr [ecx]
            push saved.input
            call dword ptr [eax+18h]
            mov saved.result, eax
        }
    }
    return saved.result;
}

__declspec(noinline) std::uint32_t __fastcall dispatch_focus_body(void* group, void*, std::uint32_t incoming, volatile std::uint32_t* packet) {
    struct Capture { std::uint32_t remaining, cursor, combined, argument, result; void* child; }; volatile Capture saved;
    saved.remaining = field<std::uint32_t>(group, 0x9B1);
    saved.combined = 0;
    saved.result = incoming;
    if (static_cast<std::int32_t>(saved.remaining) > 0) {
        saved.cursor = reinterpret_cast<std::uint32_t>(group) + 0x5B1u;
        do {
            saved.child = field<void*>(reinterpret_cast<void*>(saved.cursor), 0);
            saved.argument = packet[1];
            __asm {
                mov ecx, saved.child
                mov edx, saved.argument
                push edx
                mov eax, dword ptr [ecx]
                call dword ptr [eax+60h]
                mov saved.result, eax
            }
            saved.combined |= static_cast<std::uint8_t>(saved.result);
            saved.cursor += 4u;
            saved.remaining -= 1u;
        } while (saved.remaining);
    }
    return (saved.result & 0xFFFFFF00u) | saved.combined;
}
}

// NR2003.exe 00609CB0..00609CD1. Save EAX before compiler code.
__declspec(naked) std::uint32_t __fastcall acquire_layout_focus_00609cb0(void*, void*) {
    __asm {
        push eax
        lea eax, [esp+4]
        push eax
        push dword ptr [esp+4]
        call multiline_events_detail::acquire_focus_body
        add esp, 4
        ret
    }
}

// NR2003.exe 00609CE0..00609D09.
__declspec(naked) std::uint32_t __fastcall release_layout_focus_00609ce0(void*, void*, void*) {
    __asm {
        push eax
        lea eax, [esp+4]
        push eax
        push dword ptr [esp+4]
        call multiline_events_detail::release_focus_body
        add esp, 4
        ret 4
    }
}

// NR2003.exe 00609D10..00609D19.
__declspec(noinline) std::uint32_t __fastcall bind_layout_event_view_00609d10(void* control, void*, std::uint32_t view) {
    field<std::uint32_t>(control, 0xA) = view;
    return view;
}

// NR2003.exe 0060A390..0060A3BE.
__declspec(noinline) std::uint32_t __fastcall layout_group_views_bound_0060a390(void* group, void*) {
    struct Capture { std::uint32_t count, result, cursor; void* child; }; volatile Capture saved;
    saved.count = field<std::uint32_t>(group, 0x5AD);
    saved.result = 0;
    if (static_cast<std::int32_t>(saved.count) > 0) {
        saved.cursor = reinterpret_cast<std::uint32_t>(group) + 0x1ADu;
        do {
            saved.child = field<void*>(reinterpret_cast<void*>(saved.cursor), 0);
            if (!field<void*>(saved.child, 0xA)) return saved.result & 0xFFFFFF00u;
            saved.result += 1u;
            saved.cursor += 4u;
        } while (static_cast<std::int32_t>(saved.result) < static_cast<std::int32_t>(saved.count));
    }
    return (saved.result & 0xFFFFFF00u) | 1u;
}

// NR2003.exe 0060A3C0..0060A40E.
__declspec(noinline) std::uint32_t __fastcall append_layout_group_child_0060a3c0(void* group, void*, void* child) {
    struct Capture { void* group; void* child; std::uint32_t index, count, result; }; volatile Capture saved;
    saved.group = group;
    saved.child = child;
    saved.index = field<std::uint32_t>(saved.group, 0x5AD);
    field<void*>(saved.child, 4) = saved.group;
    field<void*>(saved.group, 0x1ADu + saved.index * 4u) = saved.child;
    saved.count = field<std::uint32_t>(saved.group, 0x5AD) + 1u;
    field<std::uint32_t>(saved.group, 0x5AD) = saved.count;
    __asm {
        mov ecx, saved.child
        mov edx, dword ptr [ecx]
        mov eax, saved.index
        call dword ptr [edx+5Ch]
        mov saved.result, eax
    }
    if (static_cast<std::uint8_t>(saved.result)) {
        saved.index = field<std::uint32_t>(saved.group, 0x9B1);
        field<void*>(saved.group, 0x5B1u + saved.index * 4u) = saved.child;
        saved.result = field<std::uint32_t>(saved.group, 0x9B1) + 1u;
        field<std::uint32_t>(saved.group, 0x9B1) = saved.result;
    }
    return saved.result;
}

// NR2003.exe 0060A410..0060A42C.
__declspec(noinline) std::uint32_t __fastcall layout_parent_chain_contains_0060a410(void* parent, void*, void* node) {
    auto cursor = reinterpret_cast<std::uint32_t>(node);
    if (!cursor) return 0;
    do {
        cursor = field<std::uint32_t>(reinterpret_cast<void*>(cursor), 4);
        if (cursor == reinterpret_cast<std::uint32_t>(parent)) return (cursor & 0xFFFFFF00u) | 1u;
    } while (cursor);
    return 0;
}

// NR2003.exe 0060A430..0060A43D.
__declspec(noinline) std::uint32_t __fastcall layout_group_has_focus_children_0060a430(void* group, void*) {
    return field<std::int32_t>(group, 0x9B1) > 0;
}

// NR2003.exe 0060A440..0060A470.
__declspec(naked) std::uint32_t __fastcall dispatch_layout_group_focus_0060a440(void*, void*, std::uint32_t) {
    __asm {
        push eax
        lea eax, [esp+4]
        push eax
        push dword ptr [esp+4]
        call multiline_events_detail::dispatch_focus_body
        add esp, 4
        ret 4
    }
}
}
