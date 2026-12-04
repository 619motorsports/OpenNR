#include "application.h"
#include "command_line.h"
#include "crt_formatted_output.h"

#include <shellapi.h>
#include <cstring>

namespace nr2003::core {

std::int32_t show_mode_00755504 = 1;

HWND __cdecl main_window_005f50b0() { return application_state_00f6e8c8.window; }
HINSTANCE __cdecl application_instance_005f50c0() { return application_state_00f6e8c8.instance; }
std::int32_t __cdecl show_mode_005f50d0() { return show_mode_00755504; }
bool __cdecl launch_requested_005f5110() { return application_state_00f6e8c8.launch_path[0] != '\0'; }

namespace {

bool is_discontinued_sierra_updater(const char* path) {
    if (!path || path[0] == '\0') return true;
    const char* name = path;
    for (const char* p = path; *p != '\0'; ++p) {
        if (*p == '\\' || *p == '/') name = p + 1;
    }
    constexpr char prefix[] = "sierraup";
    for (std::size_t i = 0; i < sizeof(prefix) - 1; ++i) {
        const char ch = name[i];
        const char lower = (ch >= 'A' && ch <= 'Z') ? static_cast<char>(ch - 'A' + 'a') : ch;
        if (lower != prefix[i]) return false;
    }
    return true;
}

} // namespace

void __cdecl request_launch_005f5120(const char* path, const char* arguments, std::int32_t mode) {
    if (is_discontinued_sierra_updater(path)) return;
    auto& state = application_state_00f6e8c8;
    std::strncpy(state.launch_path, path, 0x104);
    state.launch_path[0x104] = '\0';
    if (mode == 1) {
        state.shell_launch = mode;
        state.launch_arguments[0] = '\0';
    }
    else {
        std::strncpy(state.launch_arguments, arguments, 0x104);
        state.shell_launch = mode;
        state.unknown_00f6eadc = 0;
    }
}

void __cdecl disable_screensaver_005f5470() {
    application_state_00f6e8c8.screensaver_was_active = 0;
    int active;
    SystemParametersInfoA(0x10, 0, &active, 0);
    if (active != 0) {
        application_state_00f6e8c8.screensaver_was_active = 1;
        SystemParametersInfoA(0x11, 0, nullptr, 2);
    }
}

void __cdecl restore_screensaver_005f54b0() {
    if (application_state_00f6e8c8.screensaver_was_active != 0) SystemParametersInfoA(0x11, 1, nullptr, 2);
}

void __cdecl launch_process_005f5390() {
    auto& state = application_state_00f6e8c8;
    STARTUPINFOA startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    char error[0x400];
    if (state.shell_launch == 0) {
        if (!CreateProcessA(state.launch_path, state.launch_arguments, nullptr, nullptr, FALSE, 0, nullptr, nullptr, &startup, &process)) {
            format_006c4f81(error, "Error starting %s", state.launch_path);
            MessageBoxA(nullptr, error, "Error", 0x10);
        }
    } else if (reinterpret_cast<std::intptr_t>(ShellExecuteA(nullptr, nullptr, state.launch_path, nullptr, nullptr, 10)) < 33) {
        format_006c4f81(error, "Error ShellExecute()ing <%s>", state.launch_path);
        MessageBoxA(nullptr, error, "Error", 0x10);
    }
}

LRESULT CALLBACK window_procedure_005f54d0(HWND window, UINT message, WPARAM word, LPARAM parameter) {
    switch (message) {
    case WM_PAINT: {
        RECT rectangle;
        if (GetUpdateRect(window, &rectangle, FALSE)) {
            PAINTSTRUCT paint;
            BeginPaint(window, &paint);
            EndPaint(window, &paint);
        }
        return 0;
    }
    case WM_CREATE:
        SetWindowLongA(window, GWL_USERDATA, 0);
        return 0;
    case WM_DESTROY:
        if ((GetWindowLongA(window, GWL_STYLE) & 0x40000000) == 0) return 0;
        PostQuitMessage(0);
        break;
    case WM_NCDESTROY:
        break;
    case WM_SYSCOMMAND:
        if ((word & 0xFFF0) == 0xF140 || (word & 0xFFF0) == 0xF170) return 0;
        return DefWindowProcA(window, message, word, parameter);
    default:
        return DefWindowProcA(window, message, word, parameter);
    }
    const auto procedure = reinterpret_cast<LONG_PTR>(window_procedure_005f54d0);
    if (GetWindowLongA(window, GWL_WNDPROC) != procedure) SetWindowLongA(window, GWL_WNDPROC, procedure);
    application_state_00f6e8c8.window = nullptr;
    return 0;
}

std::uint32_t __stdcall win_main_005f5180(HINSTANCE instance, HINSTANCE, LPSTR, int show) {
    auto& state = application_state_00f6e8c8;
    show_mode_00755504 = show;
    state.launch_path[0] = '\0';
    state.launch_arguments[0] = '\0';
    state.instance = instance;
    char* command = GetCommandLineA();
    WNDCLASSA window_class{};
    window_class.style = 3;
    window_class.lpfnWndProc = window_procedure_005f54d0;
    window_class.hInstance = instance;
    window_class.hCursor = LoadCursorA(nullptr, MAKEINTRESOURCEA(0x7F00));
    window_class.hbrBackground = static_cast<HBRUSH>(GetStockObject(4));
    window_class.lpszClassName = "PapyWin";
    std::uint32_t result = 0;
    if (RegisterClassA(&window_class) == 0) {
        MessageBoxA(nullptr, "RegisterClass failed", "WinMain", 0);
        result = 0xFF;
    } else {
        state.window = CreateWindowExA(0x40000, "PapyWin", "Papyrus Window", 0x86000000, 0, 0, 640, 480, nullptr, nullptr, instance, nullptr);
        if (state.window == nullptr) {
            MessageBoxA(nullptr, "CreateWindow failed", "WinMain", 0);
            result = 0xFE;
        } else {
            SetActiveWindow(state.window);
            disable_screensaver_005f5470();
            if (rts_begin_006c3938(command, &state.window, false) != 0) {
                CommandLine arguments;
                split_command_line_005f5277(command, arguments);
                result = game_main_0043e5a0(arguments.count, arguments.arguments);
                rts_end_006c3932();
                HWND window = main_window_005f50b0();
                if (window != nullptr && IsWindow(window)) DestroyWindow(window);
            }
            restore_screensaver_005f54b0();
        }
    }
    if (launch_requested_005f5110()) launch_process_005f5390();
    else InvalidateRect(nullptr, nullptr, FALSE);
    return result;
}

}
