#include "renderer_appearance.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// Original zero-filled callback storage. No replacement callback is supplied.
void* appearance_archive_callback_00f6e3e0 = nullptr;

// NR2003.exe 0x005e2df0. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall archive_appearance_005e2df0(void*, void*, Archive*) {
    __asm {
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0ch]
        MOV ESI,ECX
        PUSH EDI
        CALL archive_renderer_object_005e0300
        CMP EAX,01h
        JZ loc_005e2e0a
        POP EDI
        XOR EAX,EAX
        POP ESI
        RET 04h
    loc_005e2e0a:
        LEA EAX,[ESP + 0ch]
        PUSH 04h
        PUSH EAX
        MOV ECX,EDI
        MOV dword ptr [ESP + 014h],02h
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e2e29
        POP EDI
        POP ESI
        RET 04h
    loc_005e2e29:
        MOV EAX,dword ptr [EDI + 05h]
        TEST EAX,EAX
        JNZ loc_005e2e3e
        CMP dword ptr [ESP + 0ch],02h
        JLE loc_005e2e3e
        POP EDI
        XOR EAX,EAX
        POP ESI
        RET 04h
    loc_005e2e3e:
        LEA ECX,[ESI + 0ch]
        PUSH ECX
        MOV ECX,EDI
        CALL Archive::transferPersistentObject
        TEST EAX,EAX
        JNZ loc_005e2e52
        POP EDI
        POP ESI
        RET 04h
    loc_005e2e52:
        LEA EDX,[ESI + 010h]
        MOV ECX,EDI
        PUSH EDX
        CALL Archive::transferPersistentObject
        TEST EAX,EAX
        JNZ loc_005e2e66
        POP EDI
        POP ESI
        RET 04h
    loc_005e2e66:
        LEA EAX,[ESI + 014h]
        MOV ECX,EDI
        PUSH EAX
        CALL Archive::transferPersistentObject
        TEST EAX,EAX
        JNZ loc_005e2e7a
        POP EDI
        POP ESI
        RET 04h
    loc_005e2e7a:
        LEA ECX,[ESI + 018h]
        PUSH ECX
        MOV ECX,EDI
        CALL Archive::transferPersistentObject
        TEST EAX,EAX
        JNZ loc_005e2e8e
        POP EDI
        POP ESI
        RET 04h
    loc_005e2e8e:
        LEA EDX,[ESI + 01ch]
        MOV ECX,EDI
        PUSH EDX
        CALL Archive::transferPersistentObject
        TEST EAX,EAX
        JNZ loc_005e2ea2
        POP EDI
        POP ESI
        RET 04h
    loc_005e2ea2:
        LEA EAX,[ESI + 020h]
        MOV ECX,EDI
        PUSH EAX
        CALL Archive::transferPersistentObject
        TEST EAX,EAX
        JNZ loc_005e2eb6
        POP EDI
        POP ESI
        RET 04h
    loc_005e2eb6:
        MOV EAX,dword ptr [EDI + 05h]
        TEST EAX,EAX
        JNZ loc_005e2ee1
        CMP dword ptr [ESP + 0ch],02h
        JGE loc_005e2ee1
        MOV dword ptr [ESI + 024h],00h
    loc_005e2ecb:
        LEA EDX,[ESI + 028h]
        PUSH 018h
        PUSH EDX
        MOV ECX,EDI
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e2ef5
        POP EDI
        POP ESI
        RET 04h
    loc_005e2ee1:
        LEA ECX,[ESI + 024h]
        PUSH ECX
        MOV ECX,EDI
        CALL Archive::transferPersistentObject
        TEST EAX,EAX
        JNZ loc_005e2ecb
        POP EDI
        POP ESI
        RET 04h
    loc_005e2ef5:
        LEA EAX,[ESI + 040h]
        PUSH 018h
        PUSH EAX
        MOV ECX,EDI
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e2f0b
        POP EDI
        POP ESI
        RET 04h
    loc_005e2f0b:
        LEA ECX,[ESI + 058h]
        PUSH 018h
        PUSH ECX
        MOV ECX,EDI
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e2f21
        POP EDI
        POP ESI
        RET 04h
    loc_005e2f21:
        LEA EDX,[ESI + 070h]
        PUSH 08h
        PUSH EDX
        MOV ECX,EDI
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e2f37
        POP EDI
        POP ESI
        RET 04h
    loc_005e2f37:
        LEA EAX,[ESI + 078h]
        PUSH 08h
        PUSH EAX
        MOV ECX,EDI
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e2f4d
        POP EDI
        POP ESI
        RET 04h
    loc_005e2f4d:
        LEA ECX,[ESI + 080h]
        PUSH 08h
        PUSH ECX
        MOV ECX,EDI
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e2f66
        POP EDI
        POP ESI
        RET 04h
    loc_005e2f66:
        LEA EDX,[ESI + 088h]
        PUSH 04h
        PUSH EDX
        MOV ECX,EDI
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ loc_005e2f7f
        POP EDI
        POP ESI
        RET 04h
    loc_005e2f7f:
        MOV dword ptr [ESI + 08ch],0ffffffffh
        MOV EAX,[appearance_archive_callback_00f6e3e0]
        TEST EAX,EAX
        JZ loc_005e2f98
        PUSH ESI
        CALL EAX
        ADD ESP,04h
    loc_005e2f98:
        POP EDI
        MOV EAX,01h
        POP ESI
        RET 04h
    }
}

}
