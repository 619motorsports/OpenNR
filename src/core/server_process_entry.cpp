#include "application.h"
#include "runtime/rts_startup.h"

#include <shellapi.h>

namespace nr2003::server {

using CrtCallback = void (__cdecl*)();

extern std::uint32_t crt_os_build_00f9e270;
extern std::uint32_t crt_os_version_00f9e274;
extern std::uint32_t crt_os_major_00f9e278;
extern std::uint32_t crt_os_minor_00f9e27c;
extern char* crt_command_line_00faed14;
extern char* crt_environment_block_00f9e260;
extern CrtCallback crt_optional_initializer_0075bc08;
extern CrtCallback crt_c_initializers_0071d7b4[6];
extern CrtCallback crt_cpp_initializers_0071a000[3564];

std::int32_t __cdecl crt_initialize_heap_006d0a35(std::int32_t);
std::int32_t __cdecl initialize_thread_tls_006cf584();
void __cdecl initialize_crt_descriptors_006d06b0();
char* __cdecl crt_get_environment_006d057e();
char* __cdecl crt_argument_tail_006d0220();
void __cdecl crt_initialize_arguments_006d0331();
void __cdecl crt_initialize_environment_006d0278();
void __cdecl crt_run_table_006c76c6(CrtCallback*, CrtCallback*);
void __cdecl crt_fatal_exit_006c623d(volatile std::int32_t);
void __cdecl crt_normal_exit_006c75cf(std::int32_t);
std::int32_t __cdecl crt_exception_filter_006d00a8(DWORD, EXCEPTION_POINTERS*);
void __cdecl crt_immediate_exit_006c75e0(std::int32_t);
std::uint32_t __cdecl game_main_005f5110(std::int32_t, char**);
std::int32_t __cdecl format_006c4a91(char*, const char*, ...);

__declspec(noinline) void __cdecl crt_run_initializers_006c75a2() {
    if (const auto optional = static_cast<CrtCallback volatile&>(crt_optional_initializer_0075bc08)) {
        optional();
    }
    crt_run_table_006c76c6(crt_c_initializers_0071d7b4, crt_c_initializers_0071d7b4 + 6);
    crt_run_table_006c76c6(crt_cpp_initializers_0071a000, crt_cpp_initializers_0071a000 + 3564);
}

namespace {

// Inlined in native WinMain at 005F4D87. There is no argv sentinel.
std::int32_t split_command_line(const char* command, char* (&arguments)[128], char (&scratch)[4096]) {
    std::int32_t count = 0;
    char* out = scratch;
    bool quoted = false;
    bool between_tokens = true;
    while (*command != '\0' && out != scratch + sizeof(scratch) - 1 && count != 128) {
        const char byte = *command++;
        if (static_cast<signed char>(byte) <= 32) {
            if (quoted) {
                *out++ = ' ';
            } else if (!between_tokens) {
                between_tokens = true;
                *out++ = '\0';
            }
        } else {
            if (between_tokens) {
                arguments[count++] = out;
                between_tokens = false;
            }
            if (byte == '"') {
                quoted = !quoted;
            } else {
                *out++ = byte;
            }
        }
    }
    *out = '\0';
    return count;
}

void disable_screensaver_005f4f80() {
    auto& state = application_state_00f6d938;
    state.screensaver_was_active = 0;
    BOOL active;
    SystemParametersInfoA(SPI_GETSCREENSAVEACTIVE, 0, &active, 0);
    if (active != FALSE) {
        state.screensaver_was_active = 1;
        SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, FALSE, nullptr, SPIF_SENDCHANGE);
    }
}

void restore_screensaver_005f4fc0() {
    if (application_state_00f6d938.screensaver_was_active != 0) {
        SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, TRUE, nullptr, SPIF_SENDCHANGE);
    }
}

void launch_process_005f4ea0() {
    auto& state = application_state_00f6d938;
    STARTUPINFOA startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    char error[1024];
    if (state.shell_launch == 0) {
        if (!CreateProcessA(state.launch_path, state.launch_arguments, nullptr, nullptr,
                            FALSE, 0, nullptr, nullptr, &startup, &process)) {
            format_006c4a91(error, "Error starting %s", state.launch_path);
            MessageBoxA(nullptr, error, "Error", MB_ICONERROR);
        }
    } else if (reinterpret_cast<std::intptr_t>(ShellExecuteA(
                   nullptr, nullptr, state.launch_path, nullptr, nullptr, SW_SHOWDEFAULT)) <= 32) {
        format_006c4a91(error, "Error ShellExecute()ing <%s>", state.launch_path);
        MessageBoxA(nullptr, error, "Error", MB_ICONERROR);
    }
}

}

// 006C3448 and 006C3442 jump through the named RTS imports.
success __cdecl rts_begin_006c3448(const char* command, void* window, bool flags) {
    return ::rtsBegin(command, window, flags);
}
void __cdecl rts_end_006c3442() { ::rtsEnd(); }

