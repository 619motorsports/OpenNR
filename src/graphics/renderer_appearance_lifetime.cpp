#include "renderer_appearance.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// Main 005DED30..005DEDC0, 145 bytes. Keep integer bit stores and the interleaved clear order.
void* __fastcall initialize_appearance_005ded30(void* object) {
    initialize_renderer_object_005d8c00(object);
    auto* const words = static_cast<volatile std::uint32_t*>(object);
    for (std::uint32_t index = 0; index != 3; ++index)
        words[0x90 / 4 + index] = 0x3f800000u;
    for (std::uint32_t index = 0x0c / 4; index != 0x28 / 4; ++index)
        words[index] = 0;
    for (std::uint32_t index = 0x70 / 4; index != 0x84 / 4; ++index)
        words[index] = 0;
    words[0x84 / 4] = 0x3ff00000u;
    words[0x88 / 4] = 0;
    words[0x8c / 4] = 0xffffffffu;
    static_cast<volatile std::uint8_t*>(object)[0x9c] = 0;
    words[0] = reinterpret_cast<std::uint32_t>(appearance_table_006f88e8);
    for (std::uint32_t index = 0x40 / 4; index != 0x58 / 4; index += 2) {
        words[index - 6] = 0;
        words[index - 5] = 0;
        words[index] = 0;
        words[index + 1] = 0;
        words[index + 6] = 0;
        words[index + 7] = 0;
    }
    return object;
}

// Main 005DF040..005DF0A9, 106 bytes. Capture the first reference before publishing the table.
// Keep the release import live across callbacks.
#pragma optimize("", off)
void __fastcall dispose_appearance_005df040(void* object) {
    auto* const words = static_cast<volatile std::uint32_t*>(object);
    auto* const first = reinterpret_cast<PersistentObject*>(words[0x0c / 4]);
    words[0] = reinterpret_cast<std::uint32_t>(appearance_table_006f88e8);
    PersistentObject::release(first);
    for (std::uint32_t index = 0x10 / 4; index != 0x28 / 4; ++index)
        PersistentObject::release(reinterpret_cast<PersistentObject*>(words[index]));
    for (std::uint32_t index = 0x0c / 4; index != 0x28 / 4; ++index)
        words[index] = 0;
    dispose_renderer_object_005d8c20(object);
}
#pragma optimize("", on)

// NR2003.exe 0x005e43b0. See docs/graphics.md.
__declspec(naked) void* __fastcall destroy_appearance_005e43b0(void*, void*, std::uint32_t) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL dispose_appearance_005df040
        TEST byte ptr [ESP + 08h],01h
        JZ loc_005e43cc
        TEST ESI,ESI
        JZ loc_005e43cc
        PUSH ESI
        CALL _memFree
        ADD ESP,04h
    loc_005e43cc:
        MOV EAX,ESI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005d8770. See docs/graphics.md.
__declspec(naked) void* __cdecl create_appearance_005d8770() {
    __asm {
        PUSH ECX
        LEA EAX,[ESP]
        PUSH 09dh
        PUSH EAX
        CALL _memAlloc
        ADD ESP,08h
        TEST EAX,EAX
        JZ loc_005d879d
        MOV ECX,dword ptr [ESP]
        TEST ECX,ECX
        JZ loc_005d879d
        CALL initialize_appearance_005ded30
        TEST EAX,EAX
        JZ loc_005d879b
        INC dword ptr [EAX + 04h]
    loc_005d879b:
        POP ECX
        RET
    loc_005d879d:
        XOR EAX,EAX
        POP ECX
        RET
    }
}

}
