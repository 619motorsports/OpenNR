#include "profile_workflow.h"

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

// NR2003.exe 00613790..00613797.
__declspec(noinline) void __fastcall unbind_view_identity_00613790(void* view, void*, void* identity) {
    remove_registry_resource_00610f50(field<ViewRegistry*>(view, 0x17), nullptr, identity);
}

// NR2003.exe 006137A0..006137A4.
__declspec(noinline) void __fastcall unbind_view_identity_bridge_006137a0(void* view, void*, void* identity) {
    unbind_view_identity_00613790(view, nullptr, identity);
}

// NR2003.exe 00609D20..00609D34.
__declspec(noinline) void __fastcall clear_view_parent_00609d20(void* child, void*, void* parent) {
    if (field<void*>(child, 0xA) == parent) field<void*>(child, 0xA) = nullptr;
}

// NR2003.exe 0060EAE0..0060EAFF.
__declspec(noinline) void __cdecl remove_profile_allocation_0060eae0(void*, void*) {
    if (!get_view_manager_0060ebc0()) return;
    struct Capture { void* child; void* parent; }; volatile Capture saved;
    __asm {
        mov eax, dword ptr [ebp+0Ch]
        mov saved.child, eax
        mov eax, dword ptr [ebp+8]
        mov saved.parent, eax
    }
    // Both native arguments are already on the stack during the second manager callback.
    remove_view_allocation_event_0060f5a0(get_view_manager_0060ebc0(), nullptr, saved.parent, reinterpret_cast<std::uint32_t>(saved.child));
}

// NR2003.exe 005FC530..005FC540.
__declspec(noinline) void __fastcall notify_cached_child_removed_005fc530(void* view, void*, void* child) {
    remove_profile_allocation_0060eae0(view, child);
}

// NR2003.exe 005FBC00..005FBC7E. Ghidra shares this full tail with 00619E60.
__declspec(noinline) std::uint8_t __fastcall remove_cached_view_child_005fbc00(void* view, void*, void*) {
    struct Capture { void* child; void* view; void* list; std::uint32_t cursor; }; volatile Capture saved;
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.child, eax
    }
    saved.view = view;
    auto* identity = field<void*>(saved.child, 0x12);
    if (identity) unbind_view_identity_bridge_006137a0(saved.view, nullptr, identity);
    clear_view_parent_00609d20(saved.child, nullptr, saved.view);
    saved.list = field<void*>(saved.view, 0x39);
    auto count = field<std::int32_t>(saved.list, 0);
    std::int32_t index = 0;
    if (count > 0) {
        auto begin = field<std::uint32_t>(saved.list, 0xC);
        saved.cursor = begin;
        while (index < count) {
            if (*reinterpret_cast<void* volatile*>(saved.cursor) == saved.child) {
                saved.cursor = begin + static_cast<std::uint32_t>(index) * 4u;
                break;
            }
            ++index;
            saved.cursor += 4u;
        }
        if (index == count) saved.cursor = field<std::uint32_t>(saved.list, 0xC) + static_cast<std::uint32_t>(count) * 4u;
    } else {
        saved.cursor = field<std::uint32_t>(saved.list, 0xC) + static_cast<std::uint32_t>(count) * 4u;
    }
    auto live_count = field<std::uint32_t>(saved.list, 0);
    if (live_count) {
        auto begin = field<std::uint32_t>(saved.list, 0xC);
        auto next = saved.cursor + 4u;
        auto end = begin + live_count * 4u;
        if (next != end) {
            auto displacement = saved.cursor - next;
            do {
                auto value = *reinterpret_cast<volatile std::uint32_t*>(next);
                *reinterpret_cast<volatile std::uint32_t*>(displacement + next) = value;
                next += 4u;
            } while (next != end);
            __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.child, eax
    }
        }
        field<std::uint32_t>(saved.list, 0) = live_count - 1u;
    }
    notify_cached_child_removed_005fc530(saved.view, nullptr, saved.child);
    return 1;
}

// NR2003.exe 00619E60..00619E8C. The tail must keep the original incoming child word.
__declspec(naked) std::uint8_t __fastcall remove_profile_child_00619e60(void* view, void*, void*) {
    std::uint32_t child;
    __asm {
        push ebp
        mov ebp, esp
        sub esp, __LOCAL_SIZE
        push ebx
        push esi
        push edi
        mov view, ecx
        mov eax, dword ptr [ebp+8]
        mov child, eax
    }
    if (field<std::uint32_t>(view, 0x42) == child) field<std::uint32_t>(view, 0x42) = 0;
    if (field<std::uint32_t>(view, 0x46) == child) field<std::uint32_t>(view, 0x46) = 0;
    if (field<std::uint32_t>(view, 0x4A) == child) field<std::uint32_t>(view, 0x4A) = 0;
    __asm {
        mov eax, child
        mov dword ptr [ebp+8], eax
        mov ecx, view
        mov esp, ebp
        sub esp, __LOCAL_SIZE
        sub esp, 12
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        jmp remove_cached_view_child_005fbc00
    }
}

// NR2003.exe 005FBBD0..005FBBF7.
__declspec(noinline) std::uint8_t __fastcall delete_cached_view_child_005fbbd0(void* view, void*, void* child) {
    struct Capture { void* child; void* view; }; volatile Capture saved;
    saved.child = child;
    saved.view = view;
    if (!invoke<std::uint8_t>(saved.view, 0x34, saved.child)) return 0;
    if (saved.child) invoke<void>(saved.child, 4, 1u);
    return 1;
}
}
