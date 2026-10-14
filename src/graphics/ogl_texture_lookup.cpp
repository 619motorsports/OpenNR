#include "ogl_texture_interface.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x10034430. See docs/graphics.md.
__declspec(naked) std::uint32_t __stdcall lookup_ogl_texture_10034430(void**, const char*, std::uint32_t) {
    __asm {
        SUB ESP,018h
        LEA ECX,[ESP + 04h]
        PUSH ESI
        CALL initialize_ogl_texture_key_100369d0
        MOV EAX,dword ptr [ESP + 024h]
        LEA ECX,[ESP + 08h]
        PUSH EAX
        CALL set_ogl_texture_key_10036a00
        CMP EAX,01h
        JNZ loc_10034529
        MOV EAX,[ogl_texture_cache_1016f9f4]
        TEST EAX,EAX
        JZ loc_1003449d
        MOV ESI,dword ptr [ogl_texture_cache_root_1016fa00]
        LEA ECX,[ESP + 08h]
        PUSH ECX
        LEA ECX,[ESP + 014h]
        CALL copy_ogl_texture_key_10036c70
        MOV EDX,dword ptr [ESI + 018h]
        LEA EAX,[ESP + 010h]
        LEA ECX,[ESP + 024h]
        PUSH EAX
        PUSH ECX
        MOV ECX,offset ogl_texture_cache_1016f9f4
        MOV dword ptr [ESP + 020h],EDX
        CALL find_ogl_texture_cache_10036d90
        MOV EDX,dword ptr [EAX]
        LEA ECX,[ESP + 010h]
        MOV dword ptr [ESP + 04h],EDX
        CALL dispose_ogl_texture_key_10036aa0
        JMP loc_100344ac
    loc_1003449d:
        LEA EAX,[ESP + 04h]
        MOV ECX,offset ogl_texture_cache_1016f9f4
        PUSH EAX
        CALL end_ogl_texture_cache_10006140
    loc_100344ac:
        MOV EAX,dword ptr [ESP + 04h]
        CMP EAX,offset ogl_texture_cache_sentinel_1016f9f8
        JZ loc_1003451f
        MOV EAX,dword ptr [EAX + 018h]
        TEST EAX,EAX
        JZ loc_100344c3
        LEA ECX,[EAX + 034h]
        JMP loc_100344c5
    loc_100344c3:
        XOR ECX,ECX
    loc_100344c5:
        MOV EDX,dword ptr [ESP + 020h]
        MOV EAX,dword ptr [ECX]
        MOV dword ptr [EDX],ECX
        CALL dword ptr [EAX]
        MOV AL,byte ptr [ESP + 028h]
        MOV ESI,01h
        TEST AL,AL
        JZ loc_1003450d
        MOV ECX,dword ptr [ESP + 04h]
        MOV EDX,dword ptr [ECX + 018h]
        MOV byte ptr [EDX + 087h],01h
        MOV EAX,dword ptr [ESP + 04h]
        MOV ECX,dword ptr [EAX + 018h]
        MOV byte ptr [ECX + 086h],01h
        MOV EDX,dword ptr [ESP + 04h]
        MOV ECX,dword ptr [EDX + 018h]
        MOV EAX,dword ptr [ECX + 078h]
        TEST EAX,EAX
        JG loc_1003450d
        CALL refresh_ogl_texture_10034b90
        MOV ESI,EAX
    loc_1003450d:
        LEA ECX,[ESP + 08h]
        CALL dispose_ogl_texture_key_10036aa0
        MOV EAX,ESI
        POP ESI
        ADD ESP,018h
        RET 0ch
    loc_1003451f:
        MOV EAX,dword ptr [ESP + 020h]
        MOV dword ptr [EAX],00h
    loc_10034529:
        LEA ECX,[ESP + 08h]
        CALL dispose_ogl_texture_key_10036aa0
        XOR EAX,EAX
        POP ESI
        ADD ESP,018h
        RET 0ch
    }
}

}

