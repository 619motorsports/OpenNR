#include "renderer_texture_cache.h"
#include "main_image.h"
#include "menus/bff_input.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005e9f60. See docs/graphics.md.
__declspec(naked) void __fastcall finish_texture_image_005e9f60(void*, void*, std::uint32_t) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        MOV ECX,dword ptr [renderer_00f5e874]
        TEST ECX,ECX
        JZ loc_005e9f8b
        MOV EDX,dword ptr [ESP + 08h]
        MOV EAX,dword ptr [ECX]
        PUSH EDX
        LEA EDX,[ESI + 018h]
        PUSH ESI
        PUSH EDX
        CALL dword ptr [EAX + 0f4h]
        CMP EAX,01h
        JNZ loc_005e9f8b
        MOV ECX,ESI
        CALL clear_texture_image_surfaces_005e92a0
    loc_005e9f8b:
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005e92a0. See docs/graphics.md.
__declspec(naked) void __fastcall clear_texture_image_surfaces_005e92a0(void*) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        PUSH EDI
        MOV EDI,dword ptr [ESI + 028h]
        DEC EDI
        JS loc_005e92c0
    loc_005e92aa:
        MOV EAX,dword ptr [ESI + 030h]
        MOV EAX,dword ptr [EAX + EDI*04h]
        TEST EAX,EAX
        JZ loc_005e92bd
        PUSH EAX
        CALL release_main_surface_005eba40
        ADD ESP,04h
    loc_005e92bd:
        DEC EDI
        JNS loc_005e92aa
    loc_005e92c0:
        MOV EAX,dword ptr [ESI + 030h]
        MOV dword ptr [ESI + 028h],00h
        TEST EAX,EAX
        JZ loc_005e92d7
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005e92d7:
        MOV dword ptr [ESI + 030h],00h
        POP EDI
        POP ESI
        RET
    }
}

}

