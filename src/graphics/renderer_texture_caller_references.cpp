#include "renderer_texture_callers.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005d3e50. See docs/graphics.md.
__declspec(naked) void __cdecl retain_graphics_object_005d3e50(void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        INC dword ptr [EAX + 04h]
        RET
    }
}

// NR2003.exe 0x005d3e60. See docs/graphics.md.
__declspec(naked) bool __cdecl release_graphics_object_005d3e60(void*) {
    __asm {
        MOV ECX,dword ptr [ESP + 04h]
        MOV EAX,dword ptr [ECX + 04h]
        DEC EAX
        TEST EAX,EAX
        MOV dword ptr [ECX + 04h],EAX
        JG loc_005d3e78
        MOV EAX,dword ptr [ECX]
        PUSH 01h
        CALL dword ptr [EAX]
        MOV AL,01h
        RET
    loc_005d3e78:
        XOR AL,AL
        RET
    }
}

// NR2003.exe 0x005d3e80. See docs/graphics.md.
__declspec(naked) void __cdecl retain_graphics_object_005d3e80(void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        INC dword ptr [EAX + 04h]
        RET
    }
}

// NR2003.exe 0x005d3e90. See docs/graphics.md.
__declspec(naked) bool __cdecl release_graphics_object_005d3e90(void*) {
    __asm {
        MOV ECX,dword ptr [ESP + 04h]
        MOV EAX,dword ptr [ECX + 04h]
        DEC EAX
        TEST EAX,EAX
        MOV dword ptr [ECX + 04h],EAX
        JG loc_005d3ea8
        MOV EAX,dword ptr [ECX]
        PUSH 01h
        CALL dword ptr [EAX]
        MOV AL,01h
        RET
    loc_005d3ea8:
        XOR AL,AL
        RET
    }
}

}

