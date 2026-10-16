#include "layout_multiline_events.h"

namespace nr2003::menus {
using pump_detail::field;
namespace multiline_events_detail {
__declspec(noinline) std::uint32_t __fastcall clear_control_state_body(void* control, void*, std::uint32_t incoming, volatile std::uint32_t*) {
    struct Capture { void* child; std::uint32_t result; }; volatile Capture saved;
    saved.result = (incoming & 0xFFFFFF00u) | field<std::uint8_t>(control, 0x90);
    if (!static_cast<std::uint8_t>(saved.result)) return saved.result;
    field<std::uint8_t>(control, 0x90) = 0;
    saved.child = field<void*>(control, 0x12);
    if (!saved.child) return saved.result;
    __asm {
        mov ecx, saved.child
        mov eax, dword ptr [ecx]
        call dword ptr [eax+14h]
        mov saved.result, eax
    }
    return saved.result;
}

__declspec(noinline) std::uint32_t __fastcall set_control_state_body(void* control, void*, std::uint32_t incoming, volatile std::uint32_t*) {
    struct Capture { void* child; std::uint32_t result; }; volatile Capture saved;
    saved.result = (incoming & 0xFFFFFF00u) | field<std::uint8_t>(control, 0x90);
    if (static_cast<std::uint8_t>(saved.result)) return saved.result;
    field<std::uint8_t>(control, 0x90) = 1;
    saved.child = field<void*>(control, 0x12);
    if (!saved.child) return saved.result;
    __asm {
        mov ecx, saved.child
        mov eax, dword ptr [ecx]
        call dword ptr [eax+18h]
        mov saved.result, eax
    }
    return saved.result;
}

__declspec(noinline) std::uint32_t __fastcall clear_group_state_body(void* group, void*, std::uint32_t incoming, volatile std::uint32_t*) {
    struct Capture { void* group; void* child; std::uint32_t result, remaining, cursor; }; volatile Capture saved;
    saved.group = group;
    saved.result = incoming;
    __asm {
        mov ecx, saved.group
        mov eax, saved.result
        call clear_layout_control_state_00609e20
        mov saved.result, eax
    }
    saved.remaining = field<std::uint32_t>(saved.group, 0x5AD);
    if (static_cast<std::int32_t>(saved.remaining) > 0) {
        saved.cursor = reinterpret_cast<std::uint32_t>(saved.group) + 0x1ADu;
        do {
            saved.child = field<void*>(reinterpret_cast<void*>(saved.cursor), 0);
            __asm {
                mov ecx, saved.child
                mov eax, dword ptr [ecx]
                call dword ptr [eax+4Ch]
                mov saved.result, eax
            }
            saved.cursor += 4u;
            saved.remaining -= 1u;
        } while (saved.remaining);
    }
    return saved.result;
}

__declspec(noinline) std::uint32_t __fastcall set_group_state_body(void* group, void*, std::uint32_t incoming, volatile std::uint32_t*) {
    struct Capture { void* group; void* child; std::uint32_t result, remaining, cursor; }; volatile Capture saved;
    saved.group = group;
    saved.result = incoming;
    __asm {
        mov ecx, saved.group
        mov eax, saved.result
        call set_layout_control_state_00609e40
        mov saved.result, eax
    }
    saved.remaining = field<std::uint32_t>(saved.group, 0x5AD);
    if (static_cast<std::int32_t>(saved.remaining) > 0) {
        saved.cursor = reinterpret_cast<std::uint32_t>(saved.group) + 0x1ADu;
        do {
            saved.child = field<void*>(reinterpret_cast<void*>(saved.cursor), 0);
            __asm {
                mov ecx, saved.child
                mov eax, dword ptr [ecx]
                call dword ptr [eax+50h]
                mov saved.result, eax
            }
            saved.cursor += 4u;
            saved.remaining -= 1u;
        } while (saved.remaining);
    }
    return saved.result;
}

__declspec(noinline) std::uint32_t __fastcall enable_group_body(void* group, void*, std::uint32_t incoming, volatile std::uint32_t*) {
    struct Capture { void* group; void* child; std::uint32_t result, remaining, cursor; }; volatile Capture saved;
    saved.group = group;
    saved.remaining = field<std::uint32_t>(saved.group, 0x5AD);
    saved.result = incoming;
    field<std::uint8_t>(saved.group, 0x8F) = 1;
    if (static_cast<std::int32_t>(saved.remaining) > 0) {
        saved.cursor = reinterpret_cast<std::uint32_t>(saved.group) + 0x1ADu;
        do {
            saved.child = field<void*>(reinterpret_cast<void*>(saved.cursor), 0);
            __asm {
                mov ecx, saved.child
                mov eax, dword ptr [ecx]
                call dword ptr [eax+44h]
                mov saved.result, eax
            }
            saved.cursor += 4u;
            saved.remaining -= 1u;
        } while (saved.remaining);
    }
    return saved.result;
}

__declspec(noinline) std::uint32_t __fastcall disable_group_body(void* group, void*, std::uint32_t incoming, volatile std::uint32_t*) {
    struct Capture { void* group; void* child; std::uint32_t result, remaining, cursor; }; volatile Capture saved;
    saved.group = group;
    saved.remaining = field<std::uint32_t>(saved.group, 0x5AD);
    saved.result = incoming;
    field<std::uint8_t>(saved.group, 0x8F) = 0;
    if (static_cast<std::int32_t>(saved.remaining) > 0) {
        saved.cursor = reinterpret_cast<std::uint32_t>(saved.group) + 0x1ADu;
        do {
            saved.child = field<void*>(reinterpret_cast<void*>(saved.cursor), 0);
            __asm {
                mov ecx, saved.child
                mov eax, dword ptr [ecx]
                call dword ptr [eax+48h]
                mov saved.result, eax
            }
            saved.cursor += 4u;
            saved.remaining -= 1u;
        } while (saved.remaining);
    }
    return saved.result;
}
}

// NR2003.exe 00609E20..00609E3D.
__declspec(naked) std::uint32_t __fastcall clear_layout_control_state_00609e20(void*, void*) {
    __asm {
        push eax
        lea eax, [esp+4]
        push eax
        push dword ptr [esp+4]
        call multiline_events_detail::clear_control_state_body
        add esp, 4
        ret
    }
}

// NR2003.exe 00609E40..00609E5D.
__declspec(naked) std::uint32_t __fastcall set_layout_control_state_00609e40(void*, void*) {
    __asm {
        push eax
        lea eax, [esp+4]
        push eax
        push dword ptr [esp+4]
        call multiline_events_detail::set_control_state_body
        add esp, 4
        ret
    }
}

// NR2003.exe 0060A140..0060A168.
__declspec(naked) std::uint32_t __fastcall clear_layout_group_state_0060a140(void*, void*) {
    __asm {
        push eax
        lea eax, [esp+4]
        push eax
        push dword ptr [esp+4]
        call multiline_events_detail::clear_group_state_body
        add esp, 4
        ret
    }
}

// NR2003.exe 0060A170..0060A198.
__declspec(naked) std::uint32_t __fastcall set_layout_group_state_0060a170(void*, void*) {
    __asm {
        push eax
        lea eax, [esp+4]
        push eax
        push dword ptr [esp+4]
        call multiline_events_detail::set_group_state_body
        add esp, 4
        ret
    }
}

// NR2003.exe 0060A1A0..0060A1C8.
__declspec(naked) std::uint32_t __fastcall enable_layout_group_0060a1a0(void*, void*) {
    __asm {
        push eax
        lea eax, [esp+4]
        push eax
        push dword ptr [esp+4]
        call multiline_events_detail::enable_group_body
        add esp, 4
        ret
    }
}

// NR2003.exe 0060A1D0..0060A1F8.
__declspec(naked) std::uint32_t __fastcall disable_layout_group_0060a1d0(void*, void*) {
    __asm {
        push eax
        lea eax, [esp+4]
        push eax
        push dword ptr [esp+4]
        call multiline_events_detail::disable_group_body
        add esp, 4
        ret
    }
}

// NR2003.exe 005FDAC0..005FDAC4. Keep the actual incoming packet.
__declspec(naked) std::uint32_t __fastcall forward_multiline_selection_005fdac0(void*, void*, std::uint32_t) {
    __asm {
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax+74h]
    }
}

