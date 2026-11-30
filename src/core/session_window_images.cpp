#include "session_window_lifecycle.h"
#include "profile_series.h"
#include "graphics/main_image.h"
#include "menus/view_registry_finalizers.h"
#include "menus/view_manager_pump.h"

namespace nr2003::core {

const char session_layout_directory_007564dc[] = "layout";
const char session_loading_image_007564e4[] = "art\\loading_message.stp";
const char session_cursor_image_007564fc[] = "cursor_nrml.stp";
const char session_busy_image_0075650c[] = "cursor_busy.stp";

namespace {
void* volatile& image_slot(void** address) {
    return *reinterpret_cast<void* volatile*>(address);
}
}

// Main 0060E6B0..0060E7BC.
std::uint32_t __cdecl load_session_window_images_0060e6b0() {
    auto& cursor = image_slot(menus::registry_overlay_resources_00f72810);
    auto& busy = image_slot(menus::registry_overlay_resources_00f72810 + 1);
    auto& loading = image_slot(menus::registry_load_overlay_00f72880);
    cursor = nullptr;
    busy = nullptr;
    if (file_change_directory_005cfd14(file_home_directory_005cfd1a()) != 0 &&
        file_change_directory_005cfd14(session_layout_directory_007564dc) != 0) {
        void* image = nullptr;
        if (menus::load_named_stp_005d3a80(session_loading_image_007564e4, &image) == 1 &&
            menus::bind_bitmap_005d3930(image, menus::registry_load_overlay_00f72880)) {
            if (menus::load_named_stp_005d3a80(session_cursor_image_007564fc, &image) == 1 &&
                menus::bind_bitmap_005d3930(image, menus::registry_overlay_resources_00f72810)) {
                if (menus::load_named_stp_005d3a80(session_busy_image_0075650c, &image) == 1) {
                    if (menus::bind_bitmap_005d3930(image, menus::registry_overlay_resources_00f72810 + 1)) return 1;
                    busy = nullptr;
                }
                menus::pump_detail::invoke(cursor, 4);
                cursor = nullptr;
            }
            menus::pump_detail::invoke(loading, 4);
            loading = nullptr;
        }
    }
    cursor = nullptr;
    busy = nullptr;
    return 0;
}

// Main 0060E800..0060E843.
void __cdecl release_session_window_images_0060e800() {
    auto& cursor = image_slot(menus::registry_overlay_resources_00f72810);
    auto& busy = image_slot(menus::registry_overlay_resources_00f72810 + 1);
    auto& loading = image_slot(menus::registry_load_overlay_00f72880);
    if (auto* resource = cursor) menus::pump_detail::invoke(resource, 4);
    if (auto* resource = busy) menus::pump_detail::invoke(resource, 4);
    void* const overlay = loading;
    cursor = nullptr;
    busy = nullptr;
    if (overlay != nullptr) menus::pump_detail::invoke(overlay, 4);
    loading = nullptr;
}
}
