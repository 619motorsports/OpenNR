#include "ogl_texture_interface.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

static const char ogl_node_label_1006a434[] = "Node";

// rend_ogl.dll 0x10036df0. See docs/graphics.md.
__declspec(naked) void* __fastcall insert_ogl_texture_cache_10036df0(void*, void*, void*, const void*) {
    __asm {
        SUB ESP,08h
        PUSH EBX
        MOV EBX,ECX
        PUSH EBP
        MOV dword ptr [ESP + 0ch],EBX
        CALL get_ogl_cache_allocator_10037200
        PUSH offset ogl_node_label_1006a434
        PUSH 01h
        PUSH 01ch
        LEA ECX,[EAX + 01ch]
        CALL allocate_ogl_texture_node_100063e0
        MOV EBP,EAX
        TEST EBP,EBP
        MOV dword ptr [ESP + 08h],EBP
        JZ loc_10037017
        PUSH ESI
        PUSH EDI
        MOV ECX,EBP
        CALL initialize_ogl_texture_node_10006410
        MOV EAX,dword ptr [ESP + 020h]
        LEA ECX,[EBP + 010h]
        PUSH EAX
        CALL copy_ogl_texture_node_record_100371d0
        MOV EDI,dword ptr [EBX + 0ch]
        ADD EBX,04h
        TEST EDI,EDI
        MOV ESI,EBP
        MOV CL,01h
        JZ loc_10036e6a
    loc_10036e43:
        LEA ECX,[EDI + 010h]
        MOV EBX,EDI
        PUSH ECX
        MOV ECX,dword ptr [ESP + 024h]
        CALL less_ogl_texture_key_10036a80
        TEST AL,AL
        JZ loc_10036e5d
        MOV EDI,dword ptr [EDI + 08h]
        MOV CL,01h
        JMP loc_10036e62
    loc_10036e5d:
        MOV EDI,dword ptr [EDI + 0ch]
        XOR CL,CL
    loc_10036e62:
        TEST EDI,EDI
        JNZ loc_10036e43
        MOV EBP,dword ptr [ESP + 010h]
    loc_10036e6a:
        LEA EAX,[EBP + 04h]
        TEST CL,CL
        MOV dword ptr [EAX],EBX
        JZ loc_10036e78
        MOV dword ptr [EBX + 08h],EBP
        JMP loc_10036e7b
    loc_10036e78:
        MOV dword ptr [EBX + 0ch],EBP
    loc_10036e7b:
        MOV EBX,dword ptr [ESP + 014h]
        MOV dword ptr [EBP],01h
        MOV ECX,dword ptr [EAX]
        LEA EDI,[EBX + 04h]
        CMP ECX,EDI
        JZ loc_10036ff9
    loc_10036e93:
        MOV ECX,dword ptr [EAX]
        CMP dword ptr [ECX],01h
        JNZ loc_10036ff9
        MOV EDX,dword ptr [ECX + 04h]
        CMP ECX,dword ptr [EDX + 08h]
        JNZ loc_10036f5d
        MOV EDX,dword ptr [EDX + 0ch]
        TEST EDX,EDX
        JZ loc_10036ed7
        CMP dword ptr [EDX],01h
        JNZ loc_10036ed7
    loc_10036eb6:
        MOV dword ptr [ECX],00h
        MOV dword ptr [EDX],00h
        MOV ECX,dword ptr [EAX]
        MOV EDX,dword ptr [ECX + 04h]
        MOV dword ptr [EDX],01h
        MOV EAX,dword ptr [EAX]
        MOV ESI,dword ptr [EAX + 04h]
        JMP loc_10036feb
    loc_10036ed7:
        CMP ESI,dword ptr [ECX + 0ch]
        JNZ loc_10036f0e
        MOV ESI,ECX
        MOV ECX,dword ptr [ESI + 0ch]
        MOV EDX,dword ptr [ECX + 08h]
        MOV dword ptr [ESI + 0ch],EDX
        MOV EAX,dword ptr [ECX + 08h]
        TEST EAX,EAX
        JZ loc_10036ef1
        MOV dword ptr [EAX + 04h],ESI
    loc_10036ef1:
        MOV EDX,dword ptr [ESI + 04h]
        LEA EAX,[ESI + 04h]
        MOV dword ptr [ECX + 04h],EDX
        MOV EDX,dword ptr [EAX]
        CMP ESI,dword ptr [EDX + 08h]
        JNZ loc_10036f06
        MOV dword ptr [EDX + 08h],ECX
        JMP loc_10036f09
    loc_10036f06:
        MOV dword ptr [EDX + 0ch],ECX
    loc_10036f09:
        MOV dword ptr [ECX + 08h],ESI
        MOV dword ptr [EAX],ECX
    loc_10036f0e:
        MOV ECX,dword ptr [EAX]
        MOV dword ptr [ECX],00h
        MOV EDX,dword ptr [EAX]
        MOV ECX,dword ptr [EDX + 04h]
        MOV dword ptr [ECX],01h
        MOV EDX,dword ptr [EAX]
        MOV EAX,dword ptr [EDX + 04h]
        MOV ECX,dword ptr [EAX + 08h]
        MOV EDX,dword ptr [ECX + 0ch]
        MOV dword ptr [EAX + 08h],EDX
        MOV EDX,dword ptr [ECX + 0ch]
        TEST EDX,EDX
        JZ loc_10036f39
        MOV dword ptr [EDX + 04h],EAX
    loc_10036f39:
        MOV EDX,dword ptr [EAX + 04h]
        MOV dword ptr [ECX + 04h],EDX
        MOV EDX,dword ptr [EAX + 04h]
        CMP EAX,dword ptr [EDX + 08h]
        JNZ loc_10036f52
        MOV dword ptr [EDX + 08h],ECX
        MOV dword ptr [ECX + 0ch],EAX
        JMP loc_10036fe8
    loc_10036f52:
        MOV dword ptr [EDX + 0ch],ECX
        MOV dword ptr [ECX + 0ch],EAX
        JMP loc_10036fe8
    loc_10036f5d:
        MOV EDX,dword ptr [EDX + 08h]
        TEST EDX,EDX
        JZ loc_10036f6d
        CMP dword ptr [EDX],01h
        JZ loc_10036eb6
    loc_10036f6d:
        CMP ESI,dword ptr [ECX + 08h]
        JNZ loc_10036fa4
        MOV ESI,ECX
        MOV ECX,dword ptr [ESI + 08h]
        MOV EDX,dword ptr [ECX + 0ch]
        MOV dword ptr [ESI + 08h],EDX
        MOV EAX,dword ptr [ECX + 0ch]
        TEST EAX,EAX
        JZ loc_10036f87
        MOV dword ptr [EAX + 04h],ESI
    loc_10036f87:
        MOV EDX,dword ptr [ESI + 04h]
        LEA EAX,[ESI + 04h]
        MOV dword ptr [ECX + 04h],EDX
        MOV EDX,dword ptr [EAX]
        CMP ESI,dword ptr [EDX + 08h]
        JNZ loc_10036f9c
        MOV dword ptr [EDX + 08h],ECX
        JMP loc_10036f9f
    loc_10036f9c:
        MOV dword ptr [EDX + 0ch],ECX
    loc_10036f9f:
        MOV dword ptr [ECX + 0ch],ESI
        MOV dword ptr [EAX],ECX
    loc_10036fa4:
        MOV ECX,dword ptr [EAX]
        MOV dword ptr [ECX],00h
        MOV EDX,dword ptr [EAX]
        MOV ECX,dword ptr [EDX + 04h]
        MOV dword ptr [ECX],01h
        MOV EDX,dword ptr [EAX]
        MOV EAX,dword ptr [EDX + 04h]
        MOV ECX,dword ptr [EAX + 0ch]
        MOV EDX,dword ptr [ECX + 08h]
        MOV dword ptr [EAX + 0ch],EDX
        MOV EDX,dword ptr [ECX + 08h]
        TEST EDX,EDX
        JZ loc_10036fcf
        MOV dword ptr [EDX + 04h],EAX
    loc_10036fcf:
        MOV EDX,dword ptr [EAX + 04h]
        MOV dword ptr [ECX + 04h],EDX
        MOV EDX,dword ptr [EAX + 04h]
        CMP EAX,dword ptr [EDX + 08h]
        JNZ loc_10036fe2
        MOV dword ptr [EDX + 08h],ECX
        JMP loc_10036fe5
    loc_10036fe2:
        MOV dword ptr [EDX + 0ch],ECX
    loc_10036fe5:
        MOV dword ptr [ECX + 08h],EAX
    loc_10036fe8:
        MOV dword ptr [EAX + 04h],ECX
    loc_10036feb:
        MOV ECX,dword ptr [ESI + 04h]
        LEA EAX,[ESI + 04h]
        CMP ECX,EDI
        JNZ loc_10036e93
    loc_10036ff9:
        MOV EAX,dword ptr [EBX + 0ch]
        POP EDI
        POP ESI
        MOV dword ptr [EAX],00h
        MOV EAX,dword ptr [EBX]
        INC EAX
        MOV dword ptr [EBX],EAX
        MOV EAX,dword ptr [ESP + 014h]
        MOV dword ptr [EAX],EBP
        POP EBP
        POP EBX
        ADD ESP,08h
        RET 08h
    loc_10037017:
        MOV EAX,dword ptr [ESP + 014h]
        ADD EBX,04h
        POP EBP
        MOV dword ptr [EAX],EBX
        POP EBX
        ADD ESP,08h
        RET 08h
    }
}