// NR2003.exe 005FDAD0..005FDAE0.
__declspec(noinline) std::uint32_t __fastcall read_multiline_selection_005fdad0(void* control, void*, std::uint32_t*) {
    struct Capture { void* control; std::uint32_t result; std::uint32_t* output; }; volatile Capture saved;
    saved.control = control;
    __asm {
        mov ecx, saved.control
        mov eax, dword ptr [ecx]
        call dword ptr [eax+80h]
        mov saved.result, eax
        mov ecx, dword ptr [ebp+8]
        mov saved.output, ecx
    }
    field<std::uint32_t>(saved.output, 0) = saved.result;
    return saved.result;
}

// NR2003.exe 005FDAF0..005FDAF7. Keep the native tail interface.
__declspec(naked) std::uint32_t __fastcall fix_multiline_selection_005fdaf0(void*, void*) {
    __asm {
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax+80h]
    }
}

// NR2003.exe 005FD880..005FD882.
__declspec(naked) std::uint32_t __fastcall ignore_multiline_range_005fd880(void*, void*, std::uint32_t, std::uint32_t) {
    __asm { ret 8 }
}

// NR2003.exe 005FD9E0..005FD9E7.
__declspec(naked) std::uint32_t __fastcall enable_multiline_control_005fd9e0(void*, void*) {
    __asm {
        mov byte ptr [ecx+8Fh], 1
        ret
    }
}

// NR2003.exe 005FD9F0..005FD9F7.
__declspec(naked) std::uint32_t __fastcall disable_multiline_control_005fd9f0(void*, void*) {
    __asm {
        mov byte ptr [ecx+8Fh], 0
        ret
    }
}

// NR2003.exe 005FDA20..005FDA22.
__declspec(naked) std::uint32_t __fastcall multiline_has_focus_children_005fda20(void*, void*) {
    __asm {
        xor al, al
        ret
    }
}

// NR2003.exe 005FDA30..005FDA34.
__declspec(naked) std::uint32_t __fastcall multiline_focus_event_005fda30(void*, void*, std::uint32_t) {
    __asm {
        xor al, al
        ret 4
    }
}
}
