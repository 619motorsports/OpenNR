#include "../platform/msvc_alias.h"
#include "menus/layout_controls.h"
#include "core/series_profiles.h"

#include <cstdint>

#if defined(_WIN32) && (!defined(__clang__) || !defined(_M_IX86))
#error This native stack-home owner requires Clang i386.
#endif
#if defined(_WIN32) && (!__has_builtin(__builtin_dwarf_cfa))
#error The compiler must provide the genuine canonical frame address.
#endif

namespace nr2003::menus {
namespace {
typedef std::uint32_t StackWord __attribute__((__may_alias__));
NR_ASSERT_LAYOUT_32((sizeof(StackWord) == 4 && sizeof(void*) == 4), "");
}

// Main 005FA970: keep the caller's source word as the scan destination.
__declspec(noinline) void* __cdecl parse_layout_color_005fa970(void*, const char*) {
    const auto arguments = reinterpret_cast<std::uintptr_t>(__builtin_dwarf_cfa());
    auto* const source_home = reinterpret_cast<volatile StackWord*>(arguments + 4u);
    const auto* const input = reinterpret_cast<const char*>(*source_home);
    std::uint32_t color = 0;
    std::uint8_t alpha = 0x0f;
    if (input && *reinterpret_cast<const volatile unsigned char*>(input) != 0) {
        core::scan_006c4ac9(input, layout_color_format_00755e44,
                          const_cast<StackWord*>(source_home));
        color = *source_home;
        alpha = static_cast<std::uint8_t>(color << 4);
    }

    const auto output = *reinterpret_cast<const volatile StackWord*>(arguments);
    *reinterpret_cast<volatile std::uint8_t*>(output + 3u) = alpha;
    *reinterpret_cast<volatile std::uint8_t*>(output) = static_cast<std::uint8_t>(color >> 8);
    *reinterpret_cast<volatile std::uint8_t*>(output + 1u) = static_cast<std::uint8_t>(color >> 16);
    *reinterpret_cast<volatile std::uint8_t*>(output + 2u) = static_cast<std::uint8_t>(color >> 24);
    return reinterpret_cast<void*>(output);
}

// Main 00486B00: four caller words, ECX receiver, RET 10h.
__declspec(noinline) void* __thiscall LayoutRectangleView::initialize_layout_rectangle_00486b00(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    auto* const arguments = static_cast<const volatile StackWord*>(__builtin_dwarf_cfa());
    const auto output = reinterpret_cast<std::uintptr_t>(this);
    const auto top = arguments[1];
    const auto left = arguments[0];
    *reinterpret_cast<volatile StackWord*>(output) = left;
    const auto right = arguments[2];
    *reinterpret_cast<volatile StackWord*>(output + 4u) = top;
    const auto bottom = arguments[3];
    *reinterpret_cast<volatile StackWord*>(output + 8u) = right;
    *reinterpret_cast<volatile StackWord*>(output + 12u) = bottom;
    return this;
}
} // namespace nr2003::menus
