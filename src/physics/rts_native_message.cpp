#include "rts_profile_native_error.h"

namespace nr::physics {

// rts.dll 0x10021c64, 137 bytes (__crtMessageBoxA).
std::int32_t __cdecl rts_crtMessageBoxA(const char* text, const char* caption, std::uint32_t flags) {
    if (rts_message_box_10058dc8 == nullptr) {
        const HMODULE module = LoadLibraryA(rts_user_library_10026090);
        if (module == nullptr) {
            return 0;
        }
        rts_message_box_10058dc8 = GetProcAddress(module, rts_message_api_name_10026084);
        if (rts_message_box_10058dc8 == nullptr) {
            return 0;
        }
        rts_active_window_10058dcc = GetProcAddress(module, rts_active_api_name_10026074);
        rts_last_active_popup_10058dd0 = GetProcAddress(module, rts_popup_api_name_10026060);
    }
    HWND window = nullptr;
    if (rts_active_window_10058dcc != nullptr) {
        window = reinterpret_cast<HWND (WINAPI*)()>(rts_active_window_10058dcc)();
        if (window != nullptr && rts_last_active_popup_10058dd0 != nullptr) {
            window = reinterpret_cast<HWND (WINAPI*)(HWND)>(rts_last_active_popup_10058dd0)(window);
        }
    }
    return reinterpret_cast<int (WINAPI*)(HWND, LPCSTR, LPCSTR, UINT)>(rts_message_box_10058dc8)(
        window, text, caption, flags);
}

void rts_write_message(std::int32_t& error) {
    std::uint32_t index = 0;
    while (index < 18 && error != rts_runtime_messages_1002ce90[index].number) {
        ++index;
    }
    // Original final comparison reads the adjacent old-region owner when no entry matches.
    const std::int32_t number = index == 18
        ? static_cast<std::int32_t>(rts_profile_old_region_1002cf20[0])
        : rts_runtime_messages_1002ce90[index].number;
    if (error != number) {
        return;
    }
    const char* message = index == 18
        ? reinterpret_cast<const char*>(rts_profile_old_region_1002cf20[1])
        : rts_runtime_messages_1002ce90[index].text;
    if (rts_error_mode_10058b54 == 1 ||
        (rts_error_mode_10058b54 == 0 && rts_application_type_10058b58 == 1)) {
        const DWORD length = rts_strlen(message);
        WriteFile(GetStdHandle(STD_ERROR_HANDLE), message, length,
                  reinterpret_cast<DWORD*>(&error), nullptr);
        return;
    }
    if (error == 252) {
        return;
    }
    char filename[260];
    char buffer[160];
    if (GetModuleFileNameA(nullptr, filename, 260) == 0) {
        rts_strcpy(filename, rts_runtime_unknown_program_10025998);
    }
    char* program = filename;
    if (rts_strlen(filename) + 1 > 60) {
        program = filename + rts_strlen(filename) - 59;
        rts_strncpy(program, rts_runtime_ellipsis_10025994, 3);
    }
    rts_strcpy(buffer, rts_runtime_prefix_10025978);
    rts_strcat(buffer, program);
    rts_strcat(buffer, rts_runtime_separator_10025974);
    rts_strcat(buffer, message);
    rts_crtMessageBoxA(buffer, rts_runtime_title_1002594c, 0x12010);
}

// RTS 1001C876. WriteFile can replace the copied message number.
void __cdecl rts_NMSG_WRITE(std::int32_t error) {
    rts_write_message(error);
}

}
