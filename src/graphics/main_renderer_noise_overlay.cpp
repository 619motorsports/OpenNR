#include "ogl_noise_overlay.h"
#include "../menus/view_registry_renderer.h"
#include "../menus/bff_input.h"

#pragma runtime_checks("", off)
namespace nr2003::menus {
namespace {
using Word = std::uint32_t;
void draw_noise_in_frame(volatile Word* q) {
    const Word enabled = *reinterpret_cast<volatile Word*>(registry_renderer_bounds_enabled_00f5e860);
    Word width = q[6];
    if (enabled && width == *reinterpret_cast<volatile Word*>(registry_renderer_extent_00f5e864)) {
        auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
        auto* height_output = const_cast<Word*>(q + 6);
        auto* width_output = const_cast<Word*>(q + 1);
        auto* table = *reinterpret_cast<const volatile Word* volatile*>(receiver);
        width = *reinterpret_cast<volatile Word*>(registry_renderer_width_00f5e868);
        auto* y_output = const_cast<Word*>(q);
        auto* x_output = const_cast<Word*>(q + 2);
        q[4] = 0;
        using Query = void (__thiscall*)(void*, Word*, Word*, Word*, Word*);
        reinterpret_cast<Query>(table[4])(receiver, x_output, y_output, width_output, height_output);
        const Word height = q[6];
        const Word y = q[0];
        set_registry_renderer_bounds_005d43c0(0, y, width, height);
        const Word late_height = q[6];
        set_registry_renderer_viewport_005d4380(0, 0, width, late_height);
    }
    const Word height = q[7];
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    const Word y = q[5];
    auto* table = *reinterpret_cast<const volatile Word* volatile*>(receiver);
    const Word x = q[4];
    using Draw = void (__thiscall*)(void*, Word, Word, Word, Word);
    reinterpret_cast<Draw>(table[34])(receiver, x, y, width, height);
}
}
// NR2003.exe 005D42B0..005D433C. Q=S-12; public third word is Q+24.
__declspec(naked) void __cdecl draw_renderer_noise_overlay_005d42b0(Word, Word, Word, Word) {
    __asm {
        sub esp, 0ch
        lea eax, [esp]
        push eax
        call draw_noise_in_frame
        add esp, 10h
        ret
    }
}
}
