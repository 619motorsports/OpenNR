#include "series_selection.h"

#include "core/series_flag.h"

#include <cstdio>

namespace nr2003 {
namespace menus {

// These original dependencies still require their source bodies.
void __cdecl change_profile_series_00445150(const char* directory);
struct ResourceManager {
    void __thiscall release_00612950(void* resource);
    void* __thiscall load_00612160(const char* directory, const char* name);
};
ResourceManager* __cdecl resource_manager_00611db0();
extern char path_initial_byte_008c5c58;

void __thiscall MainMenu::previous_series_00489400() {
    const std::int32_t current = selected;
    if (current != -1) {
        const auto numerator = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(core::series_count_0056c030()) - 1u +
            static_cast<std::uint32_t>(current));
        select_series_00489460(numerator % core::series_count_0056c030());
    }
}

void __thiscall MainMenu::next_series_00489430() {
    const std::int32_t current = selected;
    if (current != -1) {
        const std::int32_t count = core::series_count_0056c030();
        const auto numerator = static_cast<std::int32_t>(static_cast<std::uint32_t>(current) + 1u);
        select_series_00489460(numerator % count);
    }
}

void __thiscall MainMenu::select_series_00489460(std::int32_t index) {
    if (index != selected) {
        change_profile_series_00445150(core::series_directory_0056c0c0(index));
        MenuTextControl* text = active_series_text;
        if (text != nullptr) {
            const char* name = core::series_given_name_0056c090(index);
            MenuControl* target = *text->target;
            if (target != nullptr) {
                using SetText = void (__thiscall*)(MenuControl*, const char*);
                reinterpret_cast<SetText>(target->table[0x6C / 4])(target, name);
            }
        }
        MenuControl* control = background;
        if (control != nullptr) {
            void* old_resource = background_resource;
            if (old_resource != nullptr) {
                resource_manager_00611db0()->release_00612950(old_resource);
                background_resource = nullptr;
            }
            char directory[0x404] = {};
            directory[0] = path_initial_byte_008c5c58;
            char name[] = "mainback.stp";
            const char* series_directory = core::series_directory_0056c0c0(index);
            const char* root = core::series_root_0056c020();
            std::sprintf(directory, "%s\\%s", root, series_directory);
            background_resource = resource_manager_00611db0()->load_00612160(directory, name);
            using SetBackground = void (__thiscall*)(MenuControl*, void*);
            reinterpret_cast<SetBackground>(control->table[0x80 / 4])(control, background_resource);
        }
    }
    selected = index;
}

}
}
