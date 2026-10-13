#include "renderer_clone_methods.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005e0300. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall archive_renderer_object_005e0300(void*, void*, Archive*) {
    __asm {
        PUSH ECX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0ch]
        PUSH EDI
        LEA EAX,[ESP + 08h]
        MOV EDI,ECX
        PUSH 04h
        PUSH EAX
        MOV ECX,ESI
        MOV dword ptr [ESP + 010h],01h
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e0329
        POP EDI
        POP ESI
        POP ECX
        RET 04h
    loc_005e0329:
        MOV EAX,dword ptr [ESI + 05h]
        TEST EAX,EAX
        JNZ loc_005e033f
        CMP dword ptr [ESP + 08h],01h
        JZ loc_005e033f
        POP EDI
        XOR EAX,EAX
        POP ESI
        POP ECX
        RET 04h
    loc_005e033f:
        ADD EDI,08h
        MOV ECX,ESI
        PUSH EDI
        CALL Archive::transferString
        NEG EAX
        SBB EAX,EAX
        POP EDI
        NEG EAX
        POP ESI
        POP ECX
        RET 04h
    }
}

// NR2003.exe 0x005e25f0. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall archive_renderer_node_base_005e25f0(void*, void*, Archive*) {
    __asm {
        PUSH ESI
        MOV ESI,dword ptr [ESP + 08h]
        PUSH EDI
        PUSH ESI
        MOV EDI,ECX
        CALL archive_renderer_object_005e0300
        CMP EAX,01h
        JZ loc_005e260a
        POP EDI
        XOR EAX,EAX
        POP ESI
        RET 04h
    loc_005e260a:
        LEA EAX,[ESP + 0ch]
        PUSH 04h
        PUSH EAX
        MOV ECX,ESI
        MOV dword ptr [ESP + 014h],01h
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e2629
        POP EDI
        POP ESI
        RET 04h
    loc_005e2629:
        MOV EAX,dword ptr [ESI + 05h]
        TEST EAX,EAX
        JNZ loc_005e263e
        CMP dword ptr [ESP + 0ch],01h
        JZ loc_005e263e
        POP EDI
        XOR EAX,EAX
        POP ESI
        RET 04h
    loc_005e263e:
        ADD EDI,0ch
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

// NR2003.exe 0x005e27a0. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall archive_renderer_node_005e27a0(void*, void*, Archive*) {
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
        JZ loc_005e27c0
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        RET 04h
    loc_005e27c0:
        LEA EAX,[ESP + 010h]
        PUSH 04h
        PUSH EAX
        MOV ECX,ESI
        MOV dword ptr [ESP + 018h],EDI
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e27dc
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005e27dc:
        MOV EAX,dword ptr [ESI + 05h]
        TEST EAX,EAX
        JNZ loc_005e27f1
        CMP dword ptr [ESP + 010h],EDI
        JZ loc_005e27f1
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        RET 04h
    loc_005e27f1:
        LEA EDI,[EBX + 010h]
        PUSH 04h
        PUSH EDI
        MOV ECX,ESI
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e2808
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005e2808:
        MOV EDI,dword ptr [EDI]
        CMP EDI,04098h
        JLE loc_005e281a
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        RET 04h
    loc_005e281a:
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

// NR2003.exe 0x005e2960. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall archive_renderer_clone_005e2960(void*, void*, Archive*) {
    __asm {
        PUSH ESI
        MOV ESI,dword ptr [ESP + 08h]
        PUSH EDI
        PUSH ESI
        MOV EDI,ECX
        CALL archive_renderer_object_005e0300
        CMP EAX,01h
        JZ loc_005e297a
        POP EDI
        XOR EAX,EAX
        POP ESI
        RET 04h
    loc_005e297a:
        LEA EAX,[ESP + 0ch]
        PUSH 04h
        PUSH EAX
        MOV ECX,ESI
        MOV dword ptr [ESP + 014h],01h
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e2999
        POP EDI
        POP ESI
        RET 04h
    loc_005e2999:
        MOV EAX,dword ptr [ESI + 05h]
        TEST EAX,EAX
        JNZ loc_005e29ae
        CMP dword ptr [ESP + 0ch],01h
        JZ loc_005e29ae
        POP EDI
        XOR EAX,EAX
        POP ESI
        RET 04h
    loc_005e29ae:
        LEA ECX,[EDI + 0ch]
        PUSH ECX
        MOV ECX,ESI
        CALL Archive::transferPersistentObject
        TEST EAX,EAX
        JNZ loc_005e29c2
        POP EDI
        POP ESI
        RET 04h
    loc_005e29c2:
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
