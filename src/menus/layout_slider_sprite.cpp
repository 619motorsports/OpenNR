#include "layout_slider.h"
#include "application_profile.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
using pump_detail::field;
namespace {
__declspec(naked) void* __cdecl load_slider_bitmap(const char*) {
    __asm {
        push dword ptr [esp+4]
        call resource_manager_00611db0
        mov ecx, eax
        call load_bitmap_name_00611f50
        _emit 0xc3
    }
}
__declspec(naked) void __cdecl release_slider_resource(void*) {
    __asm {
        push dword ptr [esp+4]
        call resource_manager_00611db0
        mov ecx, eax
        call ResourceManager::release_00612950
        _emit 0xc3
    }
}
}
__declspec(noinline) void* __fastcall initialize_slider_sprite_005fdf70(void* sprite, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* original = sprite;
    const auto height = incoming[3];
    const auto y = incoming[1];
    const auto width = incoming[2];
    const auto x = incoming[0];
    initialize_view_resource_base_00614fd0(original, nullptr, x, y, width, height, 0, 0);
    auto* first_name = reinterpret_cast<const char*>(incoming[4]);
    const auto orientation = incoming[7];
    field<void* const*>(original, 0) = layout_slider_sprite_table_006f9138;
    field<std::uint32_t>(original, 0x4b) = 0;
    field<std::uint32_t>(original, 0x55) = orientation;
    field<std::uint8_t>(original, 0x53) = 0;
    field<std::uint8_t>(original, 0x54) = 1;
    field<std::uint32_t>(original, 0x47) = 0;
    field<void*>(original, 0x65) = nullptr;
    auto* first = load_slider_bitmap(first_name);
    auto* second_name = reinterpret_cast<const char*>(incoming[5]);
    field<void*>(original, 0x59) = first;
    auto* second = load_slider_bitmap(second_name);
    auto* third_name = reinterpret_cast<const char*>(incoming[6]);
    field<void*>(original, 0x5d) = second;
    auto* third = load_slider_bitmap(third_name);
    field<void*>(original, 0x61) = third;
    if (first && second && third) {
        auto* bitmap = field<void*>(third, 0xc);
        if (!store_profile_bitmap_0061aa20(const_cast<void**>(&field<void*>(original, 0x65)), bitmap, 0, 0, 1, 1)) return original;
        const auto horizontal = field<std::uint32_t>(original, 0x55);
        auto* current_second = field<void*>(original, 0x5d);
        auto* current_first = field<void*>(original, 0x59);
        field<std::uint8_t>(original, 0x3e) = 1;
        auto* second_bitmap = field<void*>(current_second, 0xc);
        auto* first_bitmap = field<void*>(current_first, 0xc);
        field<std::uint8_t>(original, 0x53) = 0;
        auto dimension = horizontal ? bitmap_height_0061a8d0 : bitmap_width_0061a8c0;
        auto maximum = static_cast<std::int32_t>(dimension(second_bitmap));
        const auto first_size = static_cast<std::int32_t>(dimension(first_bitmap));
        if (first_size > maximum) maximum = first_size;
        const auto third_size = static_cast<std::int32_t>(dimension(field<void*>(field<void*>(original, 0x61), 0xc)));
        if (third_size > maximum) maximum = third_size;
        auto* final_bitmap = field<void*>(current_first, 0xc);
        if (horizontal) {
            const auto extent = bitmap_width_0061a8c0(final_bitmap);
            const auto final_width = incoming[2];
            field<std::uint32_t>(original, 0x4f) = extent;
            resize_slider_sprite_005fe130(original, nullptr, final_width, maximum);
        } else {
            const auto extent = bitmap_height_0061a8d0(final_bitmap);
            const auto final_height = incoming[3];
            field<std::uint32_t>(original, 0x4f) = extent;
            resize_slider_sprite_005fe130(original, nullptr, maximum, final_height);
        }
        return original;
    }
    if (first) release_slider_resource(first);
    if (second) release_slider_resource(second);
    if (third) release_slider_resource(third);
    field<void*>(original, 0x59) = nullptr;
    field<void*>(original, 0x5d) = nullptr;
    field<void*>(original, 0x61) = nullptr;
    return original;
}
__declspec(noinline) void __fastcall dispose_slider_sprite_005fe1b0(void* sprite, void*) {
    auto* original = sprite;
    auto* bitmap = field<void*>(original, 0x65);
    field<void* const*>(original, 0) = layout_slider_sprite_table_006f9138;
    if (bitmap) release_slider_bitmap_0061aa10(reinterpret_cast<std::uintptr_t>(bitmap));
    auto* third = field<void*>(original, 0x61);
    if (third) release_slider_resource(third);
    auto* second = field<void*>(original, 0x5d);
    if (second) release_slider_resource(second);
    auto* first = field<void*>(original, 0x59);
    if (first) release_slider_resource(first);
    dispose_view_resource_base_00615080(original, nullptr);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
