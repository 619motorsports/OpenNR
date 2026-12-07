#include "../platform/ptr32.h"
#include "profile_workflow.h"

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

// NR2003.exe 00613780..00613787.
__declspec(noinline) bool __fastcall bind_view_identity_00613780(void* view, void*, void* identity, void* resource) {
    return bind_registry_identity_00610da0(field<ViewRegistry*>(view, 0x17), nullptr, identity, resource);
}

// NR2003.exe 005FBAD0..005FBBC6.
__declspec(noinline) std::uint8_t __fastcall add_cached_view_child_005fbad0(void* view, void*, void* child) {
    if (!child) return 0;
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
    const auto live_count = field<std::uint32_t>(list, 0);
    const auto live_begin = field<std::uint32_t>(list, 0xC);
    if (cursor != live_begin + live_count * 4u) return 0;
    invoke<void>(child, 0x28);
    auto* identity = field<void*>(child, 0x12);
    if (identity) bind_view_identity_00613780(view, nullptr, identity, child);
    invoke<void>(child, 0x24, view);
    list = field<void*>(view, 0x39);
    count = field<std::int32_t>(list, 0);
    const auto capacity = field<std::uint32_t>(list, 4);
    if (count >= static_cast<std::int32_t>(capacity)) {
        const auto growth = field<std::uint32_t>(list, 8);
        const auto new_capacity = growth + capacity;
        void* allocation = nullptr;
        if (!mem_allocate_005cfce4(&allocation, new_capacity * 4u)) return 1;
        field<std::uint32_t>(list, 4) = new_capacity;
        const auto alloc_addr = nr::platform::ptr_to_u32(allocation);
        for (std::int32_t i = 0; i < count; ++i) {
            const auto destination = alloc_addr + static_cast<std::uint32_t>(i) * 4u;
            if (destination) {
                const auto source = field<std::uint32_t>(list, 0xC) + static_cast<std::uint32_t>(i) * 4u;
                *reinterpret_cast<volatile std::uint32_t*>(destination) = *reinterpret_cast<volatile std::uint32_t*>(source);
            }
        }
        auto* old = field<void*>(list, 0xC);
        if (old) mem_free_005cfccc(old);
        field<std::uint32_t>(list, 0xC) = alloc_addr;
    }
    const auto destination = field<std::uint32_t>(list, 0xC) + static_cast<std::uint32_t>(count) * 4u;
    if (destination) *reinterpret_cast<void* volatile*>(destination) = child;
    field<std::uint32_t>(list, 0) = static_cast<std::uint32_t>(count) + 1u;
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
