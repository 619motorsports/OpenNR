#include "crt_error_text.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D75B8..006D7640. Cache lookup once; keep window targets and caller homes live.
__declspec(noinline) std::int32_t __cdecl crt_message_box_006d75b8(
    const char* volatile text, const char* volatile caption, std::uint32_t volatile style) {
    using Word = std::uint32_t;
    using Active = HWND (WINAPI*)();
    using Popup = HWND (WINAPI*)(HWND);
    using Message = std::int32_t (WINAPI*)(HWND, LPCSTR, LPCSTR, UINT);
    auto* const message_cell = static_cast<FARPROC volatile*>(&crt_message_box_api_00f9f55c);
    auto* const active_cell = static_cast<FARPROC volatile*>(&crt_active_window_api_00f9f560);
    auto* const popup_cell = static_cast<FARPROC volatile*>(&crt_last_popup_api_00f9f564);
    if (*message_cell == nullptr) {
        const auto module = LoadLibraryA(crt_error_text_00700a94);
        if (module == nullptr) return 0;
        auto* const volatile lookup = &GetProcAddress;
        const auto message = lookup(module, crt_error_text_00700a88);
        *message_cell = message;
        if (message == nullptr) return 0;
        *active_cell = lookup(module, crt_error_text_00700a78);
        *popup_cell = lookup(module, crt_error_text_00700a64);
    }
    HWND parent = nullptr;
    const auto active = reinterpret_cast<Active>(*active_cell);
    if (active != nullptr) {
        parent = active();
        if (parent != nullptr) {
            const auto popup = reinterpret_cast<Popup>(*popup_cell);
            if (popup != nullptr) parent = popup(parent);
        }
    }
    const Word current_style = style;
    const auto* current_caption = caption;
    const auto* current_text = text;
    const auto message = reinterpret_cast<Message>(*message_cell);
    return message(parent, current_text, current_caption, current_style);
}

}
#pragma runtime_checks("", restore)
