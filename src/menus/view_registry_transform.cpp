#include "view_registry_update.h"
#include "view_registry_geometry.h"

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