// 005F4FE0. The child destroy path posts quit; NC destroy resets the window slot.
LRESULT CALLBACK window_procedure_005f4fe0(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_CREATE:
        SetWindowLongA(window, GWL_USERDATA, 0);
        return 0;
    case WM_DESTROY:
        if (!(GetWindowLongA(window, GWL_STYLE) & WS_CHILD)) return 0;
        PostQuitMessage(0);
        [[fallthrough]];
    case WM_NCDESTROY: {
        const auto proc = reinterpret_cast<LONG>(window_procedure_005f4fe0);
        if (GetWindowLongA(window, GWL_WNDPROC) != proc) SetWindowLongA(window, GWL_WNDPROC, proc);
        application_state_00f6d938.window = nullptr;
        return 0;
    }
    case WM_PAINT: {
        RECT update;
        if (GetUpdateRect(window, &update, FALSE)) {
            PAINTSTRUCT paint;
            BeginPaint(window, &paint);
            EndPaint(window, &paint);
        }
        return 0;
    }
    case WM_SYSCOMMAND:
        if ((wparam & 0xfff0) == SC_SCREENSAVE || (wparam & 0xfff0) == SC_MONITORPOWER) return 0;
        break;
    }
    return DefWindowProcA(window, message, wparam, lparam);
}

__declspec(noinline) std::uint32_t WINAPI win_main_005f4c90(HINSTANCE instance, HINSTANCE, LPSTR, int show) {
    auto& state = application_state_00f6d938;
    show_mode_0075456c = show;
    state.launch_path[0] = '\0';
    state.launch_arguments[0] = '\0';
    state.instance = instance;
    const char* command = GetCommandLineA();

    WNDCLASSA window_class{};
    window_class.style = CS_VREDRAW | CS_HREDRAW;
    window_class.lpfnWndProc = window_procedure_005f4fe0;
    window_class.hInstance = instance;
    window_class.hCursor = LoadCursorA(nullptr, MAKEINTRESOURCEA(0x7f00));
    window_class.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    window_class.lpszClassName = "PapyWin";

    std::uint32_t result = 0;
    if (RegisterClassA(&window_class) == 0) {
        MessageBoxA(nullptr, "RegisterClass failed", "WinMain", MB_OK);
        result = 0xff;
    } else {
        state.window = CreateWindowExA(WS_EX_APPWINDOW, window_class.lpszClassName, "Papyrus Window",
                                       WS_POPUP | WS_CLIPCHILDREN | WS_CLIPSIBLINGS,
                                       0, 0, 640, 480, nullptr, nullptr, instance, nullptr);
        if (state.window == nullptr) {
            MessageBoxA(nullptr, "CreateWindow failed", "WinMain", MB_OK);
            result = 0xfe;
        } else {
            SetActiveWindow(state.window);
            disable_screensaver_005f4f80();
            if (rts_begin_006c3448(command, &state.window, false) != 0) {
                char* arguments[128];
                char scratch[4096];
                const auto count = split_command_line(command, arguments, scratch);
                result = game_main_005f5110(count, arguments);
                rts_end_006c3442();
                HWND window = state.window;
                if (window != nullptr && IsWindow(window)) {
                    DestroyWindow(window);
                }
            }
            restore_screensaver_005f4fc0();
        }
    }

    if (state.launch_path[0] != '\0') {
        launch_process_005f4ea0();
    } else {
        InvalidateRect(nullptr, nullptr, FALSE);
    }
    return result;
}

// Server 006C6110; scope 006FEA78, filter 006C61F9, handler 006C620D.
void __cdecl crt_process_entry_006c6110() {
#pragma warning(suppress : 4996) // Keep the native GetVersion import.
    const auto version = GetVersion();
    const auto minor = (version >> 8) & 0xffu;
    const auto major = version & 0xffu;
    static_cast<volatile std::uint32_t&>(crt_os_minor_00f9e27c) = minor;
    static_cast<volatile std::uint32_t&>(crt_os_major_00f9e278) = major;
    static_cast<volatile std::uint32_t&>(crt_os_version_00f9e274) = (major << 8) + minor;
    static_cast<volatile std::uint32_t&>(crt_os_build_00f9e270) = version >> 16;
    if (crt_initialize_heap_006d0a35(1) == 0) {
        crt_fatal_exit_006c623d(28);
    }
    if (initialize_thread_tls_006cf584() == 0) {
        crt_fatal_exit_006c623d(16);
    }
    volatile DWORD status_code = 0;
    __try {
        initialize_crt_descriptors_006d06b0();
        crt_command_line_00faed14 = GetCommandLineA();
        crt_environment_block_00f9e260 = crt_get_environment_006d057e();
        crt_initialize_arguments_006d0331();
        crt_initialize_environment_006d0278();
        crt_run_initializers_006c75a2();
        STARTUPINFOA startup;
        startup.dwFlags = 0;
        GetStartupInfoA(&startup);
        const auto command = crt_argument_tail_006d0220();
        const auto show = (startup.dwFlags & STARTF_USESHOWWINDOW) != 0
            ? static_cast<int>(startup.wShowWindow) : 10;
        const auto instance = GetModuleHandleA(nullptr);
        const auto result = win_main_005f4c90(instance, nullptr, command, show);
        crt_normal_exit_006c75cf(static_cast<std::int32_t>(result));
    } __except (crt_exception_filter_006d00a8(
        status_code = GetExceptionCode(), GetExceptionInformation())) {
        crt_immediate_exit_006c75e0(static_cast<std::int32_t>(status_code));
    }
}

}
