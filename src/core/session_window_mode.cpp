#include "session_window_lifecycle.h"
#include "menus/application_view_session.h"

namespace nr2003::core {
namespace {
template<class Result, class... Args>
Result query(void* receiver, unsigned slot, Args... args) {
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(receiver);
    using Call = Result (__thiscall*)(void*, Args...);
    return reinterpret_cast<Call>(table[slot / 4])(receiver, args...);
}
}

// Main 0060E620..0060E6A9.
void* __cdecl select_session_window_mode_0060e620(std::uint32_t width, std::uint32_t height, std::uint32_t format) {
    void* volatile modes;
    if (menus::query_renderer_modes_005d35a0(const_cast<void**>(&modes), 0) != 1) return nullptr;
    if (query<std::uint32_t>(modes, 8) == 0) return nullptr;
    const auto saved_format = static_cast<volatile std::uint32_t&>(format);
    const auto saved_width = static_cast<volatile std::uint32_t&>(width);
    std::uint32_t index = 0;
    do {
        void* const mode = query<void*>(modes, 12, index);
        if (query<std::uint32_t>(mode, 0) == saved_width &&
            query<std::uint32_t>(mode, 4) == static_cast<volatile std::uint32_t&>(height) &&
            query<std::uint32_t>(mode, 8) == saved_format &&
            menus::select_renderer_mode_005d3600(mode) == 1) return mode;
        ++index;
    } while (index < query<std::uint32_t>(modes, 8));
    return nullptr;
}
}
