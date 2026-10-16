#include "profile_workflow.h"

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

// NR2003.exe 00619F20..0061A0F6.
__declspec(noinline) std::uint32_t __fastcall dispatch_profile_session_00619f20(void* view, void*, std::uint32_t*) {
    struct Capture {
        void* view; std::uint32_t* event; void* selected; void* child; void* hit;
        std::uint32_t x, y, flags, cursor, end; std::uint8_t handled;
    }; volatile Capture saved;
    saved.view = view;
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.event, eax
    }
    auto* handler = field<void*>(saved.view, 0x3D);
    if (handler && invoke<std::uint8_t>(handler, 0x18, saved.event)) return 0xF00D;
    if (preprocess_profile_session_0061a100(saved.view, nullptr, saved.event)) return 0xF00E;
    auto* base = field<void*>(saved.view, 4);
    if (!field<std::uint8_t>(base, 0x18) && field<std::uint32_t>(saved.event, 0) != 0xB0E) return 0xF00E;
    auto code = field<std::uint32_t>(saved.event, 0);
    if (code == 0xB0B) {
        saved.selected = field<void*>(saved.view, 0x42);
        if (saved.selected && invoke<std::uint32_t>(saved.selected, 8, saved.event) == 0xF00D) {
            if (invoke<std::uint8_t>(saved.selected, 0x20)) {
                invoke<std::uint8_t>(saved.view, 0x50, static_cast<void*>(nullptr));
            } else if (invoke<std::uint8_t>(saved.selected, 0x1C)) {
                previous_profile_focus_0061a390(saved.view, nullptr);
            }
            return 0xF00D;
        }
        auto* list = field<void*>(saved.view, 0x39);
        saved.cursor = field<std::uint32_t>(list, 0xC);
        saved.end = saved.cursor + field<std::uint32_t>(list, 0) * 4u;
        __asm {
            mov eax, saved.end
            mov dword ptr [ebp+8], eax
        }
        while (saved.cursor != saved.end) {
            saved.child = *reinterpret_cast<void* volatile*>(saved.cursor);
            if (saved.child && saved.child != saved.selected && field<std::uint8_t>(saved.child, 0x8F)) {
                if (invoke<std::uint32_t>(saved.child, 8, saved.event) == 0xF00D) return 0xF00D;
                __asm {
                    mov eax, dword ptr [ebp+8]
                    mov saved.end, eax
                }
            }
            saved.cursor += 4u;
        }
        return 0xF00D + (field<std::uint8_t>(saved.view, 0x60) != 0);
    }
    if (code == 0xB0C) {
        if (view_object_code_006136a0(saved.view, nullptr, reinterpret_cast<std::uint32_t>(saved.event)) != 0xF00E) return 0xF00D;
        saved.y = field<std::uint32_t>(saved.event, 8);
        saved.x = field<std::uint32_t>(saved.event, 4);
        saved.hit = hit_profile_child_0061a4d0(saved.view, nullptr, saved.x, saved.y);
        auto origin_x = field<std::uint32_t>(saved.view, 0xE);
        saved.flags = field<std::uint8_t>(saved.event, 0x10);
        saved.x -= origin_x;
        saved.handled = 0;
        field<std::uint32_t>(saved.event, 4) = saved.x;
        saved.y -= field<std::uint32_t>(saved.view, 0x12);
        field<std::uint32_t>(saved.event, 8) = saved.y;
        if (saved.flags & 0xA) {
            if (field<void*>(saved.view, 0x42) != saved.hit) invoke<std::uint8_t>(saved.view, 0x50, saved.hit);
            saved.child = field<void*>(saved.view, 0x42);
            if (saved.child) invoke<std::uint32_t>(saved.child, 8, saved.event);
            saved.handled = 1;
        }
        if (field<std::uint8_t>(saved.event, 0x10) & 0x14) {
            saved.child = field<void*>(saved.view, 0x42);
            if (saved.child) invoke<std::uint32_t>(saved.child, 8, saved.event);
            saved.handled = 1;
        }
        saved.flags = field<std::uint32_t>(saved.event, 0x10);
        if (saved.flags & 0x60) {
            saved.child = field<void*>(saved.view, 0x42);
            if (saved.child) invoke<std::uint32_t>(saved.child, 8, saved.event);
        } else if (!saved.handled && (saved.flags & 1)) {
            saved.child = field<void*>(saved.view, 0x42);
            if (saved.child) invoke<std::uint32_t>(saved.child, 8, saved.event);
        }
        return 0xF00D;
    }
    if (code == 0xB0E) {
        saved.child = field<void*>(saved.event, 8);
        if (saved.child) invoke<std::uint32_t>(saved.child, 8, saved.event);
    }
    return 0xF00E;
}
}
