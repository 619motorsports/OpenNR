#include "../platform/ptr32.h"
#include "view_registry.h"
#include "runtime/rts.h"
#include <cstring>
#include "view_registry_registration.h"
#include <intrin.h>
#include "menus/view_registry_dispose.h"
#include "menus/view_registry_geometry.h"
#include "view_registry_geometry.h"
#include "view_manager_pump.h"
#include "view_registry_finalizers.h"
#include "view_registry_renderer.h"
#include "view_registry_update.h"
#include "network/socket_startup.h"
#include "core/game_main.h"
#include "bff_input.h"
#include "core/task_feedback.h"
#include "graphics/startup_window.h"
#include "physics/track_coordinates.h"
#include "core/task_scheduler.h"
#include "view_registry_sort.h"
#include "bff_tree.h"
#include "core/crt_startup.h"

// === src/menus/view_registry_lifecycle.cpp ===
namespace nr2003::menus {

// Main 00610890.
ViewRegistry* __cdecl get_view_registry_00610890() {
    return load_registry<::_memAlloc>(view_registry_00f728a4, view_registry_array_00f728d0);
}

// Main 00610B90.
ViewRegistry* __fastcall initialize_view_registry_00610b90(ViewRegistry* registry, void*) {
    return initialize_registry_fields<::_memAlloc>(registry, view_registry_array_00f728d0);
}

}

// === src/menus/view_registry_remove.cpp ===
namespace nr2003::menus {

static std::int32_t preceding_count(std::int32_t count) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1);
}

static void shift_registry_array(void** values, std::int32_t& count, std::int32_t index) {
    while (index < preceding_count(count)) {
        values[index] = values[index + 1];
        ++index;
    }
    count = preceding_count(count);
}

void __fastcall remove_registry_resource_00610f50(ViewRegistry* registry, void*, void* resource) {
    std::int32_t index = 0;
    while (index < registry->resource_count && registry->resources[index] != resource) ++index;
    if (index == registry->resource_count) return;
    shift_registry_array(registry->resources, registry->resource_count, index);
    using Action = void (__thiscall*)(void*, std::uint32_t);
    reinterpret_cast<Action>((*static_cast<void***>(resource))[23])(resource, 0);
    index = 0;
    while (index < registry->secondary_count && registry->secondary[index] != resource) ++index;
    if (index != registry->secondary_count)
        shift_registry_array(registry->secondary, registry->secondary_count, index);
    index = 0;
    const auto count = registry->identity_count;
    if (count > 0) {
        void* identity;
        std::memcpy(&identity, static_cast<std::uint8_t*>(resource) + 0x43, sizeof(identity));
        while (index < count && (!identity || registry->identities[index] != identity)) ++index;
    }
    if (index != count) shift_registry_array(registry->identities, registry->identity_count, index);
}

bool __fastcall registry_has_resource_00611050(ViewRegistry* registry, void*, void* resource) {
    for (std::int32_t i = 0; i < registry->resource_count; ++i)
        if (registry->resources[i] == resource) return true;
    return false;
}

void __fastcall clear_registry_flag_00611080(ViewRegistry* registry, void*) { registry->flag_241f = 0; }

}

// === src/menus/view_registry_insert.cpp ===
#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

// Main 00610E50..00610F48 reloads the public resource home during ordering.
__declspec(noinline) bool __fastcall insert_registry_resource_00610e50(ViewRegistry* registry, void*, void*) {
    using U = std::uint32_t;
    auto* home = reinterpret_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U self = nr::platform::ptr_to_u32(registry);
    U resource = home[0];
    const auto count = *reinterpret_cast<const volatile std::int32_t*>(self + 0xC11u);
    for (std::int32_t index = 0; index < count; ++index) {
        if (*reinterpret_cast<const volatile U*>(self + 0x11u + 4u * static_cast<U>(index)) == resource) return true;
    }
    if (count == 0x300) return false;
    std::int32_t position = 0;
    if (count > 0) {
        U cursor = self + 0x11u;
        for (;;) {
            const U existing = *reinterpret_cast<const volatile U*>(cursor);
            auto* table = *reinterpret_cast<const volatile U* const volatile*>(existing);
            const auto existing_order = reinterpret_cast<std::int32_t(__thiscall*)(void*)>(table[4])(reinterpret_cast<void*>(existing));
            table = *reinterpret_cast<const volatile U* const volatile*>(resource);
            const auto order = reinterpret_cast<std::int32_t(__thiscall*)(void*)>(table[4])(reinterpret_cast<void*>(resource));
            if (existing_order > order) break;
            ++position;
            cursor += 4u;
            if (position >= count) break;
            resource = home[0];
        }
        resource = home[0];
    }
    if (count > position) {
        U cursor = self + 0x11u + 4u * static_cast<U>(count);
        U remaining = static_cast<U>(count) - static_cast<U>(position);
        do {
            const U value = *reinterpret_cast<const volatile U*>(cursor - 4u);
            *reinterpret_cast<volatile U*>(cursor) = value;
            cursor -= 4u;
        } while (--remaining != 0);
    }
    *reinterpret_cast<volatile U*>(self + 0x11u + 4u * static_cast<U>(position)) = resource;
    const U live_count = *reinterpret_cast<const volatile U*>(self + 0xC11u);
    *reinterpret_cast<volatile U*>(self + 0xC11u) = live_count + 1u;
    auto* table = *reinterpret_cast<const volatile U* const volatile*>(resource);
    bool secondary = reinterpret_cast<std::uint8_t(__thiscall*)(void*)>(table[0x44 / 4])(reinterpret_cast<void*>(resource)) != 0;
    if (!secondary) {
        table = *reinterpret_cast<const volatile U* const volatile*>(resource);
        secondary = reinterpret_cast<std::uint8_t(__thiscall*)(void*)>(table[0x48 / 4])(reinterpret_cast<void*>(resource)) != 0;
    }
    if (secondary) {
        const U index = *reinterpret_cast<const volatile U*>(self + 0x1815u);
        *reinterpret_cast<volatile U*>(self + 0xC15u + 4u * index) = resource;
        const U live_secondary_count = *reinterpret_cast<const volatile U*>(self + 0x1815u);
        *reinterpret_cast<volatile U*>(self + 0x1815u) = live_secondary_count + 1u;
    }
    table = *reinterpret_cast<const volatile U* const volatile*>(resource);
    reinterpret_cast<void(__thiscall*)(void*, ViewRegistry*)>(table[0x5C / 4])(reinterpret_cast<void*>(resource), registry);
    *reinterpret_cast<volatile U*>(resource + 0x43u) = 0;
    return true;
}

}

