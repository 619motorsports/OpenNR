#include "renderer_texture_descriptor.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005dece0. See docs/graphics.md.
__declspec(naked) void* __fastcall copy_texture_graph_005dece0(void*, void*, void*) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0ch]
        MOV EBX,ECX
        PUSH EBX
        MOV ECX,ESI
        MOV EAX,dword ptr [ESI]
        CALL dword ptr [EAX + 0ch]
        TEST EAX,EAX
        JNZ loc_005ded2b
        PUSH EDI
        CALL create_texture_descriptor_005d8700
        MOV EDI,EAX
        TEST EDI,EDI
        JZ loc_005ded28
        PUSH ESI
        PUSH EDI
        MOV ECX,EBX
        CALL copy_texture_data_005deba0
        TEST AL,AL
        PUSH EDI
        JNZ loc_005ded20
        CALL PersistentObject::release
        ADD ESP,04h
        XOR EDI,EDI
        MOV EAX,EDI
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005ded20:
        MOV EDX,dword ptr [ESI]
        PUSH EBX
        MOV ECX,ESI
        CALL dword ptr [EDX + 08h]
    loc_005ded28:
        MOV EAX,EDI
        POP EDI
    loc_005ded2b:
        POP ESI
        POP EBX
        RET 04h
    }
}

// NR2003.exe 0x005deba0. See docs/graphics.md.
__declspec(naked) bool __fastcall copy_texture_data_005deba0(void*, void*, void*, void*) {
    __asm {
        PUSH ECX
        MOV EAX,dword ptr [ESP + 0ch]
        PUSH EBX
        PUSH EBP
        MOV EBP,dword ptr [ESP + 010h]
        PUSH ESI
        PUSH EDI
        PUSH EAX
        PUSH EBP
        MOV ESI,ECX
        CALL copy_renderer_object_data_005d8cf0
        XOR EBX,EBX
        MOV byte ptr [ESP + 01ch],AL
        CMP AL,BL
        JZ loc_005decce
        MOV CL,byte ptr [ESI + 014h]
        MOV byte ptr [EBP + 014h],CL
        MOV DL,byte ptr [ESI + 015h]
        MOV byte ptr [EBP + 015h],DL
        MOV EDI,dword ptr [ESI + 010h]
        CMP EDI,EBX
        JZ loc_005dec16
        OR ECX,0ffffffffh
        XOR EAX,EAX
        REPNE SCASB
        NOT ECX
        LEA EAX,[ESP + 018h]
        PUSH ECX
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 020h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        CMP EAX,EBX
        MOV dword ptr [EBP + 010h],EAX
        JZ loc_005dec0e
        MOV EDX,dword ptr [ESI + 010h]
    loc_005dec02:
        MOV CL,byte ptr [EDX]
        INC EDX
        MOV byte ptr [EAX],CL
        INC EAX
        CMP CL,BL
        JNZ loc_005dec02
        JMP loc_005dec12
    loc_005dec0e:
        MOV byte ptr [ESP + 01ch],BL
    loc_005dec12:
        MOV AL,byte ptr [ESP + 01ch]
    loc_005dec16:
        CMP dword ptr [ESI + 0ch],EBX
        JZ loc_005decce
        CMP AL,BL
        JZ loc_005decce
        LEA ECX,[ESP + 010h]
        PUSH 042h
        PUSH ECX
        CALL _memAlloc
        ADD ESP,08h
        MOV EDI,01h
        TEST EAX,EAX
        JZ loc_005dec7b
        MOV EAX,dword ptr [ESP + 010h]
        CMP EAX,EBX
        JZ loc_005dec7b
        MOV dword ptr [EAX + 04h],EDI
        MOV dword ptr [EAX + 08h],EBX
        MOV dword ptr [EAX + 0ch],EBX
        MOV dword ptr [EAX + 010h],EBX
        MOV dword ptr [EAX + 014h],EBX
        MOV dword ptr [EAX + 018h],EBX
        MOV word ptr [EAX + 024h],DI
        MOV word ptr [EAX + 026h],DI
        MOV dword ptr [EAX + 028h],EBX
        MOV dword ptr [EAX + 030h],EBX
        MOV byte ptr [EAX + 034h],BL
        MOV dword ptr [EAX + 035h],EBX
        MOV dword ptr [EAX + 03dh],EBX
        MOV byte ptr [EAX + 041h],BL
        MOV dword ptr [EAX],offset texture_image_table_006f85d8
        JMP loc_005dec7d
    loc_005dec7b:
        XOR EAX,EAX
    loc_005dec7d:
        CMP EAX,EBX
        MOV dword ptr [EBP + 0ch],EAX
        JZ loc_005deccc
        MOV EDX,dword ptr [ESI + 010h]
        LEA EAX,[ESP + 018h]
        PUSH EDX
        PUSH EAX
        CALL libfileOpenRead
        ADD ESP,08h
        CMP EAX,EDI
        JNZ loc_005deccc
        MOV ECX,dword ptr [ESP + 018h]
        MOV EDX,dword ptr [ESI + 010h]
        PUSH EDI
        PUSH EBX
        PUSH EBX
        PUSH ECX
        MOV ECX,dword ptr [ESI + 0ch]
        PUSH EDX
        CALL load_texture_image_005ea190
        CMP EAX,EDI
        JNZ loc_005decb5
        MOV BL,byte ptr [ESP + 01ch]
    loc_005decb5:
        MOV EAX,dword ptr [ESP + 018h]
        PUSH EAX
        CALL fileClose
        ADD ESP,04h
        MOV AL,BL
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        POP ECX
        RET 08h
    loc_005deccc:
        XOR AL,AL
    loc_005decce:
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        POP ECX
        RET 08h
    }
}

}

