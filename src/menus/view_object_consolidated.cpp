#include "../platform/msvc_alias.h"
#include "menus/view_object_initialize.h"
#include "menus/view_manager_pump.h"
#include <cstddef>
#include <intrin.h>
#include "menus/view_object.h"
#include "menus/view_registry_dispose.h"

// === src/menus/view_object_initialize.cpp ===
namespace nr2003::menus {

// Main 006134B0..006135BF reuses its actual public word for the child registry.
__declspec(noinline) void* __fastcall initialize_view_object_006134b0(void* view, void*, void*) {
    using pump_detail::field;
    using U = std::uint32_t;
    struct Scratch { void* allocation; U rectangle[4]; };
    NR_ASSERT_LAYOUT_32((offsetof(Scratch, rectangle) == 4 && sizeof(Scratch) == 20), "");
    volatile Scratch scratch;
    auto* home = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    auto* header = *home;
    const U initial_width = field<U>(header, 0x29);
    field<std::uint8_t>(view, 8) = 0;
    field<U>(view, 0xE) = 0;
    field<U>(view, 0x12) = 0;
    field<void*>(view, 0x1B) = header;
    field<void* const*>(view, 0) = view_object_table_006fa028;
    if (!initial_width || !field<U>(header, 0x2D)) {
        auto* registry = get_view_registry_00610890();
        const U top = field<U>(registry, 4), left = field<U>(registry, 0);
        scratch.rectangle[1] = top;
        const U right = field<U>(registry, 8), bottom = field<U>(registry, 12);
        scratch.rectangle[3] = bottom;
        field<U>(header, 0x29) = right - left + 1u;
        registry = get_view_registry_00610890();
        const U current_left = field<U>(registry, 0), current_right = field<U>(registry, 8);
        scratch.rectangle[0] = current_left;
        const U current_top = field<U>(registry, 4), current_bottom = field<U>(registry, 12);
        scratch.rectangle[2] = current_right;
        field<U>(header, 0x2D) = current_bottom - current_top + 1u;
    }
    get_view_registry_00610890();
    const auto height = field<std::int32_t>(header, 0x2D);
    const auto width = field<std::int32_t>(header, 0x29);
    const auto y = field<std::int32_t>(header, 0x25), x = field<std::int32_t>(header, 0x21);
    auto* registry = create_child_registry_006108d0(x, y, width, height);
    *home = registry;
    field<ViewRegistry*>(view, 0x17) = registry;
    void* child = nullptr;
    if (mem_allocate_005cfce4(const_cast<void**>(&scratch.allocation), 0x4F)) {
        auto* allocation = scratch.allocation;
        if (allocation) {
            auto* parent = field<void*>(header, 0x7C);
            auto* current_registry = *home;
            const auto current_height = field<std::int32_t>(header, 0x2D);
            const auto current_width = field<std::int32_t>(header, 0x29);
            child = initialize_view_resource_00613840(allocation, nullptr, x, y,
                current_width, current_height, current_registry, parent);
        }
    }
    const auto header_flag = field<std::uint8_t>(header, 0x7B);
    field<void*>(view, 4) = child;
    auto* parent = field<void*>(header, 0x7C);
    field<std::int32_t>(view, 0xE) = x;
    field<void*>(view, 0xA) = parent;
    // Native allocation failure still reaches this child dereference.
    auto* table = field<const volatile std::uintptr_t*>(child, 0);
    field<std::uint8_t>(view, 0x16) = header_flag != 0;
    field<std::int32_t>(view, 0x12) = y;
    const auto live = reinterpret_cast<std::uint8_t(__thiscall*)(void*)>(table[10])(child);
    if (live) {
        auto* current_registry = *home;
        if (field<std::uint8_t>(current_registry, 0x241D)) {
            view_object_noop_006136f0(view, nullptr);
            field<std::uint8_t>(view, 8) = 1;
            field<std::uint8_t>(view, 9) = 0;
        }
    }
    return view;
}

}

// === src/menus/view_object_destroy.cpp ===
namespace nr2003::menus {

void __cdecl mem_free_005cfccc(void*);

// Main 00613900..00613921 reads the public delete BYTE after disposal.
__declspec(noinline) void* __fastcall destroy_view_object_00613900(void* view, void*, std::uint32_t flags) {
    dispose_view_object_006135c0(view, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&flags) & 1) != 0 && view)
        mem_free_005cfccc(view);
    return view;
}

}
