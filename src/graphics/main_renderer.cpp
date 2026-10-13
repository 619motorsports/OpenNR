#include "main_renderer.h"
#include "menus/bff_input.h"
#include "runtime/rts.h"

#include <Windows.h>

__declspec(dllimport) void* __cdecl rtsGetHandle();

namespace nr2003::menus {

// These addresses lie in the original zero-filled data section.
void* renderer_module_00f5e84c = nullptr;
void* renderer_window_00f5e850 = nullptr;
void* renderer_context_00f5e854 = nullptr;
void* renderer_auxiliary_00f5e858 = nullptr;
void* renderer_surface_00f5e85c = nullptr;

// NR2003.exe 0x005d3180. See docs/graphics.md.
std::int32_t __cdecl bind_renderer_005d3180(const char* path) {
    if (renderer_00f5e874 == nullptr) {
        renderer_context_00f5e854 = nullptr;
        renderer_auxiliary_00f5e858 = nullptr;
        renderer_surface_00f5e85c = nullptr;
        renderer_module_00f5e84c = ::LoadLibraryA(path);
        if (renderer_module_00f5e84c != nullptr) {
            const auto procedure = ::GetProcAddress(static_cast<HMODULE>(renderer_module_00f5e84c), "rendererBind");
            if (procedure != nullptr) {
                using Bind = std::int32_t (__cdecl*)(void**);
                if (reinterpret_cast<Bind>(procedure)(&renderer_00f5e874) == 1) return 1;
            }
        }
        unbind_renderer_005d3440();
    }
    return 0;
}

// NR2003.exe 0x005d3440. See docs/graphics.md.
std::int32_t __cdecl unbind_renderer_005d3440() {
    if (renderer_auxiliary_00f5e858 != nullptr) {
        using Release = void (__thiscall*)(void*);
        const auto table = *static_cast<void***>(renderer_auxiliary_00f5e858);
        reinterpret_cast<Release>(table[1])(renderer_auxiliary_00f5e858);
    }
    renderer_auxiliary_00f5e858 = nullptr;
    if (renderer_module_00f5e84c != nullptr) {
        const auto procedure = ::GetProcAddress(static_cast<HMODULE>(renderer_module_00f5e84c), "rendererUnbind");
        if (procedure != nullptr) {
            using Unbind = void (__cdecl*)();
            reinterpret_cast<Unbind>(procedure)();
        }
        ::FreeLibrary(static_cast<HMODULE>(renderer_module_00f5e84c));
    }
    renderer_00f5e874 = nullptr;
    renderer_module_00f5e84c = nullptr;
    renderer_window_00f5e850 = nullptr;
    return 1;
}

// NR2003.exe 0x005d3390. See docs/graphics.md.
std::int32_t __cdecl desktop_depth_005d3390() {
    auto window = *static_cast<HWND*>(::rtsGetHandle());
    if (window == nullptr) {
        window = ::GetActiveWindow();
        if (window == nullptr) return 16;
    }
    const auto dc = ::GetDC(window);
    const auto depth = ::GetDeviceCaps(dc, 12);
    ::ReleaseDC(window, dc);
    return depth;
}

// NR2003.exe 0x005d3280. See docs/graphics.md.
std::int32_t __cdecl attach_renderer_window_005d3280(void* value, std::uint32_t mode) {
    const auto window = static_cast<HWND>(value);
    if (static_cast<std::uint8_t>(mode) != 0) {
        auto parent = ::GetParent(window);
        if (parent == nullptr) parent = ::GetDesktopWindow();
        RECT rectangle;
        ::GetWindowRect(parent, &rectangle);
        ::SetWindowPos(window, HWND_TOPMOST, 0, 1, rectangle.right - rectangle.left,
            rectangle.bottom - rectangle.top - 1, 0x41a);
    }
    ::ShowWindow(window, 1);
    ::UpdateWindow(window);
    ::ShowWindow(window, 1);
    using Create = void* (__thiscall*)(void*, void*);
    auto table = *static_cast<void***>(renderer_00f5e874);
    renderer_context_00f5e854 = reinterpret_cast<Create>(table[1])(renderer_00f5e874, window);
    if (renderer_context_00f5e854 != nullptr) {
        using Select = std::int32_t (__thiscall*)(void*, void*);
        table = *static_cast<void***>(renderer_00f5e874);
        if (reinterpret_cast<Select>(table[0x1c / 4])(renderer_00f5e874, renderer_context_00f5e854) != 0) return 1;
        table = *static_cast<void***>(renderer_00f5e874);
        reinterpret_cast<Select>(table[0x1c / 4])(renderer_00f5e874, nullptr);
        using Release = void (__thiscall*)(void*, void*);
        table = *static_cast<void***>(renderer_00f5e874);
        reinterpret_cast<Release>(table[2])(renderer_00f5e874, renderer_context_00f5e854);
        renderer_context_00f5e854 = nullptr;
    }
    return 0;
}

// NR2003.exe 0x005d31f0. See docs/graphics.md.
std::int32_t __cdecl configure_renderer_005d31f0(std::uint32_t attach, std::uint32_t mode,
    std::uint32_t third, std::uint32_t fourth, std::uint32_t fifth, std::uint32_t sixth, std::uint32_t seventh) {
    renderer_window_00f5e850 = nullptr;
    renderer_window_00f5e850 = *static_cast<void**>(::rtsGetHandle());
    if (renderer_window_00f5e850 == nullptr) {
        renderer_window_00f5e850 = ::GetActiveWindow();
        if (renderer_window_00f5e850 == nullptr) return 0;
    }
    using Configure = void (__thiscall*)(void*, std::uint32_t, void*, std::uint32_t, std::uint32_t,
        std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    const auto table = *static_cast<void***>(renderer_00f5e874);
    reinterpret_cast<Configure>(table[0x38 / 4])(renderer_00f5e874, mode, renderer_window_00f5e850,
        third, fourth, fifth, sixth, seventh, 1);
    const auto result = static_cast<std::uint8_t>(attach) != 0
        ? attach_renderer_window_005d3280(renderer_window_00f5e850, mode) : 1;
    register_renderer_clone_005d5280();
    register_renderer_release_005d52a0();
    return result;
}

// NR2003.exe 0x005d36c0 retains the native tail call.
__declspec(naked) void __cdecl reset_renderer_005d36c0() {
    __asm {
        mov ecx, renderer_00f5e874
        mov eax, [ecx]
        jmp dword ptr [eax + 044h]
    }
}

// NR2003.exe 0x005d33e0. See docs/graphics.md.
std::int32_t __cdecl close_renderer_context_005d33e0() {
    if (renderer_context_00f5e854 != nullptr) {
        using Select = void (__thiscall*)(void*, void*);
        auto table = *static_cast<void***>(renderer_00f5e874);
        reinterpret_cast<Select>(table[0x1c / 4])(renderer_00f5e874, nullptr);
        using Release = void (__thiscall*)(void*, void*);
        table = *static_cast<void***>(renderer_00f5e874);
        reinterpret_cast<Release>(table[2])(renderer_00f5e874, renderer_context_00f5e854);
        renderer_context_00f5e854 = nullptr;
    }
    reset_renderer_005d36c0();
    if (renderer_auxiliary_00f5e858 != nullptr) {
        using Release = void (__thiscall*)(void*);
        const auto table = *static_cast<void***>(renderer_auxiliary_00f5e858);
        reinterpret_cast<Release>(table[1])(renderer_auxiliary_00f5e858);
    }
    renderer_auxiliary_00f5e858 = nullptr;
    renderer_context_00f5e854 = nullptr;
    return 1;
}

// NR2003.exe 0x005d3350. See docs/graphics.md.
void __cdecl renderer_flag_off_005d3350() {
    using Set = void (__thiscall*)(void*, std::uint32_t);
    const auto table = *static_cast<void***>(renderer_00f5e874);
    reinterpret_cast<Set>(table[0x184 / 4])(renderer_00f5e874, 0);
}

// NR2003.exe 0x005d3370. See docs/graphics.md.
void __cdecl renderer_flag_on_005d3370() {
    using Set = void (__thiscall*)(void*, std::uint32_t);
    const auto table = *static_cast<void***>(renderer_00f5e874);
    reinterpret_cast<Set>(table[0x184 / 4])(renderer_00f5e874, 1);
}

}
