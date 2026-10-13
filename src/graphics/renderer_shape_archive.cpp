#include "renderer_shape.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005e0360. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall archive_child_node_005e0360(void*, void*, Archive*) {
    __asm {
        PUSH ESI
        MOV ESI,dword ptr [ESP + 08h]
        PUSH ESI
        CALL archive_renderer_object_005e0300
        CMP EAX,01h
        JZ loc_005e0376
        XOR EAX,EAX
        POP ESI
        RET 04h
    loc_005e0376:
        LEA EAX,[ESP + 08h]
        PUSH 04h
        PUSH EAX
        MOV ECX,ESI
        MOV dword ptr [ESP + 010h],01h
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e0394
        POP ESI
        RET 04h
    loc_005e0394:
        MOV EAX,dword ptr [ESI + 05h]
        TEST EAX,EAX
        JNZ loc_005e03a8
        CMP dword ptr [ESP + 08h],01h
        JZ loc_005e03a8
        XOR EAX,EAX
        POP ESI
        RET 04h
    loc_005e03a8:
        MOV EAX,01h
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005e2fb0. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall archive_shape_descriptor_005e2fb0(void*, void*, Archive*) {
    __asm {
        PUSH ESI
        MOV ESI,dword ptr [ESP + 08h]
        PUSH EDI
        PUSH ESI
        MOV EDI,ECX
        CALL archive_child_node_005e0360
        CMP EAX,01h
        JZ loc_005e2fca
        POP EDI
        XOR EAX,EAX
        POP ESI
        RET 04h
    loc_005e2fca:
        LEA EAX,[ESP + 0ch]
        PUSH 04h
        PUSH EAX
        MOV ECX,ESI
        MOV dword ptr [ESP + 014h],01h
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e2fe9
        POP EDI
        POP ESI
        RET 04h
    loc_005e2fe9:
        MOV EAX,dword ptr [ESI + 05h]
        TEST EAX,EAX
        JNZ loc_005e2ffe
        CMP dword ptr [ESP + 0ch],01h
        JZ loc_005e2ffe
        POP EDI
        XOR EAX,EAX
        POP ESI
        RET 04h
    loc_005e2ffe:
        LEA ECX,[EDI + 0ch]
        PUSH ECX
        MOV ECX,ESI
        CALL Archive::transferPersistentObject
        TEST EAX,EAX
        JNZ loc_005e3012
        POP EDI
        POP ESI
        RET 04h
    loc_005e3012:
        ADD EDI,010h
        MOV ECX,ESI
        PUSH EDI
        CALL Archive::transferPersistentObject
        NEG EAX
        SBB EAX,EAX
        POP EDI
        NEG EAX
        POP ESI
        RET 04h
    }
}

}
