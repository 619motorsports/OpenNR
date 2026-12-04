#include <windows.h>

#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <string_view>

namespace nr::graphics {

extern volatile std::int32_t rendserv_crt_error_mode_10042e40;
extern volatile std::int32_t rendserv_crt_application_type_10042e44;
void (__cdecl* volatile rendserv_crt_banner_callback_10042fb8)();

namespace {

struct RuntimeMessage {
    std::int32_t code;
    std::string_view text;
};

constexpr RuntimeMessage messages[]{ // 0x1003F2A8
    {2, "R6002\r\n- floating point not loaded\r\n"},
    {8, "R6008\r\n- not enough space for arguments\r\n"},
    {9, "R6009\r\n- not enough space for environment\r\n"},
    {10, "\r\nabnormal program termination\r\n"},
    {16, "R6016\r\n- not enough space for thread data\r\n"},
    {17, "R6017\r\n- unexpected multithread lock error\r\n"},
    {18, "R6018\r\n- unexpected heap error\r\n"},
    {19, "R6019\r\n- unable to open console device\r\n"},
    {24, "R6024\r\n- not enough space for _onexit/atexit table\r\n"},
    {25, "R6025\r\n- pure virtual function call\r\n"},
    {26, "R6026\r\n- not enough space for stdio initialization\r\n"},
    {27, "R6027\r\n- not enough space for lowio initialization\r\n"},
    {28, "R6028\r\n- unable to initialize heap\r\n"},
    {120, "DOMAIN error\r\n"},
    {121, "SING error\r\n"},
    {122, "TLOSS error\r\n"},
    {252, "\r\n"},
    {255, "runtime error "},
};

bool writeToStandardError() {
    const auto mode = rendserv_crt_error_mode_10042e40;
    return mode == 1 || (mode == 0 && rendserv_crt_application_type_10042e44 == 1);
}

void showRuntimeError(const char* text) { // 0x10031E20
    using ShowBox = int (WINAPI*)(HWND, LPCSTR, LPCSTR, UINT);
    using ActiveWindow = HWND (WINAPI*)();
    using LastPopup = HWND (WINAPI*)(HWND);
    static ShowBox showBox;
    static ActiveWindow activeWindow;
    static LastPopup lastPopup;
    if (!showBox) {
        const HMODULE user = LoadLibraryA("user32.dll");
        if (!user) return;
        showBox = reinterpret_cast<ShowBox>(GetProcAddress(user, "MessageBoxA"));
        if (!showBox) return;
        activeWindow = reinterpret_cast<ActiveWindow>(GetProcAddress(user, "GetActiveWindow"));
        lastPopup = reinterpret_cast<LastPopup>(GetProcAddress(user, "GetLastActivePopup"));
    }
    HWND window = activeWindow ? activeWindow() : nullptr;
    if (window && lastPopup) window = lastPopup(window);
    showBox(window, text, "Microsoft Visual C++ Runtime Library", 0x12010);
}

} // namespace

extern "C" void __cdecl rendserv_crt_print_message_1002e482(std::int32_t code) {
    std::string_view text;
    for (const auto& message : messages) {
        if (code == message.code) {
            text = message.text;
            break;
        }
    }
    if (text.empty()) return;
    if (writeToStandardError()) {
        DWORD written;
        WriteFile(GetStdHandle(STD_ERROR_HANDLE), text.data(), static_cast<DWORD>(text.size()), &written, nullptr);
        return;
    }
    if (code == 252) return;

    char executable[MAX_PATH];
    DWORD length = GetModuleFileNameA(nullptr, executable, sizeof executable);
    if (length >= sizeof executable) length = sizeof executable - 1;
    std::string_view path = length ? std::string_view(executable, length) : "<program name unknown>";
    if (length > 59) {
        auto* tail = executable + length - 59;
        std::memcpy(tail, "...", 3);
        path = std::string_view(tail, 59);
    }
    char formatted[160];
    constexpr std::string_view prefix = "Runtime Error!\n\nProgram: ";
    char* next = formatted;
    for (const auto part : {prefix, path, std::string_view{"\n\n"}, text}) {
        std::memcpy(next, part.data(), part.size());
        next += part.size();
    }
    *next = '\0';
    showRuntimeError(formatted);
}

extern "C" void __cdecl rendserv_crt_print_banner_1002e449() {
    if (!writeToStandardError()) return;
    rendserv_crt_print_message_1002e482(252);
    if (const auto callback = rendserv_crt_banner_callback_10042fb8) callback();
    rendserv_crt_print_message_1002e482(255);
}

} // namespace nr::graphics
