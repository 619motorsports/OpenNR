#include "renderer_texture_callers.h"
#include "menus/bff_input.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005d39d0. See docs/graphics.md.
__declspec(naked) bool __cdecl bind_texture_image_005d39d0(void*, void**, std::uint32_t) {
    __asm {
        PUSH ESI
        MOV ESI,dword ptr [ESP + 08h]
        PUSH EDI
        MOV EDI,01h
        MOV ECX,dword ptr [ESI + 018h]
        TEST ECX,ECX
        JZ loc_005d39ee
        MOV EAX,dword ptr [ESP + 010h]
        MOV dword ptr [EAX],ECX
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX]
        JMP loc_005d3a11
    loc_005d39ee:
        MOV ECX,dword ptr [renderer_00f5e874]
        TEST ECX,ECX
        JZ loc_005d3a0f
        MOV EDX,dword ptr [ESP + 014h]
        MOV EAX,dword ptr [ECX]
        PUSH EDX
        MOV EDX,dword ptr [ESP + 014h]
        PUSH ESI
        PUSH EDX
        CALL dword ptr [EAX + 0f4h]
        MOV EDI,EAX
        JMP loc_005d3a11
    loc_005d3a0f:
        XOR EDI,EDI
    loc_005d3a11:
        MOV ECX,dword ptr [ESI + 04h]
        DEC ECX
        MOV EAX,ECX
        MOV dword ptr [ESI + 04h],ECX
        TEST EAX,EAX
        JG loc_005d3a26
        MOV EAX,dword ptr [ESI]
        PUSH 01h
        MOV ECX,ESI
        CALL dword ptr [EAX]
    loc_005d3a26:
        XOR EAX,EAX
        CMP EDI,01h
        POP EDI
        POP ESI
        SETZ AL
        RET
    }
}

}

