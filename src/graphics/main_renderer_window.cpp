#include "main_renderer.h"
#include "menus/bff_input.h"

namespace nr2003::menus {

// Main 005D34A0..005D34B8, 25 bytes.
void __cdecl configure_renderer_ec_005d34a0(std::uint32_t value, std::uint32_t enabled) {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<void** volatile*>(receiver);
    auto target = reinterpret_cast<void* volatile*>(table)[0xec / 4];
    using Call = void (__thiscall*)(void*, std::uint32_t, std::uint32_t);
    reinterpret_cast<Call>(target)(receiver, value, enabled);
}

// Main 005D3A60..005D3A77, 24 bytes. A null renderer makes this call a no-op.
void __cdecl set_renderer_100_005d3a60(std::uint32_t enabled) {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    if (receiver != nullptr) {
        auto* table = *reinterpret_cast<void** volatile*>(receiver);
        auto target = reinterpret_cast<void* volatile*>(table)[0x100 / 4];
        using Call = void (__thiscall*)(void*, std::uint32_t);
        reinterpret_cast<Call>(target)(receiver, enabled);
    }
}

// Main 005D4480..005D449A, 27 bytes.
void __cdecl set_renderer_callbacks_005d4480(void* first, void* second, void* third) {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<void** volatile*>(receiver);
    auto target = reinterpret_cast<void* volatile*>(table)[0x3c / 4];
    using Call = void (__thiscall*)(void*, void*, void*, void*);
    reinterpret_cast<Call>(target)(receiver, first, second, third);
}

// Main 005D40C0..005D40CD, 14 bytes. Retain the provider's full status word.
std::uint32_t __cdecl begin_renderer_e8_005d40c0() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<void** volatile*>(receiver);
    auto target = reinterpret_cast<void* volatile*>(table)[0xe8 / 4];
    using Call = std::uint32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(target)(receiver);
}

}
