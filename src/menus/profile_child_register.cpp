#include "profile_workflow.h"

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

// NR2003.exe 00613780..00613787.
__declspec(noinline) bool __fastcall bind_view_identity_00613780(void* view, void*, void* identity, void* resource) {
    return bind_registry_identity_00610da0(field<ViewRegistry*>(view, 0x17), nullptr, identity, resource);
}

// NR2003.exe 005FBAD0..005FBBC6.
__declspec(noinline) std::uint8_t __fastcall add_cached_view_child_005fbad0(void* view, void*, void*) {
    struct Capture { void* view; void* child; void* list; std::int32_t count; std::uint32_t capacity; }; volatile Capture saved;
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.child, eax
    }
    saved.view = view;
    if (!saved.child) return 0;
    saved.list = field<void*>(saved.view, 0x39);
    auto count = field<std::int32_t>(saved.list, 0);
    std::uint32_t cursor;
    std::int32_t index = 0;
    if (count > 0) {
        auto begin = field<std::uint32_t>(saved.list, 0xC);
        cursor = begin;
        while (index < count) {
            if (*reinterpret_cast<void* volatile*>(cursor) == saved.child) {
                cursor = begin + static_cast<std::uint32_t>(index) * 4u;
                break;
            }
            ++index;
            cursor += 4u;
        }
        if (index == count) cursor = field<std::uint32_t>(saved.list, 0xC) + static_cast<std::uint32_t>(count) * 4u;
    } else {
        cursor = field<std::uint32_t>(saved.list, 0xC) + static_cast<std::uint32_t>(count) * 4u;
    }
    auto live_count = field<std::uint32_t>(saved.list, 0);
    auto live_begin = field<std::uint32_t>(saved.list, 0xC);
    if (cursor != live_begin + live_count * 4u) return 0;
    invoke<void>(saved.child, 0x28);
    auto* identity = field<void*>(saved.child, 0x12);
    if (identity) bind_view_identity_00613780(saved.view, nullptr, identity, saved.child);
    invoke<void>(saved.child, 0x24, saved.view);
    saved.list = field<void*>(saved.view, 0x39);
    saved.count = field<std::int32_t>(saved.list, 0);
    auto capacity = field<std::uint32_t>(saved.list, 4);
    if (saved.count >= static_cast<std::int32_t>(capacity)) {
        auto growth = field<std::uint32_t>(saved.list, 8);
        __asm {
        mov dword ptr [ebp+8], 0
    }
        saved.capacity = growth + capacity;
        void** output;
        __asm {
        lea eax, [ebp+8]
        mov output, eax
    }
        if (!mem_allocate_005cfce4(output, saved.capacity * 4u)) return 1;
        field<std::uint32_t>(saved.list, 4) = saved.capacity;
        for (std::int32_t i = 0; i < saved.count; ++i) {
            std::uint32_t allocation;
            __asm {
        mov eax, dword ptr [ebp+8]
        mov allocation, eax
    }
            auto destination = allocation + static_cast<std::uint32_t>(i) * 4u;
            if (destination) {
                auto source = field<std::uint32_t>(saved.list, 0xC) + static_cast<std::uint32_t>(i) * 4u;
                *reinterpret_cast<volatile std::uint32_t*>(destination) = *reinterpret_cast<volatile std::uint32_t*>(source);
            }
        }
        auto* old = field<void*>(saved.list, 0xC);
        if (old) mem_free_005cfccc(old);
        std::uint32_t allocation;
        __asm {
        mov eax, dword ptr [ebp+8]
        mov allocation, eax
    }
        field<std::uint32_t>(saved.list, 0xC) = allocation;
    }
    auto destination = field<std::uint32_t>(saved.list, 0xC) + static_cast<std::uint32_t>(saved.count) * 4u;
    if (destination) *reinterpret_cast<void* volatile*>(destination) = saved.child;
    field<std::uint32_t>(saved.list, 0) = static_cast<std::uint32_t>(saved.count) + 1u;
    return 1;
}

// NR2003.exe 00619E20..00619E5F.
__declspec(noinline) std::uint8_t __fastcall register_profile_child_00619e20(void* view, void*, void* child) {
    struct Capture { void* child; void* view; }; volatile Capture saved;
    saved.child = child;
    saved.view = view;
    if (!saved.child || !add_cached_view_child_005fbad0(saved.view, nullptr, saved.child)) return 0;
    if (!field<void*>(saved.view, 0x42) && field<std::uint8_t>(saved.child, 0x8F)) {
        auto* table = field<const volatile std::uintptr_t*>(saved.view, 0);
        field<void*>(saved.view, 0x4A) = saved.child;
        reinterpret_cast<std::uint8_t(__thiscall*)(void*, void*)>(table[0x50 / 4])(saved.view, saved.child);
    }
    return 1;
}
}
