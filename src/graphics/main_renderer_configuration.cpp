#include "ogl_configuration_filter.h"
#include "menus/bff_input.h"
#include <intrin.h>

namespace nr2003::menus {
// NR2003.exe 005D44A0..005D44B3. The renderer is captured before its argument word.
#pragma runtime_checks("", off)
std::uint32_t __cdecl apply_renderer_draw_settings_005d44a0(const void*) {
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto* const homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto settings = homes[0];
    const auto table = *reinterpret_cast<const volatile std::uint32_t*>(renderer);
    using Apply = std::uint32_t (__fastcall*)(void*, std::uint32_t, std::uint32_t);
    const auto method = *reinterpret_cast<const volatile std::uint32_t*>(table + 0xa8u);
    return reinterpret_cast<Apply>(method)(renderer, settings, settings);
}
#pragma runtime_checks("", restore)

// NR2003.exe 005D44C0..005D44CD. Preserve the complete pointer result and tail packet.
__declspec(naked) const std::uint32_t* __cdecl get_renderer_draw_settings_005d44c0() {
    __asm {
        mov ecx, renderer_00f5e874
        mov eax, [ecx]
        jmp dword ptr [eax + 0xac]
    }
}
}