// rend_ogl.dll 0x100371d0. See docs/graphics.md.
__declspec(naked) void* __fastcall copy_ogl_texture_node_record_100371d0(void*, void*, const void*) {
    __asm {
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0ch]
        MOV ESI,ECX
        MOV EAX,dword ptr [EDI + 04h]
        MOV dword ptr [ESI + 04h],00h
        PUSH EAX
        MOV dword ptr [ESI],offset ogl_texture_key_table_10066ee4
        CALL set_ogl_texture_key_10036a00
        MOV ECX,dword ptr [EDI + 08h]
        MOV EAX,ESI
        MOV dword ptr [ESI + 08h],ECX
        POP EDI
        POP ESI
        RET 04h
    }
}

// rend_ogl.dll 0x100063e0. See docs/graphics.md.
__declspec(naked) void* __fastcall allocate_ogl_texture_node_100063e0(void*, void*, std::uint32_t, std::uint32_t, const char*) {
    __asm {
        PUSH ECX
        MOV EAX,dword ptr [ESP + 08h]
        // LEA ECX,[ESP+0]: retain the original displacement byte.
        _emit 08dh
        _emit 04ch
        _emit 024h
        _emit 000h
        PUSH EAX
        PUSH ECX
        MOV dword ptr [ESP + 08h],00h
        CALL ogl_mem_allocate_10057d0e
        ADD ESP,08h
        TEST EAX,EAX
        JNZ loc_10006403
        POP ECX
        RET 0ch
    loc_10006403:
        // MOV EAX,[ESP+0]: retain the original displacement byte.
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 000h
        POP ECX
        RET 0ch
    }
}

// rend_ogl.dll 0x10006410. See docs/graphics.md.
__declspec(naked) void* __fastcall initialize_ogl_texture_node_10006410(void*) {
    __asm {
        MOV EAX,ECX
        XOR ECX,ECX
        MOV dword ptr [EAX],ECX
        MOV dword ptr [EAX + 04h],ECX
        MOV dword ptr [EAX + 08h],ECX
        MOV dword ptr [EAX + 0ch],ECX
        RET
    }
}

}
