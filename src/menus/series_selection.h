#pragma once

#include <cstddef>
#include <cstdint>

namespace nr2003 {
namespace menus {

struct MenuControl {
    void** table;
};

#pragma pack(push, 1)
struct MenuTextControl {
    std::uint8_t unknown[0x1AE];
    MenuControl** target;
};

struct MainMenu {
    std::uint8_t base[0x44];
    MenuControl* background;
    void* background_resource;
    MenuControl* active_series_group;
    MenuTextControl* active_series_text;
    std::uint8_t available;
    std::int32_t selected;
    std::uint8_t byte_59;

    void __thiscall previous_series_00489400();
    void __thiscall next_series_00489430();
    void __thiscall select_series_00489460(std::int32_t index);
};
#pragma pack(pop)

static_assert(offsetof(MainMenu, background) == 0x44, "Background offset");
static_assert(offsetof(MainMenu, background_resource) == 0x48, "Resource offset");
static_assert(offsetof(MainMenu, active_series_group) == 0x4C, "Series group offset");
static_assert(offsetof(MainMenu, active_series_text) == 0x50, "Series text offset");
static_assert(offsetof(MainMenu, available) == 0x54, "Available byte offset");
static_assert(offsetof(MainMenu, selected) == 0x55, "Selected series offset");
static_assert(offsetof(MainMenu, byte_59) == 0x59, "Menu flag offset");
static_assert(offsetof(MenuTextControl, target) == 0x1AE, "Text target offset");

}
}
