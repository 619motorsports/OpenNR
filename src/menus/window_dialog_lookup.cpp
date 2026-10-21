#include "window_dialogs.h"
#include "profile_layout.h"
#include "layout_multiline.h"

namespace nr2003::menus {
using pump_detail::field;
namespace {
void* find_control(void* session, const char* name) {
    auto* record = find_layout_record_0060e070(field<void*>(session, 0x29), name);
    return record ? field<void*>(record, 0x46D) : nullptr;
}
std::uint8_t find_kind(void* session, void** output, const char* name, std::uint32_t kind) {
    auto* control = find_control(session, name);
    if (control && layout_control_kind_00609e80(control, nullptr) == kind) {
        *output = control;
        return 1;
    }
    *output = nullptr;
    return 0;
}
}

// Main 005FBDD0..005FBE17. Callers consume AL only.
std::uint8_t __fastcall find_dialog_button_005fbdd0(void* session, void*, void** output, const char* name) {
    return find_kind(session, output, name, 1);
}

// Main 005FBEC0..005FBF2A retains each successive kind query.
std::uint8_t __fastcall find_dialog_action_005fbec0(void* session, void*, void** output, const char* name) {
    auto* control = find_control(session, name);
    if (control && (layout_control_kind_00609e80(control, nullptr) == 1 ||
        layout_control_kind_00609e80(control, nullptr) == 2 ||
        layout_control_kind_00609e80(control, nullptr) == 3 ||
        layout_control_kind_00609e80(control, nullptr) == 0)) {
        *output = control;
        return 1;
    }
    *output = nullptr;
    return 0;
}

// Main 005FBF30..005FBF77.
std::uint8_t __fastcall find_dialog_input_005fbf30(void* session, void*, void** output, const char* name) {
    return find_kind(session, output, name, 4);
}

// Main 005FBF80..005FBFC7.
std::uint8_t __fastcall find_dialog_title_005fbf80(void* session, void*, void** output, const char* name) {
    return find_kind(session, output, name, 5);
}

// Main 005FC020..005FC067.
std::uint8_t __fastcall find_dialog_message_005fc020(void* session, void*, void** output, const char* name) {
    return find_kind(session, output, name, 8);
}

// Main 005FC260..005FC2A7.
std::uint8_t __fastcall find_dialog_file_list_005fc260(void* session, void*, void** output, const char* name) {
    return find_kind(session, output, name, 15);
}
}
