#include "main_screenshot.h"
#include "menus/bff_input.h"
#include "core/crt_formatted_output.h"

using nr2003::core::format_006c4f81;

namespace nr2003::menus {
// NR2003.exe 005FB300, 29 bytes.
std::uint32_t __fastcall handle_screenshot_event_005fb300(void*, void*, const void* event) {
    const auto words = static_cast<const volatile std::uint32_t*>(event);
    if (words[0] == 0xB0B && words[1] == 0x2C00) return request_screenshot_005fb320();
    return reinterpret_cast<std::uintptr_t>(event);
}

// NR2003.exe 005FB320, 85 bytes. The native filename buffer has no length check.
__declspec(noinline) std::uint32_t __cdecl request_screenshot_005fb320() {
    auto& stored_index = *reinterpret_cast<volatile std::uint32_t*>(screenshot_index_00f727bc);
    auto index = stored_index + 1u;
    stored_index = index;
    if (static_cast<std::int32_t>(index) > 999) {
        index = 0;
        stored_index = 0;
    }
    char filename[64];
    std::uint32_t changed;
    // The directory calls retain the native formatter argument packet.
    __asm {
        push index
        call productName
        push eax
        push offset screenshot_format_00755e50
        lea eax, filename
        push eax
        call format_006c4f81
        call fileGetHomeDir
        push eax
        call fileChDir
        add esp, 0x14
        mov changed, eax
    }
    if (changed) return save_renderer_screenshot_005d44d0(filename);
    return changed;
}

// NR2003.exe 005D44D0, 20 bytes.
std::uint32_t __cdecl save_renderer_screenshot_005d44d0(const char* filename) {
    const auto renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto table = *static_cast<void* volatile*>(renderer);
    const auto save = *reinterpret_cast<std::uint32_t (__thiscall* volatile*)(void*, const char*)>(static_cast<std::uint8_t*>(table) + 0x150);
    return save(renderer, filename);
}
}
