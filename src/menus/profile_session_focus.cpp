#include "profile_workflow.h"
#include "../core/task_state_exchange.h"

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;
using core::game_foreground_view_00f75168;

// NR2003.exe 0061A3E0..0061A414.
__declspec(noinline) void* __fastcall first_profile_focus_0061a3e0(void* view, void*) {
    auto* list = field<void*>(view, 0x39);
    auto cursor = field<std::uint32_t>(list, 0xC);
    auto count = field<std::uint32_t>(list, 0);
    auto end = cursor + count * 4u;
    while (cursor != end) {
        auto* child = *reinterpret_cast<void* volatile*>(cursor);
        if (child && field<std::uint8_t>(child, 0x8F)) return child;
        cursor += 4u;
    }
    return nullptr;
}

// NR2003.exe 0061A420..0061A487.
__declspec(noinline) void* __fastcall next_profile_focus_0061a420(void* view, void*, void* child) {
    auto* list = field<void*>(view, 0x39);
    auto count = field<std::int32_t>(list, 0);
    std::uint32_t cursor;
    std::int32_t index = 0;
    if (count > 0) {
        auto begin = field<std::uint32_t>(list, 0xC);
        cursor = begin;
        while (index < count) {
            if (*reinterpret_cast<void* volatile*>(cursor) == child) {
                cursor = begin + static_cast<std::uint32_t>(index) * 4u;
                break;
            }
            ++index;
            cursor += 4u;
        }
        if (index == count) cursor = field<std::uint32_t>(list, 0xC) + static_cast<std::uint32_t>(count) * 4u;
    } else {
        cursor = field<std::uint32_t>(list, 0xC) + static_cast<std::uint32_t>(count) * 4u;
    }
    auto live_count = field<std::uint32_t>(list, 0);
    auto end = field<std::uint32_t>(list, 0xC) + live_count * 4u;
    if (cursor == end) return nullptr;
    void* result = nullptr;
    do {
        auto* candidate = *reinterpret_cast<void* volatile*>(cursor);
        if (candidate) {
            if (field<std::uint8_t>(candidate, 0x8F)) result = candidate;
            break;
        }
        cursor += 4u;
    } while (cursor != end);
    // Native search starts at the matching cell, not the following cell.
    return result ? result : first_profile_focus_0061a3e0(view, nullptr);
}

// NR2003.exe 0061A490..0061A4C0.
__declspec(noinline) void* __fastcall last_profile_focus_0061a490(void* view, void*) {
    auto* list = field<void*>(view, 0x39);
    auto cursor = field<std::uint32_t>(list, 0xC);
    auto end = cursor + field<std::uint32_t>(list, 0) * 4u;
    void* result = nullptr;
    while (cursor != end) {
        auto* child = *reinterpret_cast<void* volatile*>(cursor);
        if (child && field<std::uint8_t>(child, 0x8F)) result = child;
        cursor += 4u;
    }
    return result;
}

// NR2003.exe 0061A390..0061A3D6.
__declspec(noinline) void __fastcall previous_profile_focus_0061a390(void* view, void*) {
    struct Capture { void* view; void* previous; void* current; }; volatile Capture saved;
    saved.view = view;
    saved.previous = nullptr;
    saved.current = first_profile_focus_0061a3e0(saved.view, nullptr);
    if (saved.current) {
        do {
            if (saved.current == field<void*>(saved.view, 0x42)) break;
            saved.previous = saved.current;
            saved.current = next_profile_focus_0061a420(saved.view, nullptr, saved.current);
        } while (saved.current);
        if (saved.previous) {
            invoke<std::uint8_t>(saved.view, 0x50, saved.previous);
            return;
        }
    }
    saved.current = last_profile_focus_0061a490(saved.view, nullptr);
    if (saved.current) invoke<std::uint8_t>(saved.view, 0x50, saved.current);
}

// NR2003.exe 006137C0..006137E5.
__declspec(noinline) void* __fastcall hit_view_child_006137c0(void* view, void*, std::int32_t, std::int32_t) {
    struct Capture { void* base; ViewRegistry* registry; std::uint32_t x, y, origin_x; }; volatile Capture saved;
    saved.base = field<void*>(view, 4);
    __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.y, eax
    }
    saved.registry = field<ViewRegistry*>(view, 0x17);
    saved.y -= field<std::uint32_t>(saved.base, 0xC);
    saved.origin_x = field<std::uint32_t>(saved.base, 8);
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.x, eax
    }
    saved.x -= saved.origin_x;
    return hit_registry_object_00611740(saved.registry, nullptr, saved.x, saved.y);
}

