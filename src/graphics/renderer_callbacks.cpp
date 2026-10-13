#include "main_renderer.h"
#include "menus/bff_input.h"
#include "runtime/rts.h"

namespace nr2003::menus {

void* __fastcall initialize_renderer_clone_005de920(void*);
void __fastcall copy_renderer_clone_005e39a0(void*, void*, void*, std::uint32_t);

// NR2003.exe 0x005d8690. See docs/graphics.md.
void* __cdecl create_renderer_clone_005d8690() {
    void* allocation = nullptr;
    if (static_cast<int>(::_memAlloc(&allocation, 20)) != 0 && allocation != nullptr) {
        auto clone = initialize_renderer_clone_005de920(allocation);
        if (clone != nullptr) ++*reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(clone) + 4);
        return clone;
    }
    return nullptr;
}

// NR2003.exe 0x005e3a30. See docs/graphics.md.
void* __cdecl renderer_clone_callback_005e3a30(void* source, std::uint32_t argument) {
    auto clone = create_renderer_clone_005d8690();
    if (clone != nullptr) copy_renderer_clone_005e39a0(clone, nullptr, source, argument);
    return clone;
}

// NR2003.exe 0x005e3a60. See docs/graphics.md.
void __cdecl renderer_release_callback_005e3a60(void* object) {
    if (object != nullptr) ::PersistentObject::release(static_cast<::PersistentObject*>(object));
}

// NR2003.exe 0x005d5280. See docs/graphics.md.
void __cdecl register_renderer_clone_005d5280() {
    using Register = void (__thiscall*)(void*, void* (__cdecl*)(void*, std::uint32_t));
    const auto table = *static_cast<void***>(renderer_00f5e874);
    reinterpret_cast<Register>(table[0x1f4 / 4])(renderer_00f5e874, renderer_clone_callback_005e3a30);
}

// NR2003.exe 0x005d52a0. See docs/graphics.md.
void __cdecl register_renderer_release_005d52a0() {
    using Register = void (__thiscall*)(void*, void (__cdecl*)(void*));
    const auto table = *static_cast<void***>(renderer_00f5e874);
    reinterpret_cast<Register>(table[0x1f8 / 4])(renderer_00f5e874, renderer_release_callback_005e3a60);
}

}
