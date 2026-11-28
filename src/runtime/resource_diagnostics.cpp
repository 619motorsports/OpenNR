#include <cstddef>
#include <cstdint>
#include <windows.h>
#include <intrin.h>

extern "C" {
extern DWORD (WINAPI* volatile papyres_get_module_filename_import)(HMODULE, LPSTR, DWORD);
extern HANDLE (WINAPI* volatile papyres_get_std_handle_import)(DWORD);
extern BOOL (WINAPI* volatile papyres_write_file_import)(HANDLE, LPCVOID, DWORD, LPDWORD, LPOVERLAPPED);
extern HMODULE (WINAPI* volatile papyres_load_library_import)(LPCSTR);
extern FARPROC (WINAPI* volatile papyres_get_proc_address_import)(HMODULE, LPCSTR);
}
#pragma comment(linker, "/alternatename:_papyres_get_module_filename_import=__imp__GetModuleFileNameA@12")
#pragma comment(linker, "/alternatename:_papyres_get_std_handle_import=__imp__GetStdHandle@4")
#pragma comment(linker, "/alternatename:_papyres_write_file_import=__imp__WriteFile@20")
#pragma comment(linker, "/alternatename:_papyres_load_library_import=__imp__LoadLibraryA@4")
#pragma comment(linker, "/alternatename:_papyres_get_proc_address_import=__imp__GetProcAddress@8")

static_assert(sizeof(void*) == 4);
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::runtime::resource {
extern std::uint8_t image_data_10006000[];
extern const char runtime_caption_1000538c[];
extern const char runtime_separator_100053b4[];
extern const char runtime_prefix_100053b8[];
extern const char runtime_ellipsis_100053d4[];
extern const char unknown_program_100053d8[];
extern const char last_popup_name_10005438[];
extern const char active_window_name_1000544c[];
extern const char message_box_name_1000545c[];
extern const char user_library_name_10005468[];

std::uint32_t __cdecl string_length_10002410(const char*);
char* __cdecl copy_string_10002320(char*, const char*);
char* __cdecl concatenate_string_10002330(char*, const char*);
char* __cdecl copy_bounded_string_10003ea0(char*, const char*, std::uint32_t);
std::int32_t __cdecl show_runtime_message_10003e14(const char*, const char*, std::uint32_t);

namespace {
volatile std::uint32_t& word(std::uint32_t native) {
    const auto at = reinterpret_cast<std::uintptr_t>(image_data_10006000) + native - 0x10006000u;
    return *reinterpret_cast<volatile std::uint32_t*>(at);
}
const char* text(std::uint32_t at) { return reinterpret_cast<const char*>(at); }
using MessageBox = int (WINAPI*)(HWND, LPCSTR, LPCSTR, UINT);
using ActiveWindow = HWND (WINAPI*)();
using LastPopup = HWND (WINAPI*)(HWND);
struct alignas(4) DiagnosticText {
    char program[260];
    char message[160];
};
static_assert(offsetof(DiagnosticText, message) == 260);
}

// PapyRes.dll 10003E14..10003E9C. The resolver import is captured once after loading.
__declspec(noinline) std::int32_t __cdecl show_runtime_message_10003e14(
    const char* volatile message, const char* volatile caption, volatile std::uint32_t flags) {
    if (word(0x10008c08) == 0) {
        const auto module = papyres_load_library_import(user_library_name_10005468);
        if (module == nullptr) return 0;
        const auto resolve = papyres_get_proc_address_import;
        const auto entry = resolve(module, message_box_name_1000545c);
        word(0x10008c08) = reinterpret_cast<std::uint32_t>(entry);
        if (entry == nullptr) return 0;
        word(0x10008c0c) = reinterpret_cast<std::uint32_t>(resolve(module, active_window_name_1000544c));
        word(0x10008c10) = reinterpret_cast<std::uint32_t>(resolve(module, last_popup_name_10005438));
    }
    HWND window = nullptr;
    const auto active = word(0x10008c0c);
    if (active != 0) {
        window = reinterpret_cast<ActiveWindow>(active)();
        if (window != nullptr) {
            const auto popup = word(0x10008c10);
            if (popup != 0) window = reinterpret_cast<LastPopup>(popup)(window);
        }
    }
    const auto current_flags = flags;
    const auto current_caption = caption;
    const auto current_message = message;
    return reinterpret_cast<MessageBox>(word(0x10008c08))(window, current_message, current_caption, current_flags);
}

// PapyRes.dll 10001D5E..10001EB0. The final lookup also reads the native end cell.
__declspec(noinline) void __cdecl report_runtime_error_10001d5e(std::uint32_t) {
    auto* homes = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto code = homes[0];
    std::uint32_t cell = 0x10006060;
    while (cell < 0x100060f0 && word(cell) != code) cell += 8;
    _ReadBarrier();
    if (word(cell) != code) return;
    const auto message_cell = cell + 4;
    const auto mode = word(0x10008a44);
    if (mode == 1 || (mode == 0 && word(0x10008a48) == 1)) {
        const auto count = string_length_10002410(text(word(message_cell)));
        const auto message = word(message_cell);
        const auto output = papyres_get_std_handle_import(static_cast<DWORD>(-12));
        papyres_write_file_import(output, text(message), count,
            reinterpret_cast<LPDWORD>(const_cast<std::uint32_t*>(homes)), nullptr);
        return;
    }
    if (code == 0xfc) return;
    DiagnosticText buffer;
    if (papyres_get_module_filename_import(nullptr, buffer.program, 260) == 0)
        copy_string_10002320(buffer.program, unknown_program_100053d8);
    auto* program = buffer.program;
    if (string_length_10002410(buffer.program) + 1u > 60u) {
        const auto length = string_length_10002410(buffer.program);
        program = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(buffer.program) + length - 59u);
        copy_bounded_string_10003ea0(program, runtime_ellipsis_100053d4, 3);
    }
    copy_string_10002320(buffer.message, runtime_prefix_100053b8);
    concatenate_string_10002330(buffer.message, program);
    concatenate_string_10002330(buffer.message, runtime_separator_100053b4);
    concatenate_string_10002330(buffer.message, text(word(message_cell)));
    show_runtime_message_10003e14(buffer.message, runtime_caption_1000538c, 0x12010);
}
}