// NR2003.exe 0061A4D0..0061A506.
__declspec(noinline) void* __fastcall hit_profile_child_0061a4d0(void* view, void*, std::int32_t x, std::int32_t y) {
    struct Capture { void* view; void* child; }; volatile Capture saved;
    saved.view = view;
    saved.child = hit_view_child_006137c0(saved.view, nullptr, x, y);
    if (saved.child && field<std::uint8_t>(saved.child, 0x8F) && invoke<std::uint8_t>(saved.child, 0x58)) return saved.child;
    return nullptr;
}

// NR2003.exe 00619E90..00619EBC.
__declspec(noinline) std::uint8_t __fastcall set_profile_hover_00619e90(void* view, void*, void* child) {
    struct Capture { void* view; void* child; }; volatile Capture saved;
    saved.view = view;
    saved.child = child;
    auto* previous = field<void*>(saved.view, 0x46);
    if (previous && previous != saved.child) invoke<void>(previous, 0x10);
    field<void*>(saved.view, 0x46) = saved.child;
    if (saved.child) invoke<void>(saved.child, 0xC);
    return 1;
}

// NR2003.exe 00619EC0..00619EED.
__declspec(noinline) std::uint8_t __fastcall set_profile_focus_00619ec0(void* view, void*, void* child) {
    struct Capture { void* child; void* view; }; volatile Capture saved;
    saved.child = child;
    saved.view = view;
    auto* previous = field<void*>(saved.view, 0x42);
    if (saved.child != previous) {
        if (previous) invoke<void>(previous, 0x18, saved.child);
        field<void*>(saved.view, 0x42) = saved.child;
        if (saved.child) invoke<void>(saved.child, 0x14);
    }
    return 1;
}

// NR2003.exe 00619EF0..00619F19.
__declspec(noinline) void __fastcall update_profile_hover_00619ef0(void* view, void*) {
    struct Capture { void* view; void* hit; std::uint32_t y; }; volatile Capture saved;
    saved.view = view;
    saved.y = scaled_pointer_y_00619af0(game_foreground_view_00f75168, nullptr);
    // Keep Y on the actual outgoing stack during the X callback in both configurations.
    __asm {
        mov eax, saved.y
        push eax
        xor edx, edx
        mov ecx, offset game_foreground_view_00f75168
        call scaled_pointer_x_00619ab0
        push eax
        xor edx, edx
        mov ecx, saved.view
        call hit_profile_child_0061a4d0
        mov saved.hit, eax
    }
    invoke<std::uint8_t>(saved.view, 0x58, saved.hit);
}

// NR2003.exe 0061A330..0061A357. Only the low return byte is defined.
__declspec(noinline) std::uint8_t __fastcall select_profile_point_0061a330(void* view, void*, const std::uint32_t* point) {
    struct Capture { void* view; void* hit; }; volatile Capture saved;
    saved.view = view;
    auto y = field<std::uint32_t>(const_cast<std::uint32_t*>(point), 8);
    auto x = field<std::uint32_t>(const_cast<std::uint32_t*>(point), 4);
    saved.hit = hit_profile_child_0061a4d0(saved.view, nullptr, x, y);
    if (saved.hit) invoke<std::uint8_t>(saved.view, 0x50, saved.hit);
    return 0;
}

// NR2003.exe 005FB890..005FB894.
__declspec(noinline) std::uint32_t __fastcall enable_cached_view_005fb890(void* view, void*) { return enable_view_object_006136b0(view, nullptr); }

// NR2003.exe 005FB8A0..005FB8A4.
__declspec(noinline) std::uint32_t __fastcall disable_cached_view_005fb8a0(void* view, void*) { return disable_view_object_006136d0(view, nullptr); }

// NR2003.exe 00619DD0..00619DE4.
__declspec(noinline) void __fastcall enter_profile_focus_00619dd0(void* view, void*) {
    struct Capture { void* view; void* child; }; volatile Capture saved;
    saved.view = view;
    enable_cached_view_005fb890(saved.view, nullptr);
    saved.child = field<void*>(saved.view, 0x4A);
    invoke<std::uint8_t>(saved.view, 0x50, saved.child);
}

// NR2003.exe 00619DF0..00619E11.
__declspec(noinline) void __fastcall leave_profile_focus_00619df0(void* view, void*) {
    struct Capture { void* view; void* child; }; volatile Capture saved;
    saved.view = view;
    disable_cached_view_005fb8a0(saved.view, nullptr);
    saved.child = field<void*>(saved.view, 0x42);
    auto* table = field<const volatile std::uintptr_t*>(saved.view, 0);
    field<void*>(saved.view, 0x4A) = saved.child;
    reinterpret_cast<std::uint8_t(__thiscall*)(void*, void*)>(table[0x50 / 4])(saved.view, nullptr);
    invoke<std::uint8_t>(saved.view, 0x58, static_cast<void*>(nullptr));
}
}