// === src/menus/view_registry_primary_cleanup.cpp ===
namespace nr2003::menus {

void __cdecl mem_free_005cfccc(void*);

// Main 00610A40..00610A66 keeps the captured primary pointer across both calls.
__declspec(noinline) void __cdecl cleanup_primary_registry_00610a40() {
    auto& primary = *reinterpret_cast<ViewRegistry* volatile*>(&view_registry_00f728a4);
    auto* captured = primary;
    if (!captured) return;
    dispose_registry_00610cf0(captured, nullptr);
    mem_free_005cfccc(captured);
    primary = nullptr;
}

}

// === src/menus/view_registry_attach.cpp ===
#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

// Main 00613710..00613732 captures the identity before the second lookup.
__declspec(noinline) bool __fastcall attach_registry_resource_00613710(void* resource, void*) {
    if (!get_view_registry_00610890()) return false;
    auto* identity = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(resource) + 4);
    auto* registry = get_view_registry_00610890();
    return bind_registry_resource_00610e20(registry, nullptr, identity, resource);
}

}

// === src/menus/view_registry_rectangle.cpp ===
namespace nr2003::menus {

// NR2003.exe 00610A70..00610AF8.
void __fastcall set_registry_rectangle_00610a70(ViewRegistry* registry, void*,
    std::int32_t left, std::int32_t top, std::int32_t right, std::int32_t bottom) {
    std::int32_t width = right - left;
    std::int32_t height = bottom - top;
    const bool even = (width % 2) == 0;
    if (!even) {
        ++width;
        ++height;
    }
    if (static_cast<double>(width) / static_cast<double>(height) >=
        static_cast<double>(registry_aspect_limit_006f8e34)) {
        std::int32_t scaled = (height * 4) / 3;
        if (!even)
            --scaled;
        right = scaled + left;
    }
    auto* fields = static_cast<volatile ViewRegistry*>(registry);
    fields->rectangle[2] = right;
    fields->rectangle[0] = left;
    fields->rectangle[1] = top;
    fields->rectangle[3] = bottom;
}

}

// === src/menus/view_registry_geometry_data.cpp ===
namespace nr2003::menus {

const float registry_aspect_limit_006f8e34 = 1.34f;
const double view_profile_decay_006f8e38[1] = {0x1.f8p-1};
const float registry_load_scale_y_006ef608[1] = {0x1.b4e81cp-10f};
const float registry_load_scale_x_006ef60c[1] = {0x1.47ae14p-10f};
const float registry_timing_samples_006ea630[1] = {12.0f};
const double registry_timing_minimum_006f0688[1] = {0x1.0c6f7a0b5ed8dp-20};

// Main .data 00754638..0075463F. Renderer code separately reads the first
// dword and reads/writes the second; the right bound is in the zero-fill range.
#pragma section(".data$registry_renderer_bounds", read, write)
__declspec(allocate(".data$registry_renderer_bounds")) std::uint32_t registry_renderer_start_00754638[1] = {1};
__declspec(allocate(".data$registry_renderer_bounds")) std::int32_t registry_renderer_left_0075463c[1] = {0xFFFF};

}

// === src/menus/view_registry_clock.cpp ===
namespace nr2003::menus {

std::uint8_t __fastcall update_registry_clock_00611090(ViewRegistry* registry) {
    auto* fields = static_cast<volatile ViewRegistry*>(registry);
    if (!fields->flag_241f) {
        fields->flag_241f = 1;
        fields->value_2420 = nr2003::network::interrupt_count_005f7cd0();
        fields->value_2424 = 0;
        return 1;
    }
    auto now = static_cast<std::uint32_t>(nr2003::network::interrupt_count_005f7cd0());
    auto previous = fields->value_2420;
    fields->value_2420 = now;
    fields->value_2424 = now - previous;
    return 0;
}

}

// === src/menus/view_registry_update.cpp ===
namespace nr2003::menus {

// Main .data 0075651D and 0075651E; corresponding Server witnesses 00755585 and 00755586.
std::uint8_t registry_secondary_recursion_0075651d[1] = {1};
std::uint8_t registry_identity_recursion_0075651e[1] = {1};

using RegistryQuery = std::uint8_t (__thiscall*)(void*);
using RegistryReset = void (__thiscall*)(void*);
using RegistryUpdate = std::uint8_t (__thiscall*)(void*, std::uint32_t);

std::uint8_t __fastcall update_registry_secondary_006110e0(ViewRegistry* registry, void*,
    std::uint32_t elapsed, std::uint32_t initial) {
    auto* fields = static_cast<volatile ViewRegistry*>(registry);
    auto first_pass = *reinterpret_cast<volatile std::uint8_t*>(&initial);
    if (first_pass) {
        auto count = fields->secondary_count;
        auto slot = reinterpret_cast<std::uintptr_t>(registry) + 0xc15;
        while (count > 0) {
            bool process = true;
            if (*static_cast<volatile std::uint8_t*>(&core::task_flag_00f728fc)) {
                auto* probe = *reinterpret_cast<void* volatile*>(slot);
                if (registry_resource_method<RegistryQuery>(probe, 18)(probe) &&
                    !registry_resource_method<RegistryQuery>(probe, 17)(probe)) process = false;
            }
            if (process) {
                auto* resource = *reinterpret_cast<void* volatile*>(slot);
                registry_resource_method<RegistryReset>(resource, 14)(resource);
                registry_resource_method<RegistryReset>(resource, 11)(resource);
            }
            slot += 4;
            --count;
        }
    }
    auto count = fields->secondary_count;
    auto elapsed_value = *static_cast<volatile std::uint32_t*>(&elapsed);
    std::uint8_t changed = 0;
    auto slot = reinterpret_cast<std::uintptr_t>(registry) + 0xc15;
    while (count > 0) {
        bool process = true;
        if (*static_cast<volatile std::uint8_t*>(&core::task_flag_00f728fc)) {
            auto* probe = *reinterpret_cast<void* volatile*>(slot);
            if (registry_resource_method<RegistryQuery>(probe, 18)(probe) &&
                !registry_resource_method<RegistryQuery>(probe, 17)(probe)) process = false;
        }
        if (process) {
            auto* resource = *reinterpret_cast<void* volatile*>(slot);
            if (*reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(resource) + 0x18)) {
                changed |= registry_resource_method<RegistryUpdate>(resource, 16)(resource, elapsed_value);
                changed |= registry_resource_method<RegistryUpdate>(resource, 13)(resource, elapsed_value);
            }
        }
        slot += 4;
        --count;
    }
    if (*static_cast<volatile std::uint8_t*>(registry_secondary_recursion_0075651d)) {
        auto* array = *static_cast<ViewRegistryArray* volatile*>(&view_registry_array_00f728d0);
        *static_cast<volatile std::uint8_t*>(registry_secondary_recursion_0075651d) = 0;
        if (array) {
            auto cursor = reinterpret_cast<std::uintptr_t>(static_cast<volatile ViewRegistryArray*>(array)->values);
            auto end = cursor + static_cast<volatile ViewRegistryArray*>(array)->count * 4;
            while (cursor != end) {
                auto initial_value = *static_cast<volatile std::uint32_t*>(&initial);
                auto* child = *reinterpret_cast<ViewRegistry* volatile*>(cursor);
                changed |= update_registry_secondary_006110e0(child, nullptr, elapsed_value, initial_value);
                cursor += 4;
                if (cursor != end) elapsed_value = *static_cast<volatile std::uint32_t*>(&elapsed);
            }
        }
        *static_cast<volatile std::uint8_t*>(registry_secondary_recursion_0075651d) = 1;
    }
    return changed;
}

