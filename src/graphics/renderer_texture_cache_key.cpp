#include "renderer_texture_cache.h"
#include "core/crt_strings.h"
#include "core/task_thread.h"

using nr2003::core::compare_n_006c4fe0;
using nr2003::core::copy_n_006c4b00;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005e4880. See docs/graphics.md.
__declspec(naked) void* __fastcall texture_cache_key_005e4880(void*, void*, const char*, void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        PUSH ESI
        MOV ESI,ECX
        PUSH 0100h
        PUSH EAX
        PUSH ESI
        CALL copy_n_006c4b00
        MOV ECX,dword ptr [ESP + 018h]
        ADD ESP,0ch
        MOV EAX,ESI
        MOV EDX,dword ptr [ECX]
        MOV dword ptr [ESI + 0100h],EDX
        POP ESI
        RET 08h
    }
}

// NR2003.exe 0x005e48b0. See docs/graphics.md.
__declspec(naked) void* __fastcall copy_texture_cache_key_005e48b0(void*, void*, const void*) {
    __asm {
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0ch]
        MOV ESI,ECX
        PUSH 0100h
        PUSH EDI
        PUSH ESI
        CALL copy_n_006c4b00
        MOV EAX,dword ptr [EDI + 0100h]
        ADD ESP,0ch
        MOV dword ptr [ESI + 0100h],EAX
        MOV EAX,ESI
        POP EDI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005e49e0. See docs/graphics.md.
__declspec(naked) bool __fastcall texture_cache_less_005e49e0(void*, void*, const void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        PUSH EBX
        CMP ECX,EAX
        MOV BL,01h
        JZ loc_005e4a04
        PUSH 0100h
        PUSH EAX
        PUSH ECX
        CALL compare_n_006c4fe0
        ADD ESP,0ch
        TEST EAX,EAX
        JL loc_005e4a04
        XOR AL,AL
        POP EBX
        RET 04h
    loc_005e4a04:
        MOV AL,BL
        POP EBX
        RET 04h
    }
}

}

