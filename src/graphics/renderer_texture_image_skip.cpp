#include "renderer_texture_image.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005ea460. See docs/graphics.md.
__declspec(naked) std::uint32_t __stdcall skip_texture_surfaces_005ea460(PapyFile*) {
    __asm {
        SUB ESP,020h
        MOV ECX,08h
        XOR EAX,EAX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 028h]
        PUSH EDI
        LEA EDI,[ESP + 08h]
        REP STOSD
        LEA EAX,[ESP + 08h]
        PUSH 02h
        PUSH EAX
        PUSH ESI
        CALL _fileReadExact
        ADD ESP,0ch
        CMP EAX,01h
        JNZ loc_005ea4e4
        MOV EAX,dword ptr [ESP + 08h]
        CMP AX,02h
        JZ loc_005ea4a1
        CMP AX,03h
        JZ loc_005ea4a1
        CMP AX,04h
        JNZ loc_005ea4e4
    loc_005ea4a1:
        LEA ECX,[ESP + 0ah]
        PUSH 01eh
        PUSH ECX
        PUSH ESI
        CALL _fileReadExact
        ADD ESP,0ch
        CMP EAX,01h
        JNZ loc_005ea4e4
        MOV EAX,dword ptr [ESP + 018h]
        XOR EDI,EDI
        TEST EAX,EAX
        JLE loc_005ea4d7
    loc_005ea4c0:
        PUSH ESI
        CALL skip_main_surface_005eb9c0
        ADD ESP,04h
        CMP EAX,01h
        JNZ loc_005ea4e4
        MOV EAX,dword ptr [ESP + 018h]
        INC EDI
        CMP EDI,EAX
        JL loc_005ea4c0
    loc_005ea4d7:
        POP EDI
        MOV EAX,01h
        POP ESI
        ADD ESP,020h
        RET 04h
    loc_005ea4e4:
        POP EDI
        XOR EAX,EAX
        POP ESI
        ADD ESP,020h
        RET 04h
    }
}

}