std::uint8_t __fastcall update_registry_identities_00611210(ViewRegistry* registry, void*, std::uint32_t elapsed) {
    auto count = static_cast<volatile ViewRegistry*>(registry)->identity_count;
    auto elapsed_value = *static_cast<volatile std::uint32_t*>(&elapsed);
    std::uint8_t changed = 0;
    auto slot = reinterpret_cast<std::uintptr_t>(registry) + 0x1819;
    while (count > 0) {
        auto* identity = *reinterpret_cast<void* volatile*>(slot);
        changed |= registry_resource_method<RegistryUpdate>(identity, 24)(identity, elapsed_value);
        slot += 4;
        --count;
    }
    if (*static_cast<volatile std::uint8_t*>(registry_identity_recursion_0075651e)) {
        auto* array = *static_cast<ViewRegistryArray* volatile*>(&view_registry_array_00f728d0);
        *static_cast<volatile std::uint8_t*>(registry_identity_recursion_0075651e) = 0;
        if (array) {
            auto cursor = reinterpret_cast<std::uintptr_t>(static_cast<volatile ViewRegistryArray*>(array)->values);
            auto end = cursor + static_cast<volatile ViewRegistryArray*>(array)->count * 4;
            while (cursor != end) {
                auto* child = *reinterpret_cast<ViewRegistry* volatile*>(cursor);
                changed |= update_registry_identities_00611210(child, nullptr, elapsed_value);
                cursor += 4;
            }
        }
        *static_cast<volatile std::uint8_t*>(registry_identity_recursion_0075651e) = 1;
    }
    return changed;
}

}

// === src/menus/view_registry_renderer.cpp ===
namespace nr2003::menus {

void __cdecl begin_registry_renderer_005d4430(std::int32_t first, std::int32_t second) {
    auto second_value = static_cast<volatile std::int32_t&>(second);
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto first_value = static_cast<volatile std::int32_t&>(first);
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
    using Callback = void(__thiscall*)(void*, std::int32_t, std::int32_t);
    reinterpret_cast<Callback>(table[5])(receiver, first_value, second_value);
}

void __cdecl set_registry_renderer_bounds_005d43c0(std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height) {
    auto height_value = static_cast<volatile std::int32_t&>(height);
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    struct Coordinates { std::int32_t x, width; };
    volatile Coordinates captured;
    captured.x = static_cast<volatile std::int32_t&>(x);
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
    captured.width = static_cast<volatile std::int32_t&>(width);
    auto y_value = static_cast<volatile std::int32_t&>(y);
    using Callback = void(__thiscall*)(void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
    reinterpret_cast<Callback>(table[3])(receiver, captured.x, y_value, captured.width, height_value);
    if (*reinterpret_cast<volatile std::uint32_t*>(registry_renderer_bounds_enabled_00f5e860)) {
        auto left = *reinterpret_cast<volatile std::int32_t*>(registry_renderer_left_0075463c);
        auto first = captured.x;
        if (first < left) *reinterpret_cast<volatile std::int32_t*>(registry_renderer_left_0075463c) = first;
        auto right = *reinterpret_cast<volatile std::int32_t*>(registry_renderer_right_00f5e870);
        auto end = static_cast<std::uint32_t>(first) + static_cast<std::uint32_t>(captured.width);
        if (static_cast<std::int32_t>(end) > right)
            *reinterpret_cast<volatile std::int32_t*>(registry_renderer_right_00f5e870) = static_cast<std::int32_t>(end);
    }
}

void __cdecl set_registry_renderer_viewport_005d4380(std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height) {
    auto height_value = static_cast<volatile std::int32_t&>(height);
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto width_value = static_cast<volatile std::int32_t&>(width);
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
    auto y_value = static_cast<volatile std::int32_t&>(y);
    auto x_value = static_cast<volatile std::int32_t&>(x);
    using Callback = void(__thiscall*)(void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
    reinterpret_cast<Callback>(table[20])(receiver, x_value, y_value, width_value, height_value);
}

void __cdecl present_registry_renderer_005d4100(std::uint32_t flags, const void* color) {
    if (*reinterpret_cast<volatile std::uint32_t*>(registry_renderer_bounds_enabled_00f5e860)) {
        auto start = *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_start_00754638);
        auto left = *reinterpret_cast<volatile std::int32_t*>(registry_renderer_left_0075463c);
        auto stride = *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_stride_00f5e86c);
        auto first = start * stride;
        if (left >= static_cast<std::int32_t>(first)) {
            auto extent = *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_extent_00f5e864);
            auto end = extent + first;
            auto right = *reinterpret_cast<volatile std::int32_t*>(registry_renderer_right_00f5e870);
            if (right <= static_cast<std::int32_t>(end))
                *reinterpret_cast<volatile std::uint8_t*>(&flags) = 1;
        }
        *reinterpret_cast<volatile std::int32_t*>(registry_renderer_left_0075463c) = 0xFFFF;
        *reinterpret_cast<volatile std::int32_t*>(registry_renderer_right_00f5e870) = 0;
    }
    auto* color_value = static_cast<const void* volatile&>(color);
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto flags_value = static_cast<volatile std::uint32_t&>(flags);
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
    using Callback = void(__thiscall*)(void*, std::uint32_t, const void*);
    reinterpret_cast<Callback>(table[18])(receiver, flags_value, color_value);
}

}

