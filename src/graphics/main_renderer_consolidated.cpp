#include "ogl_gamma_control.h"
#include "../menus/bff_input.h"
#include "ogl_convex_region.h"
#include <intrin.h>
#include "ogl_texture_dimensions.h"
#include "ogl_texture_budget.h"
#include "ogl_basic_adapter.h"
#include "ogl_noise_overlay.h"
#include "../menus/view_registry_renderer.h"
#include "menus/view_registry_geometry.h"
#include "graphics/main_renderer.h"
#include "ogl_configuration_filter.h"
#include "menus/bff_input.h"
#include "main_renderer.h"

// === src/graphics/main_renderer_gamma.cpp ===
namespace nr2003::menus {
// NR2003.exe 005D4F10, 20 bytes.
std::uint32_t __cdecl set_renderer_gamma_005d4f10(std::uint32_t value) {
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto table = *static_cast<void***>(renderer);
    using Set = std::uint32_t (__thiscall*)(void*, std::uint32_t);
    return reinterpret_cast<Set>(table[0x168 / 4])(renderer, value);
}
// NR2003.exe 005D4F30, 14 bytes.
double __cdecl get_renderer_gamma_005d4f30() {
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto table = *static_cast<void***>(renderer);
    using Get = double (__thiscall*)(void*);
    return reinterpret_cast<Get>(table[0x164 / 4])(renderer);
}
// NR2003.exe 005D4F40, 20 bytes.
std::uint32_t __cdecl set_renderer_brightness_005d4f40(std::uint32_t value) {
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto table = *static_cast<void***>(renderer);
    using Set = std::uint32_t (__thiscall*)(void*, std::uint32_t);
    return reinterpret_cast<Set>(table[0x170 / 4])(renderer, value);
}
// NR2003.exe 005D4F60, 14 bytes.
double __cdecl get_renderer_brightness_005d4f60() {
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto table = *static_cast<void***>(renderer);
    using Get = double (__thiscall*)(void*);
    return reinterpret_cast<Get>(table[0x16c / 4])(renderer);
}
}

// === src/graphics/main_renderer_convex_region.cpp ===
namespace nr2003::menus {
#pragma runtime_checks("", off)
// Main 005D4460..005D4473. Retain the receiver capture and complete result.
std::uint32_t __cdecl create_renderer_convex_region_005d4460(void**) {
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto* const homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto output = homes[0];
    const auto table = *reinterpret_cast<const volatile std::uint32_t*>(renderer);
    using Create = std::uint32_t (__fastcall*)(void*, std::uint32_t, std::uint32_t);
    const auto method = *reinterpret_cast<const volatile std::uint32_t*>(table + 0x90u);
    return reinterpret_cast<Create>(method)(renderer, output, output);
}
#pragma runtime_checks("", restore)
}
#pragma runtime_checks("", restore)

