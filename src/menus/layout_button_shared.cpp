#include "layout_button_shared.h"
#include "core/crt_startup.h"

namespace nr2003::menus {
using pump_detail::field;

// These small interfaces retain native partial EAX and the unused public word.
__declspec(naked) std::uint32_t __fastcall layout_control_ready_005fdab0(void*, void*) {
    __asm { mov al, 1 }
    __asm { ret }
}
__declspec(naked) std::uint32_t __fastcall layout_control_false_005fd980(void*, void*) {
    __asm { xor al, al }
    __asm { ret }
}
__declspec(naked) std::uint32_t __fastcall layout_control_false_005fd990(void*, void*) {
    __asm { xor al, al }
    __asm { ret }
}
__declspec(naked) std::uint32_t __fastcall ignore_layout_control_word_00602a80(void*, void*, std::uint32_t) {
    __asm { ret 4 }
}
__declspec(naked) std::uint32_t __fastcall layout_control_focus_byte_005fda10(void*, void*) {
    __asm { mov al, [ecx+90h] }
    __asm { ret }
}

std::uint32_t* __fastcall default_layout_selection_005fd9b0(void*, void*, std::uint32_t* output) {
    auto* const captured = output;
    field<std::uint32_t>(captured, 0) = reinterpret_cast<std::uint32_t>(layout_default_selection_008ce020);
    return captured;
}
std::uint32_t __fastcall set_layout_selection_005fd9c0(void* control, void*, std::uint32_t selection) {
    field<std::uint32_t>(control, 0x19d) = selection;
    return selection;
}
std::uint32_t __fastcall layout_selection_005fd9d0(void* control, void*) {
    return field<std::uint32_t>(control, 0x19d);
}

void* __fastcall layout_child_bounds_00609f30(void* control, void*) {
    auto& initialized = static_cast<volatile std::uint8_t&>(layout_bounds_initialized_00f727e8);
    const auto previous = initialized;
    if (!(previous & 1u)) {
        initialized = previous | 1u;
        for (std::uint32_t i = 0; i != 4; ++i) field<std::uint32_t>(layout_bounds_scratch_00f727ec, i * 4) = 0;
        core::register_exit_006c4f40(finalize_layout_bounds_00609fa0);
    }
    std::uint32_t* output = layout_bounds_scratch_00f727ec;
    auto* table = field<const volatile std::uintptr_t*>(control, 0);
    reinterpret_cast<void(__thiscall*)(void*, std::uint32_t*)>(table[0x64 / 4])(control, output);
    auto* child = field<void*>(control, 0x12);
    return child ? static_cast<void*>(static_cast<char*>(child) + 8) : static_cast<void*>(output);
}
void __cdecl finalize_layout_bounds_00609fa0() {}
}