// === src/menus/view_registry_renderer_fill.cpp ===
namespace nr2003::menus {

// NR2003.exe 005D4410..005D4420.
__declspec(noinline) void __cdecl query_registry_renderer_005d4410(std::uint32_t* output) {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* captured_output = static_cast<std::uint32_t* volatile&>(output);
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
    using Query = void(__thiscall*)(void*, std::uint32_t*);
    reinterpret_cast<Query>(table[6])(receiver, captured_output);
}

// NR2003.exe 005D4180..005D427D.
void __cdecl fill_registry_renderer_005d4180(volatile std::int32_t x, volatile std::int32_t y,
    volatile std::int32_t width, volatile std::int32_t height, const void* volatile color) {
    const auto enabled = *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_bounds_enabled_00f5e860);
    struct Captured { std::int32_t x, width; };
    volatile Captured captured;
    captured.x = 0;
    captured.width = static_cast<volatile std::int32_t&>(width);
    struct Rectangle { std::int32_t height, y, width, x; };
    Rectangle saved;
    saved.x = 0;
    saved.y = 0;
    saved.width = 0;
    saved.height = 0;
    bool restore = false;
    if (enabled && static_cast<std::uint32_t>(captured.width) ==
        *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_extent_00f5e864)) {
        captured.width = *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_width_00f5e868);
        std::uint32_t query[2] = {0, 0};
        auto start = *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_start_00754638);
        auto stride = *reinterpret_cast<volatile std::uint32_t*>(registry_renderer_stride_00f5e86c);
        volatile std::uint32_t offset = start * stride;
        restore = true;
        query_registry_renderer_005d4410(query);
        if (!query[0]) captured.x = static_cast<std::int32_t>(0u - offset);
        auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
        auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
        using Bounds = void(__thiscall*)(void*, std::int32_t*, std::int32_t*, std::int32_t*, std::int32_t*);
        reinterpret_cast<Bounds>(table[4])(receiver, &saved.x, &saved.y, &saved.width, &saved.height);
        set_registry_renderer_bounds_005d43c0(0, saved.y, captured.width, saved.height);
        set_registry_renderer_viewport_005d4380(captured.x, 0, captured.width, saved.height);
    } else {
        captured.x = static_cast<volatile std::int32_t&>(x);
    }
    const void* color_value = color;
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto height_value = static_cast<volatile std::int32_t&>(height);
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
    auto y_value = static_cast<volatile std::int32_t&>(y);
    using Fill = void(__thiscall*)(void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, const void*);
    reinterpret_cast<Fill>(table[33])(receiver, captured.x, y_value, captured.width, height_value, color_value);
    if (restore) {
        auto saved_height = static_cast<volatile std::int32_t&>(saved.height);
        receiver = static_cast<void* volatile&>(renderer_00f5e874);
        auto saved_width = static_cast<volatile std::int32_t&>(saved.width);
        table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
        auto saved_y = static_cast<volatile std::int32_t&>(saved.y);
        auto saved_x = static_cast<volatile std::int32_t&>(saved.x);
        using Restore = void(__thiscall*)(void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
        reinterpret_cast<Restore>(table[3])(receiver, saved_x, saved_y, saved_width, saved_height);
    }
}

}

