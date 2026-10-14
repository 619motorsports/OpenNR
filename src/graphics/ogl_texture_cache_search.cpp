#include "ogl_texture_interface.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x10036c70. See docs/graphics.md.
__declspec(naked) void* __fastcall copy_ogl_texture_key_10036c70(void*, void*, const void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        PUSH ESI
        MOV ESI,ECX
        MOV ECX,dword ptr [EAX + 04h]
        PUSH ECX
        MOV ECX,ESI
        MOV dword ptr [ESI + 04h],00h
        MOV dword ptr [ESI],offset ogl_texture_key_table_10066ee4
        CALL set_ogl_texture_key_10036a00
        MOV EAX,ESI
        POP ESI
        RET 04h
    }
}

// rend_ogl.dll 0x10036a80. See docs/graphics.md.
__declspec(naked) bool __fastcall less_ogl_texture_key_10036a80(void*, void*, const void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        MOV EDX,dword ptr [EAX + 04h]
        MOV EAX,dword ptr [ECX + 04h]
        PUSH EDX
        PUSH EAX
        CALL compare_ogl_name_100641f0
        ADD ESP,08h
        TEST EAX,EAX
        SETL AL
        RET 04h
    }
}

// rend_ogl.dll 0x10036d90. See docs/graphics.md.
__declspec(naked) void* __fastcall find_ogl_texture_cache_10036d90(void*, void*, void*, const void*) {
    __asm {
        PUSH EBX
        MOV EBX,ECX
        PUSH ESI
        PUSH EDI
        MOV ESI,dword ptr [EBX + 0ch]
        XOR EDI,EDI
        TEST ESI,ESI
        JZ loc_10036dde
    loc_10036d9e:
        MOV EAX,dword ptr [ESP + 014h]
        LEA ECX,[ESI + 010h]
        PUSH EAX
        CALL less_ogl_texture_key_10036a80
        TEST AL,AL
        JZ loc_10036db4
        MOV ESI,dword ptr [ESI + 0ch]
        JMP loc_10036db9
    loc_10036db4:
        MOV EDI,ESI
        MOV ESI,dword ptr [ESI + 08h]
    loc_10036db9:
        TEST ESI,ESI
        JNZ loc_10036d9e
        TEST EDI,EDI
        JZ loc_10036dde
        LEA ECX,[EDI + 010h]
        PUSH ECX
        MOV ECX,dword ptr [ESP + 018h]
        CALL less_ogl_texture_key_10036a80
        TEST AL,AL
        JNZ loc_10036dde
        MOV EAX,dword ptr [ESP + 010h]
        MOV dword ptr [EAX],EDI
        POP EDI
        POP ESI
        POP EBX
        RET 08h
    loc_10036dde:
        MOV EAX,dword ptr [ESP + 010h]
        ADD EBX,04h
        POP EDI
        POP ESI
        MOV dword ptr [EAX],EBX
        POP EBX
        RET 08h
    }
}

// rend_ogl.dll 0x10006140. See docs/graphics.md.
__declspec(naked) void* __fastcall end_ogl_texture_cache_10006140(void*, void*, void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        ADD ECX,04h
        MOV dword ptr [EAX],ECX
        RET 04h
    }
}

}
