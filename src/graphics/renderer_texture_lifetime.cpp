#include "renderer_texture_descriptor.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005deac0. See docs/graphics.md.
__declspec(naked) void* __fastcall initialize_texture_descriptor_005deac0(void*) {
    __asm {
        MOV EDX,ECX
        CALL initialize_renderer_object_005d8c00
        XOR EAX,EAX
        MOV byte ptr [EDX + 015h],01h
        MOV dword ptr [EDX + 0ch],EAX
        MOV dword ptr [EDX + 010h],EAX
        MOV byte ptr [EDX + 014h],AL
        MOV dword ptr [EDX],offset texture_descriptor_table_006f88c8
        MOV EAX,EDX
        RET
    }
}

// NR2003.exe 0x005deb50. See docs/graphics.md.
__declspec(naked) void __fastcall dispose_texture_descriptor_005deb50(void*) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        MOV EAX,dword ptr [ESI + 010h]
        MOV dword ptr [ESI],offset texture_descriptor_table_006f88c8
        TEST EAX,EAX
        JZ loc_005deb69
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005deb69:
        MOV ECX,dword ptr [ESI + 0ch]
        MOV dword ptr [ESI + 010h],00h
        TEST ECX,ECX
        JZ loc_005deb8a
        MOV EDX,dword ptr [ECX + 04h]
        DEC EDX
        MOV EAX,EDX
        MOV dword ptr [ECX + 04h],EDX
        TEST EAX,EAX
        JG loc_005deb8a
        MOV EAX,dword ptr [ECX]
        PUSH 01h
        CALL dword ptr [EAX]
    loc_005deb8a:
        MOV dword ptr [ESI + 0ch],00h
        MOV ECX,ESI
        POP ESI
        JMP dispose_renderer_object_005d8c20
    }
}

// NR2003.exe 0x005e4370. See docs/graphics.md.
__declspec(naked) void* __fastcall destroy_texture_descriptor_005e4370(void*, void*, std::uint32_t) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL dispose_texture_descriptor_005deb50
        TEST byte ptr [ESP + 08h],01h
        JZ loc_005e438c
        TEST ESI,ESI
        JZ loc_005e438c
        PUSH ESI
        CALL _memFree
        ADD ESP,04h
    loc_005e438c:
        MOV EAX,ESI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005d8700. See docs/graphics.md.
__declspec(naked) void* __cdecl create_texture_descriptor_005d8700() {
    __asm {
        PUSH ECX
        LEA EAX,[ESP]
        PUSH 016h
        PUSH EAX
        CALL _memAlloc
        ADD ESP,08h
        TEST EAX,EAX
        JZ loc_005d872a
        MOV ECX,dword ptr [ESP]
        TEST ECX,ECX
        JZ loc_005d872a
        CALL initialize_texture_descriptor_005deac0
        TEST EAX,EAX
        JZ loc_005d8728
        INC dword ptr [EAX + 04h]
    loc_005d8728:
        POP ECX
        RET
    loc_005d872a:
        XOR EAX,EAX
        POP ECX
        RET
    }
}

// NR2003.exe 0x005deae0. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall set_texture_filename_005deae0(void*, void*, const char*) {
    __asm {
        PUSH EBX
        MOV EBX,ECX
        PUSH ESI
        PUSH EDI
        MOV EAX,dword ptr [EBX + 010h]
        TEST EAX,EAX
        JZ loc_005deafc
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
        MOV dword ptr [EBX + 010h],00h
    loc_005deafc:
        MOV ESI,dword ptr [ESP + 010h]
        OR ECX,0ffffffffh
        MOV EDI,ESI
        XOR EAX,EAX
        REPNE SCASB
        NOT ECX
        LEA EAX,[ESP + 010h]
        PUSH ECX
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 018h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [EBX + 010h],EAX
        JZ loc_005deb43
        MOV ECX,ESI
        SUB EAX,ESI
    loc_005deb2e:
        MOV DL,byte ptr [ECX]
        MOV byte ptr [EAX + ECX*01h],DL
        INC ECX
        TEST DL,DL
        JNZ loc_005deb2e
        POP EDI
        POP ESI
        MOV EAX,01h
        POP EBX
        RET 04h
    loc_005deb43:
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        RET 04h
    }
}

}

