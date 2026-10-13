#include "renderer_appearance.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005ded30. See docs/graphics.md.
__declspec(naked) void* __fastcall initialize_appearance_005ded30(void*) {
    __asm {
        PUSH ESI
        MOV EDX,ECX
        CALL initialize_renderer_object_005d8c00
        MOV EAX,03f800000h
        XOR ECX,ECX
        MOV dword ptr [EDX + 090h],EAX
        MOV dword ptr [EDX + 094h],EAX
        MOV dword ptr [EDX + 098h],EAX
        MOV dword ptr [EDX + 0ch],ECX
        MOV dword ptr [EDX + 010h],ECX
        MOV dword ptr [EDX + 014h],ECX
        MOV dword ptr [EDX + 018h],ECX
        MOV dword ptr [EDX + 01ch],ECX
        MOV dword ptr [EDX + 020h],ECX
        MOV dword ptr [EDX + 024h],ECX
        MOV dword ptr [EDX + 070h],ECX
        MOV dword ptr [EDX + 074h],ECX
        MOV dword ptr [EDX + 078h],ECX
        MOV dword ptr [EDX + 07ch],ECX
        MOV dword ptr [EDX + 080h],ECX
        MOV dword ptr [EDX + 084h],03ff00000h
        MOV dword ptr [EDX + 088h],ECX
        MOV dword ptr [EDX + 08ch],0ffffffffh
        MOV byte ptr [EDX + 09ch],CL
        MOV dword ptr [EDX],offset appearance_table_006f88e8
        LEA EAX,[EDX + 040h]
        MOV ESI,03h
    loc_005deda6:
        MOV dword ptr [EAX + -018h],ECX
        MOV dword ptr [EAX + -014h],ECX
        MOV dword ptr [EAX],ECX
        MOV dword ptr [EAX + 04h],ECX
        MOV dword ptr [EAX + 018h],ECX
        MOV dword ptr [EAX + 01ch],ECX
        ADD EAX,08h
        DEC ESI
        JNZ loc_005deda6
        MOV EAX,EDX
        POP ESI
        RET
    }
}

// NR2003.exe 0x005df040. See docs/graphics.md.
__declspec(naked) void __fastcall dispose_appearance_005df040(void*) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        MOV EAX,dword ptr [ESI + 0ch]
        MOV dword ptr [ESI],offset appearance_table_006f88e8
        PUSH EAX
        CALL PersistentObject::release
        MOV ECX,dword ptr [ESI + 010h]
        PUSH ECX
        CALL PersistentObject::release
        MOV EDX,dword ptr [ESI + 014h]
        PUSH EDX
        CALL PersistentObject::release
        MOV EAX,dword ptr [ESI + 018h]
        PUSH EAX
        CALL PersistentObject::release
        MOV ECX,dword ptr [ESI + 01ch]
        PUSH ECX
        CALL PersistentObject::release
        MOV EDX,dword ptr [ESI + 020h]
        PUSH EDX
        CALL PersistentObject::release
        MOV EAX,dword ptr [ESI + 024h]
        PUSH EAX
        CALL PersistentObject::release
        ADD ESP,01ch
        XOR EAX,EAX
        MOV dword ptr [ESI + 0ch],EAX
        MOV dword ptr [ESI + 010h],EAX
        MOV dword ptr [ESI + 014h],EAX
        MOV dword ptr [ESI + 018h],EAX
        MOV dword ptr [ESI + 01ch],EAX
        MOV dword ptr [ESI + 020h],EAX
        MOV dword ptr [ESI + 024h],EAX
        MOV ECX,ESI
        POP ESI
        JMP dispose_renderer_object_005d8c20
    }
}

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
