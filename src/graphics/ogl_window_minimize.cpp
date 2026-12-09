#include "ogl_window_minimize.h"
#include "ogl_framebuffer.h"
#include "ogl_profile_export_leaves.h"
#include <windows.h>

#pragma runtime_checks("", off)
namespace nr::graphics {
// rend_ogl.dll 10014879..100148DA. Native skip paths retain the full EAX result.
std::uint32_t __fastcall minimize_ogl_window_10014879(void* renderer, void*, volatile std::uint32_t enabled) {
    const auto flag = enabled & 0xffu;
    if (flag != 0) return flag;
    if (*reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(renderer) + 0x7c) == 0) return 0;
    using Get = void* (__thiscall*)(void*);
    auto* table = *static_cast<void***>(renderer);
    const auto drawable = reinterpret_cast<Get>(table[0x210 / 4])(renderer);
    if (!drawable) return 0;
    const auto window = ogl_profile_SectionName_1000a820(drawable);
    if (!window) return 0;
    return static_cast<std::uint32_t>(::ShowWindow(reinterpret_cast<HWND>(window), 6));
}
}
