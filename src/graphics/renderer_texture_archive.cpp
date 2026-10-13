#include "renderer_texture_descriptor.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005e29e0. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall archive_texture_descriptor_005e29e0(void*, void*, Archive*) {
    __asm {
        SUB ESP,08h
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 018h]
        PUSH EDI
        MOV ESI,ECX
        CALL archive_renderer_object_005e0300
        CMP EAX,01h
        JZ loc_005e2a02
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        ADD ESP,08h
        RET 04h
    loc_005e2a02:
        LEA EAX,[ESP + 0ch]
        PUSH 04h
        PUSH EAX
        MOV ECX,EDI
        MOV dword ptr [ESP + 014h],02h
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e2a25
        POP EDI
        POP ESI
        POP EBX
        ADD ESP,08h
        RET 04h
    loc_005e2a25:
        LEA ECX,[ESI + 010h]
        PUSH ECX
        MOV ECX,EDI
        CALL Archive::transferString
        TEST EAX,EAX
        JNZ loc_005e2a3d
        POP EDI
        POP ESI
        POP EBX
        ADD ESP,08h
        RET 04h
    loc_005e2a3d:
        MOV EAX,dword ptr [EDI + 05h]
        TEST EAX,EAX
        JNZ loc_005e2acb
        CMP dword ptr [ESP + 0ch],02h
        JGE loc_005e2acb
        LEA EBX,[ESI + 014h]
        MOV byte ptr [EBX],00h
    loc_005e2a55:
        MOV EAX,dword ptr [EDI + 05h]
        TEST EAX,EAX
        JNZ loc_005e2afd
        LEA EDX,[ESP + 018h]
        MOV dword ptr [ESP + 018h],00h
        PUSH EDX
        CALL fileGetFailedLoadCallback
        MOV AL,byte ptr [EBX]
        ADD ESP,04h
        TEST AL,AL
        JZ loc_005e2b0b
        MOV EAX,dword ptr [ESP + 018h]
        TEST EAX,EAX
        JZ loc_005e2b0b
        CALL filePushDir
    loc_005e2a90:
        PUSH 00h
        CALL dword ptr [ESP + 01ch]
        ADD ESP,04h
        CMP EAX,02h
        JNZ loc_005e2ae9
        MOV AL,byte ptr [EDI + 0ah]
        MOV EDX,dword ptr [ESI]
        MOV byte ptr [ESP + 010h],AL
        MOV ECX,ESI
        MOV EAX,dword ptr [ESP + 010h]
        PUSH EAX
        PUSH 00h
        CALL dword ptr [EDX + 018h]
        CMP EAX,01h
        JNZ loc_005e2a90
        CALL filePopDir
        POP EDI
        POP ESI
        MOV EAX,01h
        POP EBX
        ADD ESP,08h
        RET 04h
    loc_005e2acb:
        LEA EBX,[ESI + 014h]
        PUSH 01h
        PUSH EBX
        MOV ECX,EDI
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e2a55
        POP EDI
        POP ESI
        POP EBX
        ADD ESP,08h
        RET 04h
    loc_005e2ae9:
        TEST EAX,EAX
        JNZ loc_005e2a90
        CALL filePopDir
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        ADD ESP,08h
        RET 04h
    loc_005e2afd:
        POP EDI
        POP ESI
        MOV EAX,01h
        POP EBX
        ADD ESP,08h
        RET 04h
    loc_005e2b0b:
        MOV CL,byte ptr [EDI + 0ah]
        MOV EDX,dword ptr [ESI]
        MOV byte ptr [ESP + 010h],CL
        MOV ECX,ESI
        MOV EAX,dword ptr [ESP + 010h]
        PUSH EAX
        PUSH 00h
        CALL dword ptr [EDX + 018h]
        CMP EAX,01h
        JZ loc_005e2afd
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        ADD ESP,08h
        RET 04h
    }
}

}

