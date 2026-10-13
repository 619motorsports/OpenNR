#include "renderer_triangles.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005e2660. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall archive_triangle_strip_005e2660(void*, void*, Archive*) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0ch]
        PUSH EDI
        PUSH ESI
        MOV EBX,ECX
        CALL archive_renderer_node_base_005e25f0
        MOV EDI,01h
        CMP EAX,EDI
        JZ loc_005e2680
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        RET 04h
    loc_005e2680:
        LEA EAX,[ESP + 010h]
        PUSH 04h
        PUSH EAX
        MOV ECX,ESI
        MOV dword ptr [ESP + 018h],EDI
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e269c
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005e269c:
        MOV EAX,dword ptr [ESI + 05h]
        TEST EAX,EAX
        JNZ loc_005e26b1
        CMP dword ptr [ESP + 010h],EDI
        JZ loc_005e26b1
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        RET 04h
    loc_005e26b1:
        LEA EDI,[EBX + 010h]
        PUSH 04h
        PUSH EDI
        MOV ECX,ESI
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e26c8
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005e26c8:
        MOV EDI,dword ptr [EDI]
        CMP EDI,04098h
        JLE loc_005e26da
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        RET 04h
    loc_005e26da:
        LEA ECX,[EDI*04h + 00h]
        ADD EBX,014h
        PUSH ECX
        PUSH EBX
        MOV ECX,ESI
        CALL Archive::transferPointer
        NEG EAX
        SBB EAX,EAX
        POP EDI
        POP ESI
        POP EBX
        NEG EAX
        RET 04h
    }
}

// NR2003.exe 0x005e2700. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall archive_triangle_fan_005e2700(void*, void*, Archive*) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0ch]
        PUSH EDI
        PUSH ESI
        MOV EBX,ECX
        CALL archive_renderer_node_base_005e25f0
        MOV EDI,01h
        CMP EAX,EDI
        JZ loc_005e2720
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        RET 04h
    loc_005e2720:
        LEA EAX,[ESP + 010h]
        PUSH 04h
        PUSH EAX
        MOV ECX,ESI
        MOV dword ptr [ESP + 018h],EDI
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e273c
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005e273c:
        MOV EAX,dword ptr [ESI + 05h]
        TEST EAX,EAX
        JNZ loc_005e2751
        CMP dword ptr [ESP + 010h],EDI
        JZ loc_005e2751
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        RET 04h
    loc_005e2751:
        LEA EDI,[EBX + 010h]
        PUSH 04h
        PUSH EDI
        MOV ECX,ESI
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e2768
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005e2768:
        MOV EDI,dword ptr [EDI]
        CMP EDI,04098h
        JLE loc_005e277a
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        RET 04h
    loc_005e277a:
        LEA ECX,[EDI*04h + 00h]
        ADD EBX,014h
        PUSH ECX
        PUSH EBX
        MOV ECX,ESI
        CALL Archive::transferPointer
        NEG EAX
        SBB EAX,EAX
        POP EDI
        POP ESI
        POP EBX
        NEG EAX
        RET 04h
    }
}

}
