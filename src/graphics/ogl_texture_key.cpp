#include "ogl_texture_interface.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x10066ee4; adjacent 0x10066ee8 contains float data.
void* ogl_texture_key_table_10066ee4[1] = {
    reinterpret_cast<void*>(&destroy_ogl_texture_key_10036ca0),
};

// rend_ogl.dll 0x100369d0. See docs/graphics.md.
__declspec(naked) void* __fastcall initialize_ogl_texture_key_100369d0(void*) {
    __asm {
        MOV EAX,ECX
        MOV dword ptr [EAX + 04h],00h
        MOV dword ptr [EAX],offset ogl_texture_key_table_10066ee4
        RET
    }
}

// rend_ogl.dll 0x100369e0. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall set_ogl_texture_image_key_100369e0(void*, void*, const void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        MOV EAX,dword ptr [EAX + 08h]
        MOV dword ptr [ESP + 04h],EAX
        JMP set_ogl_texture_key_10036a00
    }
}

// rend_ogl.dll 0x10036a00. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall set_ogl_texture_key_10036a00(void*, void*, const char*) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0ch]
        PUSH EDI
        MOV EBX,ECX
        MOV EDI,ESI
        OR ECX,0ffffffffh
        XOR EAX,EAX
        REPNE SCASB
        NOT ECX
        LEA EAX,[ESP + 010h]
        PUSH ECX
        PUSH EAX
        CALL ogl_mem_allocate_10057d0e
        MOV EDX,dword ptr [ESP + 018h]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [EBX + 04h],EAX
        JZ loc_10036a4c
        MOV ECX,ESI
        SUB EAX,ESI
    loc_10036a37:
        MOV DL,byte ptr [ECX]
        MOV byte ptr [EAX + ECX*01h],DL
        INC ECX
        TEST DL,DL
        JNZ loc_10036a37
        POP EDI
        POP ESI
        MOV EAX,01h
        POP EBX
        RET 04h
    loc_10036a4c:
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        RET 04h
    }
}

// rend_ogl.dll 0x10036aa0. See docs/graphics.md.
__declspec(naked) void __fastcall dispose_ogl_texture_key_10036aa0(void*) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        MOV EAX,dword ptr [ESI + 04h]
        MOV dword ptr [ESI],offset ogl_texture_key_table_10066ee4
        TEST EAX,EAX
        JZ loc_10036ab9
        PUSH EAX
        CALL ogl_mem_free_10057d08
        ADD ESP,04h
    loc_10036ab9:
        MOV dword ptr [ESI + 04h],00h
        POP ESI
        RET
    }
}

// rend_ogl.dll 0x10037100. See docs/graphics.md.
__declspec(naked) void* __fastcall copy_ogl_texture_record_10037100(void*, void*, const void*, const void*) {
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
        MOV EDX,dword ptr [ESP + 0ch]
        MOV EAX,dword ptr [EDX]
        MOV dword ptr [ESI + 08h],EAX
        MOV EAX,ESI
        POP ESI
        RET 08h
    }
}

// rend_ogl.dll 0x10036ca0. See docs/graphics.md.
__declspec(naked) void* __fastcall destroy_ogl_texture_key_10036ca0(void*, void*, std::uint32_t) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL dispose_ogl_texture_key_10036aa0
        TEST byte ptr [ESP + 08h],01h
        JZ loc_10036cbc
        TEST ESI,ESI
        JZ loc_10036cbc
        PUSH ESI
        CALL ogl_mem_free_10057d08
        ADD ESP,04h
    loc_10036cbc:
        MOV EAX,ESI
        POP ESI
        RET 04h
    }
}

}