// === src/menus/view_registry_finalizers.cpp ===
namespace nr2003::menus {

// NR2003.exe 00610480..0061048D.
__declspec(noinline) std::uint32_t __cdecl registry_overlay_disabled_00610480() {
    return !*reinterpret_cast<volatile std::uint8_t*>(registry_overlay_guard_007564d1);
}

// NR2003.exe 00610780..00610783. The staged float is not a formal argument.
__declspec(noinline) std::uint32_t __fastcall registry_view_offset_00610780(ViewManager* view, void*) {
    return static_cast<volatile std::uint32_t&>(view->value_26);
}

// NR2003.exe 006105B0..0061063E.
void __fastcall finish_registry_overlay_006105b0(ViewManager* view, void*) {
    ViewManager* volatile captured_view = view;
    if (!*reinterpret_cast<volatile std::uint8_t*>(registry_overlay_ready_007564d0)) return;
    if (registry_overlay_disabled_00610480()) return;
    auto index = *reinterpret_cast<volatile std::uint32_t*>(registry_overlay_index_00f7287c);
    auto* receiver = static_cast<void* volatile&>(registry_overlay_resources_00f72810[index]);
    struct Packet { std::uint32_t color; float scale_x, scale_y; std::uint32_t zero[5]; };
    volatile Packet packet;
    for (int i = 4; i >= 0; --i) packet.zero[i] = 0;
    packet.scale_y = 1.0f;
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
    packet.scale_x = 1.0f;
    nr2003::graphics::construct_startup_color_00465b80(
        reinterpret_cast<std::uint8_t*>(const_cast<Packet*>(&packet)), nullptr, 255, 255, 255, 255);
    const auto height = *reinterpret_cast<volatile std::int32_t*>(registry_overlay_height_00f72878);
    const float y = static_cast<float>(height);
    const auto offset = registry_view_offset_00610780(captured_view, nullptr);
    const auto width = *reinterpret_cast<volatile std::uint32_t*>(registry_overlay_width_00f72874);
    const auto difference = static_cast<std::int32_t>(width - offset);
    index = *reinterpret_cast<volatile std::uint32_t*>(registry_overlay_index_00f7287c);
    receiver = static_cast<void* volatile&>(registry_overlay_resources_00f72810[index]);
    const float x = static_cast<float>(difference);
    using Draw = void(__thiscall*)(void*, std::uint32_t, float, float, std::uint32_t,
        float, float, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    reinterpret_cast<Draw>(table[2])(receiver, 0, x, y, packet.color, packet.scale_x,
        packet.scale_y, packet.zero[0], packet.zero[1], packet.zero[2], packet.zero[3], packet.zero[4]);
}

// NR2003.exe 00610640..0061077B.
void __cdecl finish_registry_load_00610640() {
    if (nr2003::core::foreground_request_mode_005f8a20() != 2) return;
    if (!*reinterpret_cast<void* volatile*>(registry_load_overlay_00f72880)) return;
    auto* registry = get_view_registry_00610890();
    auto left = static_cast<volatile std::int32_t&>(registry->rectangle[0]);
    auto right = static_cast<volatile std::int32_t&>(registry->rectangle[2]);
    auto top = static_cast<volatile std::int32_t&>(registry->rectangle[1]);
    auto bottom = static_cast<volatile std::int32_t&>(registry->rectangle[3]);
    struct Dimensions { std::int32_t width, height; };
    volatile Dimensions dimensions;
    // The fill callback receives the first word of this native five-word record.
    struct Packet { std::uint32_t color; float scale_y, scale_x, y, x; };
    volatile Packet packet;
    dimensions.width = static_cast<std::uint32_t>(right) - static_cast<std::uint32_t>(left) + 1;
    dimensions.height = static_cast<std::uint32_t>(bottom) - static_cast<std::uint32_t>(top) + 1;
    auto width = dimensions.width;
    auto height = dimensions.height;
    auto* overlay = *reinterpret_cast<void* volatile*>(registry_load_overlay_00f72880);
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(overlay);
    const float scale_x = static_cast<float>(width) * (*registry_load_scale_x_006ef60c);
    const float scale_y = static_cast<float>(height) * (*registry_load_scale_y_006ef608);
    packet.scale_x = scale_x;
    packet.scale_y = scale_y;
    using Extent = std::int32_t(__thiscall*)(void*, std::uint32_t);
    auto overlay_width = reinterpret_cast<Extent>(table[3])(overlay, 0);
    auto half_width = dimensions.width >> 1;
    overlay = *reinterpret_cast<void* volatile*>(registry_load_overlay_00f72880);
    table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(overlay);
    auto half_height = dimensions.height >> 1;
    const float half = nr::physics::track_half_006ea44c;
    const float x = static_cast<float>(
        static_cast<double>(half_width) -
        static_cast<double>(overlay_width) * static_cast<double>(packet.scale_x) * static_cast<double>(half));
    const float y_center = static_cast<float>(half_height);
    packet.x = x;
    auto overlay_height = reinterpret_cast<Extent>(table[4])(overlay, 0);
    const float y = static_cast<float>(
        static_cast<double>(y_center) -
        static_cast<double>(overlay_height) * static_cast<double>(packet.scale_y) * static_cast<double>(half));
    packet.color = 0x50000000;
    packet.y = y;
    fill_registry_renderer_005d4180(0, 0, dimensions.width, dimensions.height,
        const_cast<const std::uint32_t*>(&packet.color));
    struct DrawPacket { std::uint32_t color; float scale_x, scale_y; std::uint32_t zero[5]; };
    volatile DrawPacket draw;
    draw.scale_y = packet.scale_y;
    draw.scale_x = packet.scale_x;
    overlay = *reinterpret_cast<void* volatile*>(registry_load_overlay_00f72880);
    table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(overlay);
    for (int i = 4; i >= 0; --i) draw.zero[i] = 0;
    nr2003::graphics::construct_startup_color_00465b80(
        reinterpret_cast<std::uint8_t*>(const_cast<DrawPacket*>(&draw)), nullptr, 255, 255, 255, 255);
    using Draw = void(__thiscall*)(void*, std::uint32_t, float, float, std::uint32_t,
        float, float, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    reinterpret_cast<Draw>(table[2])(overlay, 0, packet.x, packet.y, draw.color,
        draw.scale_x, draw.scale_y, draw.zero[0], draw.zero[1], draw.zero[2], draw.zero[3], draw.zero[4]);
}

}

// === src/menus/view_registry_timing.cpp ===
namespace nr2003::menus {

// NR2003.exe 0060FCB0..0060FD99.
void __fastcall advance_registry_timing_0060fcb0(void* receiver, void*) {
    const auto counter = nr2003::core::rdtsc_005cfcfc();
    const auto counter_low = static_cast<std::uint32_t>(counter);
    const auto counter_high = static_cast<std::uint32_t>(counter >> 32);
    auto* state = static_cast<volatile std::uint8_t*>(receiver);
    const bool first = *reinterpret_cast<volatile std::int32_t*>(state + 0x3C) == -1;
    std::uint64_t rate = 0;
    float elapsed = 0.0f;
    if (!first) {
        const auto previous_low = *reinterpret_cast<volatile std::uint32_t*>(state + 0x40);
        const auto previous_high = *reinterpret_cast<volatile std::uint32_t*>(state + 0x44);
        const auto previous = (static_cast<std::uint64_t>(previous_high) << 32) | previous_low;
        elapsed = static_cast<float>(static_cast<std::int64_t>(counter - previous));
        rate = nr2003::core::task_cpu_rate_005f7fb0();
    }
    double ratio = 0.0;
    if (first) {
        *reinterpret_cast<volatile std::int32_t*>(state + 0x3C) = 0;
        ratio = static_cast<double>(nr::physics::track_zero_006ea454);
    } else {
        ratio = static_cast<double>(elapsed) / static_cast<double>(static_cast<std::int64_t>(rate));
    }
    *reinterpret_cast<volatile std::uint32_t*>(state + 0x40) = counter_low;
    *reinterpret_cast<volatile std::uint32_t*>(state + 0x44) = counter_high;
    if (ratio > *registry_timing_minimum_006f0688) {
        *reinterpret_cast<volatile float*>(state + 4) =
            static_cast<float>(static_cast<double>(nr::physics::track_one_006e97d8) / ratio);
    } else {
        *reinterpret_cast<volatile float*>(state + 4) = 1000.0f;
    }
    auto index = *reinterpret_cast<volatile std::int32_t*>(state + 0x3C);
    auto* slot = reinterpret_cast<volatile float*>(state + 8 + index * 4);
    const auto running_sum = static_cast<float>(
        static_cast<double>(*reinterpret_cast<volatile float*>(state + 0x38)) -
        static_cast<double>(*slot) + ratio);
    *reinterpret_cast<volatile float*>(state + 0x38) = running_sum;
    *slot = static_cast<float>(ratio);
    ++index;
    *reinterpret_cast<volatile std::int32_t*>(state + 0x3C) = index;
    if (index >= 12) {
        *(state + 0x48) = 1;
        *reinterpret_cast<volatile std::int32_t*>(state + 0x3C) = 0;
    }
    if (*(state + 0x48) != 0 &&
        *reinterpret_cast<volatile float*>(state + 0x38) > *registry_timing_threshold_006ef604) {
        *reinterpret_cast<volatile float*>(state) = static_cast<float>(
            static_cast<double>(*registry_timing_samples_006ea630) /
            static_cast<double>(*reinterpret_cast<volatile float*>(state + 0x38)));
    } else {
        *reinterpret_cast<volatile float*>(state) = 0.0f;
    }
}

}

// === src/menus/view_registry_transform.cpp ===
namespace nr2003::menus {

void __fastcall move_view_registry_00611760(ViewRegistry* registry, void*, std::int32_t x, std::int32_t y) {
    auto* fields = static_cast<volatile ViewRegistry*>(registry);
    auto left = static_cast<std::uint32_t>(fields->rectangle[0]);
    auto top = static_cast<std::uint32_t>(fields->rectangle[1]);
    auto right = static_cast<std::uint32_t>(fields->rectangle[2]);
    auto bottom = static_cast<std::uint32_t>(fields->rectangle[3]);
    volatile std::int32_t saved[4] = {
        static_cast<std::int32_t>(left), static_cast<std::int32_t>(top),
        static_cast<std::int32_t>(right), static_cast<std::int32_t>(bottom)
    };
    if (get_view_registry_00610890())
        invalidate_registry_rectangle_00611940(get_view_registry_00610890(), nullptr, const_cast<const std::int32_t*>(saved));
    auto new_x = *reinterpret_cast<volatile std::uint32_t*>(&x);
    auto new_y = *reinterpret_cast<volatile std::uint32_t*>(&y);
    auto new_right = right - left + new_x;
    auto new_bottom = bottom - top + new_y;
    saved[1] = static_cast<std::int32_t>(new_y);
    saved[0] = static_cast<std::int32_t>(new_x);
    saved[2] = static_cast<std::int32_t>(new_right);
    saved[3] = static_cast<std::int32_t>(new_bottom);
    set_registry_rectangle_00610a70(registry, nullptr, new_x, new_y, new_right, new_bottom);
    if (get_view_registry_00610890())
        invalidate_registry_rectangle_00611940(get_view_registry_00610890(), nullptr, const_cast<const std::int32_t*>(saved));
}

void __fastcall resize_view_registry_00611820(ViewRegistry* registry, void*, std::int32_t width, std::int32_t height) {
    auto* fields = static_cast<volatile ViewRegistry*>(registry);
    volatile std::int32_t saved[4] = {
        fields->rectangle[0], fields->rectangle[1], fields->rectangle[2], fields->rectangle[3]
    };
    if (get_view_registry_00610890())
        invalidate_registry_rectangle_00611940(get_view_registry_00610890(), nullptr, const_cast<const std::int32_t*>(saved));
    auto left = static_cast<std::uint32_t>(saved[0]);
    auto new_width = *reinterpret_cast<volatile std::uint32_t*>(&width);
    auto top = static_cast<std::uint32_t>(saved[1]);
    auto new_height = *reinterpret_cast<volatile std::uint32_t*>(&height);
    auto new_right = left + new_width - 1;
    auto new_bottom = top + new_height - 1;
    saved[2] = static_cast<std::int32_t>(new_right);
    saved[3] = static_cast<std::int32_t>(new_bottom);
    set_registry_rectangle_00610a70(registry, nullptr, left, top, new_right, new_bottom);
    if (get_view_registry_00610890())
        invalidate_registry_rectangle_00611940(get_view_registry_00610890(), nullptr, const_cast<const std::int32_t*>(saved));
}

}

// === src/menus/view_registry_sort.cpp ===
namespace nr2003::menus {

void __fastcall sort_registry_resources_006115e0(ViewRegistry* registry, void*, void*) {
    auto* fields = static_cast<volatile ViewRegistry*>(registry);
    auto count = fields->resource_count;
    RegistrySortFrame frame;
    frame.return_address = _ReturnAddress();
    auto& tree = frame.tree;
    auto* state = static_cast<volatile RegistrySortTree*>(&tree);
    state->count = 0;
    state->sentinel.color = 0;
    state->sentinel.left = nullptr;
    state->sentinel.right = nullptr;
    state->sentinel.parent = &tree.sentinel;
    auto& sequence = *reinterpret_cast<volatile std::uint32_t*>(registry_sort_sequence_00f72904);
    sequence = 0;
    ResourceNodeBase* current;
    ResourceNodeBase* root;
    if (count > 0) {
        auto cursor = reinterpret_cast<std::uintptr_t>(registry) + 0x11;
        auto remaining = count;
        do {
            auto* resource = *reinterpret_cast<void* volatile*>(cursor);
            using Order = std::uint32_t(__fastcall*)(void*);
            auto order = registry_resource_method<Order>(resource, 4)(resource);
            auto next = sequence;
            ++next;
            sequence = next;
            RegistrySortKey key{resource, order, next};
            ResourceNodeBase* found;
            find_registry_sort_node_00611a60(&tree, nullptr, &found, &key);
            if (found == &tree.sentinel) {
                ResourceNodeBase* inserted;
                auto* result = insert_registry_sort_node_00611af0(&tree, nullptr, &inserted, &key);
                found = *result;
            }
            cursor += 4;
            --remaining;
        } while (remaining != 0);
        root = static_cast<volatile RegistrySortTree*>(&tree)->sentinel.left;
        if (root) {
            current = bff_minimum_0045b2b0(root);
            root = static_cast<volatile RegistrySortTree*>(&tree)->sentinel.left;
        } else current = &tree.sentinel;
    } else {
        current = &tree.sentinel;
        root = nullptr;
    }
    std::uint32_t index = 0;
    if (count > 0) {
        auto cursor = reinterpret_cast<std::uintptr_t>(registry) + 0x11;
        do {
            auto* current_fields = static_cast<volatile RegistrySortNode*>(static_cast<void*>(current));
            auto* resource = current == &tree.sentinel ? frame.return_address : current_fields->key.resource;
            ++index;
            *reinterpret_cast<void* volatile*>(cursor) = resource;
            auto* right = current_fields->base.right;
            cursor += 4;
            if (right) {
                current = bff_minimum_004712e0(right);
                root = static_cast<volatile RegistrySortTree*>(&tree)->sentinel.left;
            } else {
                auto* parent = current_fields->base.parent;
                while (current == static_cast<volatile ResourceNodeBase*>(parent)->right) {
                    current = parent;
                    parent = static_cast<volatile ResourceNodeBase*>(parent)->parent;
                }
                current = parent;
            }
        } while (static_cast<std::int32_t>(index) < fields->resource_count);
    }
    if (root) {
        auto* root_fields = static_cast<volatile ResourceNodeBase*>(root);
        auto* left = root_fields->left;
        if (left) erase_registry_sort_node_00611990(&tree, nullptr, left);
        auto* right = root_fields->right;
        root_fields->left = nullptr;
        if (right) erase_registry_sort_node_00611990(&tree, nullptr, right);
        root_fields->right = nullptr;
        registry_sort_allocator_00611a20();
        registry_sort_allocator_00611a20();
        mem_free_005cfccc(root);
    }
}

}

// === src/menus/view_registry_sort_allocator.cpp ===
namespace nr2003::menus {

void __cdecl cleanup_registry_sort_allocator_00611a50() {}

void* __cdecl registry_sort_allocator_00611a20() {
    auto& guard = *reinterpret_cast<volatile std::uint8_t*>(registry_sort_allocator_guard_00fae79d);
    auto flags = guard;
    if ((flags & 1u) == 0) {
        guard = flags | 1u;
        nr2003::core::register_exit_006c4f40(cleanup_registry_sort_allocator_00611a50);
    }
    return registry_sort_allocator_00fae780;
}

void __fastcall erase_registry_sort_node_00611990(RegistrySortTree* tree, void*, ResourceNodeBase* node) {
    struct Receivers { RegistrySortTree* tree; ResourceNodeBase* node; };
    volatile Receivers receivers{tree, node};
    auto* captured_tree = receivers.tree;
    auto* captured_node = receivers.node;
    if (!captured_node) return;
    auto* fields = static_cast<volatile ResourceNodeBase*>(captured_node);
    auto* left = fields->left;
    if (left) erase_registry_sort_node_00611990(captured_tree, nullptr, left);
    auto* right = fields->right;
    fields->left = nullptr;
    if (right) erase_registry_sort_node_00611990(captured_tree, nullptr, right);
    auto& guard = *reinterpret_cast<volatile std::uint8_t*>(registry_sort_allocator_guard_00fae79d);
    auto flags = guard;
    fields->right = nullptr;
    if ((flags & 1u) == 0) {
        guard = flags | 1u;
        nr2003::core::register_exit_006c4f40(cleanup_registry_sort_allocator_00611a50);
        flags = guard;
        if ((flags & 1u) == 0) {
            guard = flags | 1u;
            nr2003::core::register_exit_006c4f40(cleanup_registry_sort_allocator_00611a50);
        }
    }
    mem_free_005cfccc(captured_node);
    auto* state = static_cast<volatile RegistrySortTree*>(captured_tree);
    auto count = state->count;
    state->count = count - 1u;
}

}

// === src/menus/view_registry_sort_lookup.cpp ===
namespace nr2003::menus {

std::uint8_t __fastcall registry_sort_less_00611d40(const RegistrySortKey* key, void*, const RegistrySortKey* other) {
    auto* fields = static_cast<const volatile RegistrySortKey*>(key);
    auto* target = static_cast<const volatile RegistrySortKey*>(other);
    auto order = fields->order;
    auto other_order = target->order;
    if (order < other_order) return 1;
    if (order > other_order) return 0;
    auto sequence = fields->sequence;
    auto other_sequence = target->sequence;
    if (sequence < other_sequence) return 1;
    if (sequence > other_sequence) return 0;
    auto resource = reinterpret_cast<std::uintptr_t>(fields->resource);
    auto other_resource = reinterpret_cast<std::uintptr_t>(target->resource);
    return resource < other_resource;
}

ResourceNodeBase** __fastcall find_registry_sort_node_00611a60(RegistrySortTree* tree, void*, ResourceNodeBase** result, const RegistrySortKey* key) {
    auto* state = static_cast<volatile RegistrySortTree*>(tree);
    auto* current = state->sentinel.left;
    ResourceNodeBase* candidate = nullptr;
    if (current) {
        auto* target = static_cast<const volatile RegistrySortKey*>(key);
        auto order = target->order;
        do {
            auto* fields = static_cast<volatile RegistrySortNode*>(static_cast<void*>(current));
            auto current_order = fields->key.order;
            bool less = current_order < order;
            if (current_order == order) {
                auto sequence = fields->key.sequence;
                auto other_sequence = target->sequence;
                less = sequence < other_sequence;
                if (sequence == other_sequence) {
                    auto resource = reinterpret_cast<std::uintptr_t>(fields->key.resource);
                    auto other_resource = reinterpret_cast<std::uintptr_t>(target->resource);
                    less = resource < other_resource;
                }
            }
            if (less) current = fields->base.right;
            else {
                candidate = current;
                current = fields->base.left;
            }
        } while (current);
        if (candidate) {
            auto* fields = static_cast<volatile RegistrySortNode*>(static_cast<void*>(candidate));
            auto current_order = fields->key.order;
            bool less = order < current_order;
            if (order == current_order) {
                auto sequence = target->sequence;
                auto other_sequence = fields->key.sequence;
                less = sequence < other_sequence;
                if (sequence == other_sequence) {
                    auto resource = reinterpret_cast<std::uintptr_t>(target->resource);
                    auto other_resource = reinterpret_cast<std::uintptr_t>(fields->key.resource);
                    less = resource < other_resource;
                }
            }
            if (!less) {
                auto* output = *reinterpret_cast<ResourceNodeBase** volatile*>(&result);
                *output = candidate;
                return output;
            }
        }
    }
    auto* output = *reinterpret_cast<ResourceNodeBase** volatile*>(&result);
    *output = &tree->sentinel;
    return output;
}

}

// === src/menus/view_registry_sort_insert.cpp ===
namespace nr2003::menus {

ResourceNodeBase** __fastcall insert_registry_sort_node_00611af0(RegistrySortTree* tree, void*, ResourceNodeBase** result, const RegistrySortKey* key) {
    RegistrySortTree* volatile captured_tree = tree;
    auto* allocator_state = static_cast<std::uint8_t*>(registry_sort_allocator_00611a20());
    auto* allocator = reinterpret_cast<ResourceNodeAllocator*>(allocator_state + 0x1C);
    auto* allocation = static_cast<RegistrySortNode*>(allocator->allocate_0045baa0(0x1C, 1, node_allocation_name_0073473c));
    if (!allocation) {
        auto* output = *reinterpret_cast<ResourceNodeBase** volatile*>(&result);
        *output = &captured_tree->sentinel;
        return output;
    }
    auto* node = &allocation->base;
    initialize_node_base_0045b1f0(node);
    auto* state = static_cast<volatile RegistrySortTree*>(captured_tree);
    auto* source = static_cast<const volatile RegistrySortKey*>(*reinterpret_cast<const RegistrySortKey* volatile*>(&key));
    auto* current = state->sentinel.left;
    auto* fields = static_cast<volatile RegistrySortNode*>(allocation);
    fields->key.resource = source->resource;
    fields->key.order = source->order;
    fields->key.sequence = source->sequence;
    auto* moving = static_cast<volatile ResourceNodeBase*>(node);
    auto* parent = &captured_tree->sentinel;
    bool left = true;
    while (current) {
        parent = current;
        auto* comparison_key = *reinterpret_cast<const RegistrySortKey* volatile*>(&key);
        auto* current_key = &static_cast<RegistrySortNode*>(static_cast<void*>(current))->key;
        left = registry_sort_less_00611d40(comparison_key, nullptr, current_key) != 0;
        auto* current_fields = static_cast<volatile ResourceNodeBase*>(current);
        current = left ? current_fields->left : current_fields->right;
    }
    auto* link = &fields->base.parent;
    *link = parent;
    auto* parent_fields = static_cast<volatile ResourceNodeBase*>(parent);
    if (left) parent_fields->left = node;
    else parent_fields->right = node;
    fields->base.color = 1;
    auto* sentinel = &captured_tree->sentinel;
    parent = *link;
    while (parent != sentinel) {
        parent = *link;
        parent_fields = static_cast<volatile ResourceNodeBase*>(parent);
        if (parent_fields->color != 1) break;
        auto* grandparent = static_cast<volatile ResourceNodeBase*>(parent_fields->parent);
        if (parent == grandparent->left) {
            auto* uncle = static_cast<volatile ResourceNodeBase*>(grandparent->right);
            if (uncle && uncle->color == 1) {
                parent_fields->color = 0;
                uncle->color = 0;
                auto* reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                auto* reloaded_grandparent = static_cast<volatile ResourceNodeBase*>(reloaded_parent->parent);
                reloaded_grandparent->color = 1;
                reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                moving = static_cast<volatile ResourceNodeBase*>(reloaded_parent->parent);
            } else {
                if (moving == parent_fields->right) {
                    moving = parent_fields;
                    auto* pivot = static_cast<volatile ResourceNodeBase*>(moving->right);
                    moving->right = pivot->left;
                    auto* child = static_cast<volatile ResourceNodeBase*>(pivot->left);
                    if (child) child->parent = const_cast<ResourceNodeBase*>(moving);
                    pivot->parent = moving->parent;
                    link = &moving->parent;
                    auto* ancestor = static_cast<volatile ResourceNodeBase*>(*link);
                    if (moving == ancestor->left) ancestor->left = const_cast<ResourceNodeBase*>(pivot);
                    else ancestor->right = const_cast<ResourceNodeBase*>(pivot);
                    pivot->left = const_cast<ResourceNodeBase*>(moving);
                    *link = const_cast<ResourceNodeBase*>(pivot);
                }
                auto* reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                reloaded_parent->color = 0;
                reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                auto* ancestor = static_cast<volatile ResourceNodeBase*>(reloaded_parent->parent);
                ancestor->color = 1;
                reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                ancestor = static_cast<volatile ResourceNodeBase*>(reloaded_parent->parent);
                auto* pivot = static_cast<volatile ResourceNodeBase*>(ancestor->left);
                ancestor->left = pivot->right;
                auto* child = static_cast<volatile ResourceNodeBase*>(pivot->right);
                if (child) child->parent = const_cast<ResourceNodeBase*>(ancestor);
                pivot->parent = ancestor->parent;
                auto* upper = static_cast<volatile ResourceNodeBase*>(ancestor->parent);
                if (ancestor == upper->left) upper->left = const_cast<ResourceNodeBase*>(pivot);
                else upper->right = const_cast<ResourceNodeBase*>(pivot);
                pivot->right = const_cast<ResourceNodeBase*>(ancestor);
                ancestor->parent = const_cast<ResourceNodeBase*>(pivot);
            }
        } else {
            auto* uncle = static_cast<volatile ResourceNodeBase*>(grandparent->left);
            if (uncle && uncle->color == 1) {
                parent_fields->color = 0;
                uncle->color = 0;
                auto* reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                auto* reloaded_grandparent = static_cast<volatile ResourceNodeBase*>(reloaded_parent->parent);
                reloaded_grandparent->color = 1;
                reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                moving = static_cast<volatile ResourceNodeBase*>(reloaded_parent->parent);
            } else {
                if (moving == parent_fields->left) {
                    moving = parent_fields;
                    auto* pivot = static_cast<volatile ResourceNodeBase*>(moving->left);
                    moving->left = pivot->right;
                    auto* child = static_cast<volatile ResourceNodeBase*>(pivot->right);
                    if (child) child->parent = const_cast<ResourceNodeBase*>(moving);
                    pivot->parent = moving->parent;
                    link = &moving->parent;
                    auto* ancestor = static_cast<volatile ResourceNodeBase*>(*link);
                    if (moving == ancestor->left) ancestor->left = const_cast<ResourceNodeBase*>(pivot);
                    else ancestor->right = const_cast<ResourceNodeBase*>(pivot);
                    pivot->right = const_cast<ResourceNodeBase*>(moving);
                    *link = const_cast<ResourceNodeBase*>(pivot);
                }
                auto* reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                reloaded_parent->color = 0;
                reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                auto* ancestor = static_cast<volatile ResourceNodeBase*>(reloaded_parent->parent);
                ancestor->color = 1;
                reloaded_parent = static_cast<volatile ResourceNodeBase*>(*link);
                ancestor = static_cast<volatile ResourceNodeBase*>(reloaded_parent->parent);
                auto* pivot = static_cast<volatile ResourceNodeBase*>(ancestor->right);
                ancestor->right = pivot->left;
                auto* child = static_cast<volatile ResourceNodeBase*>(pivot->left);
                if (child) child->parent = const_cast<ResourceNodeBase*>(ancestor);
                pivot->parent = ancestor->parent;
                auto* upper = static_cast<volatile ResourceNodeBase*>(ancestor->parent);
                if (ancestor == upper->left) upper->left = const_cast<ResourceNodeBase*>(pivot);
                else upper->right = const_cast<ResourceNodeBase*>(pivot);
                pivot->left = const_cast<ResourceNodeBase*>(ancestor);
                ancestor->parent = const_cast<ResourceNodeBase*>(pivot);
            }
        }
        parent = moving->parent;
        link = &moving->parent;
    }
    auto* root = static_cast<volatile ResourceNodeBase*>(state->sentinel.left);
    root->color = 0;
    auto count = state->count;
    state->count = count + 1u;
    auto* output = *reinterpret_cast<ResourceNodeBase** volatile*>(&result);
    *output = node;
    return output;
}

}
