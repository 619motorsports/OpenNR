#include "renderer_texture_cache.h"
#include "core/crt_strings.h"

using nr2003::core::compare_n_006c4fe0;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005e45a0. See docs/graphics.md.
__declspec(naked) void* __fastcall texture_cache_end_005e45a0(void*, void*, void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        ADD ECX,04h
        MOV dword ptr [EAX],ECX
        RET 04h
    }
}

// NR2003.exe 0x005e45b0. See docs/graphics.md.
__declspec(naked) void* __fastcall texture_cache_find_005e45b0(void*, void*, void*, const char*) {
    __asm {
        PUSH EBX
        PUSH EBP
        MOV EBP,ECX
        PUSH ESI
        XOR EBX,EBX
        PUSH EDI
        MOV ESI,dword ptr [EBP + 0ch]
        TEST ESI,ESI
        JZ loc_005e4616
        MOV EDI,dword ptr [ESP + 018h]
    loc_005e45c3:
        LEA EAX,[ESI + 010h]
        CMP EAX,EDI
        JZ loc_005e45dd
        PUSH 0100h
        PUSH EDI
        PUSH EAX
        CALL compare_n_006c4fe0
        ADD ESP,0ch
        TEST EAX,EAX
        JGE loc_005e45e2
    loc_005e45dd:
        MOV ESI,dword ptr [ESI + 0ch]
        JMP loc_005e45e7
    loc_005e45e2:
        MOV EBX,ESI
        MOV ESI,dword ptr [ESI + 08h]
    loc_005e45e7:
        TEST ESI,ESI
        JNZ loc_005e45c3
        TEST EBX,EBX
        JZ loc_005e4616
        LEA EAX,[EBX + 010h]
        CMP EDI,EAX
        JZ loc_005e4616
        PUSH 0100h
        PUSH EAX
        PUSH EDI
        CALL compare_n_006c4fe0
        ADD ESP,0ch
        TEST EAX,EAX
        JL loc_005e4616
        MOV EAX,dword ptr [ESP + 014h]
        POP EDI
        POP ESI
        POP EBP
        MOV dword ptr [EAX],EBX
        POP EBX
        RET 08h
    loc_005e4616:
        MOV EAX,dword ptr [ESP + 014h]
        ADD EBP,04h
        POP EDI
        POP ESI
        MOV dword ptr [EAX],EBP
        POP EBP
        POP EBX
        RET 08h
    }
}

}

