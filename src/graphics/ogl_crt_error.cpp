#include "ogl_crt_error.h"

namespace nr::graphics {

// rend_ogl.dll 1005A5BA, 48 bytes.
void __cdecl ogl_amsg_exit_1005a5ba(std::int32_t code) {
    if (ogl_error_mode_1017a9d4 == 1 ||
        (ogl_error_mode_1017a9d4 == 0 && ogl_application_type_1017a9d8 == 1))
        ogl_error_banner_1005f528();
    ogl_write_runtime_error_1005f561(static_cast<std::uint32_t>(code));
    ogl_error_exit_100727f0(255);
    __assume(0);
}

// rend_ogl.dll 1005F528, 57 bytes.
void __cdecl ogl_error_banner_1005f528() {
    if (ogl_error_mode_1017a9d4 == 1 ||
        (ogl_error_mode_1017a9d4 == 0 && ogl_application_type_1017a9d8 == 1)) {
        ogl_write_runtime_error_1005f561(252);
        if (ogl_error_hook_1017ab50) ogl_error_hook_1017ab50();
        ogl_write_runtime_error_1005f561(255);
    }
}

// rend_ogl.dll 1005F561, 339 bytes.
void __cdecl ogl_write_runtime_error_1005f561(std::uint32_t code) {
    unsigned index = 0;
    do {
        if (code == ogl_error_messages_10072e38[index].code) break;
        ++index;
    } while (index < 18);
    const auto selected_code = index == 18 ? static_cast<std::uint32_t>(ogl_double_descriptor_10072ec8.fields[0]) :
        ogl_error_messages_10072e38[index].code;
    if (code != selected_code) return;
    // The original final comparison reaches adjacent conversion parameters.
    const auto message = [index]() -> const char* {
        return index == 18 ? reinterpret_cast<const char*>(static_cast<std::uint32_t>(ogl_double_descriptor_10072ec8.fields[1])) :
            ogl_error_messages_10072e38[index].message;
    };
    if (ogl_error_mode_1017a9d4 == 1 ||
        (ogl_error_mode_1017a9d4 == 0 && ogl_application_type_1017a9d8 == 1)) {
        const auto length = ogl_strlen_1005d2d0(message());
        const auto buffer = message();
        const auto handle = GetStdHandle(STD_ERROR_HANDLE);
        WriteFile(handle, buffer, length, reinterpret_cast<DWORD*>(&code), nullptr);
    } else if (code != 252) {
        char path[260];
        char text[160];
        if (!GetModuleFileNameA(nullptr, path, 260))
            ogl_strcpy_1005fed0(path, ogl_unknown_program_10067978);
        char* displayed = path;
        if (ogl_strlen_1005d2d0(path) + 1 > 60) {
            displayed = path + ogl_strlen_1005d2d0(path) - 59;
            ogl_strncpy_10059c00(displayed, ogl_ellipsis_10067974, 3);
        }
        ogl_strcpy_1005fed0(text, ogl_error_prefix_10067958);
        ogl_strcat_1005fee0(text, displayed);
        ogl_strcat_1005fee0(text, ogl_error_separator_10067954);
        ogl_strcat_1005fee0(text, message());
        ogl_runtime_message_box_100631ab(text, ogl_runtime_title_1006792c, 0x12010);
    }
}

// rend_ogl.dll 100631AB, 137 bytes.
int __cdecl ogl_runtime_message_box_100631ab(const char* text, const char* title, std::uint32_t flags) {
    if (!ogl_message_box_1017ab68) {
        const auto module = LoadLibraryA(ogl_user32_name_100679ec);
        if (!module) return 0;
        ogl_message_box_1017ab68 = reinterpret_cast<OglMessageBox>(GetProcAddress(module, ogl_message_box_name_100679e0));
        if (!ogl_message_box_1017ab68) return 0;
        ogl_active_window_1017ab6c = reinterpret_cast<OglActiveWindow>(GetProcAddress(module, ogl_window_name_100679d0));
        ogl_active_popup_1017ab70 = reinterpret_cast<OglActivePopup>(GetProcAddress(module, ogl_popup_name_100679bc));
    }
    HWND owner = nullptr;
    if (ogl_active_window_1017ab6c) {
        owner = ogl_active_window_1017ab6c();
        if (owner && ogl_active_popup_1017ab70) owner = ogl_active_popup_1017ab70(owner);
    }
    return ogl_message_box_1017ab68(owner, text, title, flags);
}

}
