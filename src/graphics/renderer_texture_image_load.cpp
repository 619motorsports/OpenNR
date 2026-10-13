#include "renderer_texture_image.h"
#include "menus/bff_input.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005ea190. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall load_texture_image_005ea190(void*, void*, const char*, PapyFile*, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 014h]
        PUSH EAX
        PUSH EDI
        MOV ESI,ECX
        CALL prepare_texture_names_005e9850
        MOV EAX,dword ptr [ESI + 08h]
        TEST EAX,EAX
        JZ loc_005ea1b4
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005ea1b4:
        MOV ECX,dword ptr [ESI + 014h]
        MOV EDX,dword ptr [ESI + 010h]
        PUSH ECX
        PUSH EDX
        PUSH EDI
        CALL read_texture_header_005e9740
        ADD ESP,0ch
        MOV dword ptr [ESI + 08h],EAX
        TEST EAX,EAX
        JZ loc_005ea25d
        PUSH EDI
        CALL fileGetCurrentPosition
        ADD ESP,04h
        TEST EAX,EAX
        JLE loc_005ea1e0
        MOV dword ptr [ESI + 0ch],EAX
    loc_005ea1e0:
        MOV ECX,dword ptr [renderer_00f5e874]
        MOV BL,byte ptr [ESP + 018h]
        TEST ECX,ECX
        JZ loc_005ea234
        TEST BL,BL
        JNZ loc_005ea234
        MOV EDX,dword ptr [ESI + 08h]
        MOV EAX,dword ptr [ECX]
        PUSH 01h
        PUSH EDX
        LEA EDX,[ESI + 018h]
        PUSH EDX
        CALL dword ptr [EAX + 0f8h]
        CMP EAX,01h
        JNZ loc_005ea234
        MOV AL,byte ptr [ESP + 01ch]
        TEST AL,AL
        JZ loc_005ea24b
        MOV AL,byte ptr [ESP + 020h]
        TEST AL,AL
        JZ loc_005ea229
        TEST EDI,EDI
        JZ loc_005ea25d
        PUSH EDI
        MOV ECX,ESI
        CALL skip_texture_surfaces_005ea460
        TEST EAX,EAX
        JZ loc_005ea25d
    loc_005ea229:
        POP EDI
        POP ESI
        MOV EAX,01h
        POP EBX
        RET 014h
    loc_005ea234:
        TEST EDI,EDI
        JZ loc_005ea256
        TEST BL,BL
        SETZ AL
        PUSH EAX
        PUSH EDI
        MOV ECX,ESI
        CALL read_texture_surfaces_005ea270
        CMP EAX,01h
        JNZ loc_005ea256
    loc_005ea24b:
        POP EDI
        POP ESI
        MOV EAX,01h
        POP EBX
        RET 014h
    loc_005ea256:
        MOV ECX,ESI
        CALL clear_texture_image_surfaces_005e92a0
    loc_005ea25d:
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        RET 014h
    }
}

}