// === src/graphics/main_renderer_texture_dimensions.cpp ===
namespace nr2003::menus {
#pragma runtime_checks("", off)
// Main 005D5160..005D5178. Height precedes the receiver and width reads.
std::uint32_t __cdecl set_renderer_texture_dimensions_005d5160(std::uint32_t, std::uint32_t) {
    const auto* const homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto height = homes[1];
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto width = homes[0];
    const auto table = *reinterpret_cast<const volatile std::uint32_t*>(renderer);
    using Set = std::uint32_t (__fastcall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    const auto method = *reinterpret_cast<const volatile std::uint32_t*>(table + 0x1c8u);
    return reinterpret_cast<Set>(method)(renderer, width, width, height);
}

// Main 005D5180..005D5193. Retain the complete virtual result.
std::uint32_t __cdecl set_renderer_texture_quantum_005d5180(std::uint32_t) {
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto* const homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto requested = homes[0];
    const auto table = *reinterpret_cast<const volatile std::uint32_t*>(renderer);
    using Set = std::uint32_t (__fastcall*)(void*, std::uint32_t, std::uint32_t);
    const auto method = *reinterpret_cast<const volatile std::uint32_t*>(table + 0x1ccu);
    return reinterpret_cast<Set>(method)(renderer, requested, requested);
}
#pragma runtime_checks("", restore)
}
#pragma runtime_checks("", restore)

// === src/graphics/main_renderer_texture_budget.cpp ===
namespace nr2003::menus {
// Main 005D34D0..005D34E8.
void __cdecl set_renderer_texture_budget_005d34d0(double value) {
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto table = *static_cast<void***>(renderer);
    using Set = void (__thiscall*)(void*, double);
    reinterpret_cast<Set>(table[0xb0 / 4])(renderer, value);
}
// Main 005D34F0..005D34FD.
double __cdecl get_renderer_texture_budget_005d34f0() {
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto table = *static_cast<void***>(renderer);
    using Get = double (__thiscall*)(void*);
    return reinterpret_cast<Get>(table[0xb4 / 4])(renderer);
}
// Main 005D3500..005D350D.
double __cdecl query_renderer_texture_budget_005d3500() {
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto table = *static_cast<void***>(renderer);
    using Query = double (__thiscall*)(void*);
    return reinterpret_cast<Query>(table[0xb8 / 4])(renderer);
}
}

// === src/graphics/main_renderer_basic_adapter.cpp ===
namespace nr2003::menus {
// Main 005D3580..005D359C.
std::uint32_t __cdecl create_renderer_basic_adapter_005d3580(void** output) {
    *output = nullptr;
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto table = *static_cast<void***>(renderer);
    using Create = std::uint32_t (__thiscall*)(void*, void**);
    return reinterpret_cast<Create>(table[0x34 / 4])(renderer, output) == 1u ? 1u : 0u;
}
}

// === src/graphics/main_renderer_noise_overlay.cpp ===
namespace nr2003::menus {
// NR2003.exe 005D42B0..005D433C.
void __cdecl draw_renderer_noise_overlay_005d42b0(
    std::uint32_t x, std::uint32_t y, std::uint32_t width, std::uint32_t height) {
    using Word = std::uint32_t;
    const Word enabled = *reinterpret_cast<volatile Word*>(registry_renderer_bounds_enabled_00f5e860);
    if (enabled && width == *reinterpret_cast<volatile Word*>(registry_renderer_extent_00f5e864)) {
        auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
        auto* table = *reinterpret_cast<const volatile Word* volatile*>(receiver);
        width = *reinterpret_cast<volatile Word*>(registry_renderer_width_00f5e868);
        Word queried_x = 0, queried_y = 0, queried_width = 0, queried_height = width;
        x = 0;
        using Query = void (__thiscall*)(void*, Word*, Word*, Word*, Word*);
        reinterpret_cast<Query>(table[4])(receiver, &queried_x, &queried_y, &queried_width, &queried_height);
        set_registry_renderer_bounds_005d43c0(0, queried_y, width, queried_height);
        set_registry_renderer_viewport_005d4380(0, 0, width, queried_height);
    }
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const volatile Word* volatile*>(receiver);
    using Draw = void (__thiscall*)(void*, Word, Word, Word, Word);
    reinterpret_cast<Draw>(table[34])(receiver, x, y, width, height);
}
}

// === src/graphics/main_renderer_surface.cpp ===
namespace nr2003::menus {

// NR2003.exe 005D35F0.
void* __cdecl get_renderer_surface_005d35f0() {
    return renderer_surface_00f5e85c;
}

}

// === src/graphics/main_renderer_configuration.cpp ===
namespace nr2003::menus {
// NR2003.exe 005D44A0..005D44B3. The renderer is captured before its argument word.
#pragma runtime_checks("", off)
std::uint32_t __cdecl apply_renderer_draw_settings_005d44a0(const void*) {
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto* const homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto settings = homes[0];
    const auto table = *reinterpret_cast<const volatile std::uint32_t*>(renderer);
    using Apply = std::uint32_t (__fastcall*)(void*, std::uint32_t, std::uint32_t);
    const auto method = *reinterpret_cast<const volatile std::uint32_t*>(table + 0xa8u);
    return reinterpret_cast<Apply>(method)(renderer, settings, settings);
}
#pragma runtime_checks("", restore)

// NR2003.exe 005D44C0..005D44CD.
const std::uint32_t* __cdecl get_renderer_draw_settings_005d44c0() {
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto table = *static_cast<void***>(renderer);
    using Get = const std::uint32_t* (__thiscall*)(void*);
    return reinterpret_cast<Get>(table[0xac / 4])(renderer);
}
}

// === src/graphics/main_renderer_texture_warmup.cpp ===
namespace nr2003::menus {
// NR2003.exe 005D4510..005D4522.
void __cdecl warm_renderer_textures_005d4510() {
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    if (renderer == nullptr) return;
    const auto table = *static_cast<void***>(renderer);
    using Warm = void (__thiscall*)(void*);
    reinterpret_cast<Warm>(table[0x108 / 4])(renderer);
}
}
