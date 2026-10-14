#include "renderer_texture_callers.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005d3b60. See docs/graphics.md.
__declspec(naked) std::uint32_t __cdecl load_texture_path_005d3b60(const char*, void**) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0ch]
        LEA ECX,[ESP + 0ch]
        PUSH EAX
        PUSH ECX
        MOV dword ptr [ESI],00h
        CALL libfileOpenRead
        ADD ESP,08h
        CMP EAX,01h
        JNZ loc_005d3ba5
        MOV EDX,dword ptr [ESP + 0ch]
        PUSH EAX
        PUSH 00h
        PUSH 00h
        PUSH ESI
        PUSH EDX
        CALL load_texture_file_005d3bb0
        MOV ESI,EAX
        MOV EAX,dword ptr [ESP + 020h]
        PUSH EAX
        CALL fileClose
        ADD ESP,018h
        MOV EAX,ESI
        POP ESI
        RET
    loc_005d3ba5:
        XOR EAX,EAX
        POP ESI
        RET
    }
}

// NR2003.exe 0x005d3d80. See docs/graphics.md.
__declspec(naked) std::uint32_t __cdecl bind_texture_path_005d3d80(const char*, void**) {
    __asm {
        PUSH ECX
        MOV ECX,dword ptr [ESP + 08h]
        LEA EAX,[ESP]
        PUSH EAX
        PUSH ECX
        MOV dword ptr [ESP + 08h],00h
        CALL load_texture_path_005d3b60
        ADD ESP,08h
        TEST EAX,EAX
        JZ loc_005d3db5
        MOV EDX,dword ptr [ESP + 0ch]
        MOV EAX,dword ptr [ESP]
        PUSH 01h
        PUSH EDX
        PUSH EAX
        CALL bind_texture_image_005d39d0
        ADD ESP,0ch
        POP ECX
        RET
    loc_005d3db5:
        MOV ECX,dword ptr [ESP + 0ch]
        XOR EAX,EAX
        MOV dword ptr [ECX],00h
        POP ECX
        RET
    }
}

}

