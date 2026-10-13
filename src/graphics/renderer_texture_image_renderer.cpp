#include "renderer_texture_image.h"
#include "menus/bff_input.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005e9a00. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall read_texture_image_005e9a00(void*, void*, PapyFile*, const char*, std::uint32_t) {
    __asm {
        MOV EAX,[renderer_00f5e874]
        PUSH ESI
        TEST EAX,EAX
        PUSH EDI
        MOV ESI,ECX
        JZ loc_005e9a9f
        MOV EAX,dword ptr [ESP + 010h]
        MOV EDI,dword ptr [ESP + 0ch]
        PUSH EAX
        PUSH EDI
        CALL prepare_texture_names_005e9850
        MOV ECX,dword ptr [ESI + 014h]
        MOV EDX,dword ptr [ESI + 010h]
        PUSH ECX
        PUSH EDX
        PUSH EDI
        CALL read_texture_header_005e9740
        ADD ESP,0ch
        MOV dword ptr [ESI + 08h],EAX
        TEST EAX,EAX
        JZ loc_005e9a71
        MOV EDI,dword ptr [ESP + 014h]
        MOV ECX,dword ptr [renderer_00f5e874]
        PUSH EDI
        PUSH EAX
        MOV EDX,dword ptr [ECX]
        LEA EAX,[ESI + 018h]
        PUSH EAX
        CALL dword ptr [EDX + 0f8h]
        CMP EAX,01h
        JNZ loc_005e9a5a
        POP EDI
        POP ESI
        RET 0ch
    loc_005e9a5a:
        MOV EAX,dword ptr [ESI + 08h]
        TEST EAX,EAX
        JZ loc_005e9a6a
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005e9a6a:
        MOV dword ptr [ESI + 08h],00h
    loc_005e9a71:
        MOV EAX,dword ptr [ESI + 010h]
        TEST EAX,EAX
        JZ loc_005e9a81
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005e9a81:
        MOV EAX,dword ptr [ESI + 014h]
        TEST EAX,EAX
        JZ loc_005e9a91
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005e9a91:
        MOV dword ptr [ESI + 010h],00h
        MOV dword ptr [ESI + 014h],00h
    loc_005e9a9f:
        POP EDI
        XOR EAX,EAX
        POP ESI
        RET 0ch
    }
}

}

