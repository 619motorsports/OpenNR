#include "renderer_texture_descriptor.h"
#include "menus/bff_input.h"
#include "core/task_thread.h"

using nr2003::core::copy_n_006c4b00;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005e2b30. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall load_texture_descriptor_005e2b30(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        SUB ESP,0210h
        PUSH EBX
        PUSH ESI
        MOV ESI,ECX
        MOV ECX,dword ptr [renderer_00f5e874]
        XOR EBX,EBX
        PUSH EDI
        CMP ECX,EBX
        JZ loc_005e2b5b
        MOV EAX,dword ptr [ECX]
        CALL dword ptr [EAX + 0104h]
        TEST AL,AL
        JNZ loc_005e2b5b
        MOV byte ptr [ESP + 0224h],01h
    loc_005e2b5b:
        LEA ECX,[ESP + 014h]
        PUSH 042h
        PUSH ECX
        CALL _memAlloc
        ADD ESP,08h
        TEST EAX,EAX
        JZ loc_005e2baf
        MOV EAX,dword ptr [ESP + 014h]
        CMP EAX,EBX
        JZ loc_005e2baf
        MOV EDI,01h
        MOV dword ptr [EAX + 08h],EBX
        MOV dword ptr [EAX + 04h],EDI
        MOV dword ptr [EAX + 0ch],EBX
        MOV dword ptr [EAX + 010h],EBX
        MOV dword ptr [EAX + 014h],EBX
        MOV dword ptr [EAX + 018h],EBX
        MOV word ptr [EAX + 024h],DI
        MOV word ptr [EAX + 026h],DI
        MOV dword ptr [EAX + 028h],EBX
        MOV dword ptr [EAX + 030h],EBX
        MOV byte ptr [EAX + 034h],BL
        MOV dword ptr [EAX + 035h],EBX
        MOV dword ptr [EAX + 03dh],EBX
        MOV byte ptr [EAX + 041h],BL
        MOV dword ptr [EAX],offset texture_image_table_006f85d8
        JMP loc_005e2bb6
    loc_005e2baf:
        XOR EAX,EAX
        MOV EDI,01h
    loc_005e2bb6:
        CMP EAX,EBX
        MOV dword ptr [ESI + 0ch],EAX
        JZ loc_005e2de2
        MOV EDX,dword ptr [ESI + 010h]
        LEA EAX,[ESP + 010h]
        PUSH EDX
        PUSH EAX
        CALL libfileOpenRead
        ADD ESP,08h
        CMP EAX,EDI
        JNZ loc_005e2de2
        MOV ECX,dword ptr [ESI + 010h]
        MOV EDX,dword ptr [ESP + 010h]
        PUSH EBX
        PUSH ECX
        PUSH EDX
        CALL read_texture_header_005e9740
        MOV EDI,EAX
        ADD ESP,0ch
        CMP EDI,EBX
        JZ loc_005e2dd5
        PUSH EBP
        PUSH 0100h
        LEA EAX,[ESP + 0124h]
        PUSH EDI
        PUSH EAX
        CALL copy_n_006c4b00
        MOV ECX,dword ptr [ESP + 0234h]
        MOV EDX,dword ptr [ESI + 010h]
        MOV EAX,dword ptr [ESP + 020h]
        ADD ESP,0ch
        PUSH ECX
        MOV ECX,dword ptr [ESI + 0ch]
        PUSH EDX
        PUSH EAX
        CALL read_texture_image_005e9a00
        PUSH EDI
        MOV EBP,EAX
        CALL _memFree
        ADD ESP,04h
        CMP EBP,01h
        POP EBP
        JNZ loc_005e2c8d
        LEA ECX,[ESP + 011ch]
        PUSH 0100h
        LEA EDX,[ESP + 01ch]
        PUSH ECX
        PUSH EDX
        CALL copy_n_006c4b00
        MOV EAX,dword ptr [ESI + 0ch]
        ADD ESP,0ch
        LEA ECX,[ESP + 018h]
        LEA EDX,[ESP + 014h]
        PUSH ECX
        PUSH EDX
        MOV ECX,offset texture_cache_state_00f6e468
        MOV dword ptr [ESP + 0120h],EAX
        CALL texture_cache_insert_005e4630
        MOV EAX,dword ptr [ESP + 010h]
        PUSH EAX
        CALL fileClose
        ADD ESP,04h
        MOV EAX,01h
        POP EDI
        POP ESI
        POP EBX
        ADD ESP,0210h
        RET 08h
    loc_005e2c8d:
        MOV EAX,[texture_cache_state_00f6e468]
        MOV byte ptr [ESP + 0fh],BL
        CMP EAX,EBX
        JZ loc_005e2cc8
        MOV EAX,[texture_cache_state_00f6e468 + 0ch]
        LEA ECX,[ESP + 011ch]
        ADD EAX,0110h
        PUSH EAX
        PUSH ECX
        LEA ECX,[ESP + 020h]
        CALL texture_cache_key_005e4880
        LEA EDX,[ESP + 014h]
        PUSH EAX
        PUSH EDX
        MOV ECX,offset texture_cache_state_00f6e468
        CALL texture_cache_find_005e45b0
        JMP loc_005e2cd7
    loc_005e2cc8:
        LEA EAX,[ESP + 014h]
        MOV ECX,offset texture_cache_state_00f6e468
        PUSH EAX
        CALL texture_cache_end_005e45a0
    loc_005e2cd7:
        MOV EDI,dword ptr [EAX]
        CMP EDI,offset texture_cache_state_00f6e468 + 04h
        JZ loc_005e2d3d
        MOV ECX,dword ptr [ESI + 0ch]
        MOV EDX,dword ptr [ECX + 04h]
        DEC EDX
        MOV EAX,EDX
        MOV dword ptr [ECX + 04h],EDX
        CMP EAX,EBX
        JG loc_005e2cf7
        MOV EDX,dword ptr [ECX]
        PUSH 01h
        CALL dword ptr [EDX]
    loc_005e2cf7:
        MOV EAX,dword ptr [EDI + 0110h]
        MOV byte ptr [ESP + 0fh],01h
        MOV dword ptr [ESI + 0ch],EAX
        MOV ECX,dword ptr [EAX + 04h]
        INC ECX
        MOV dword ptr [EAX + 04h],ECX
        MOV AL,byte ptr [ESP + 0224h]
        CMP AL,BL
        JZ loc_005e2d1f
        MOV EAX,dword ptr [ESI + 0ch]
        CMP dword ptr [EAX + 028h],EBX
        JLE loc_005e2d3d
    loc_005e2d1f:
        MOV ECX,dword ptr [ESP + 010h]
        PUSH ECX
        CALL fileClose
        ADD ESP,04h
        MOV EAX,01h
        POP EDI
        POP ESI
        POP EBX
        ADD ESP,0210h
        RET 08h
    loc_005e2d3d:
        MOV EDX,dword ptr [ESP + 0220h]
        MOV EAX,dword ptr [ESP + 010h]
        MOV ECX,dword ptr [ESI + 010h]
        PUSH 01h
        PUSH EBX
        PUSH EDX
        PUSH EAX
        PUSH ECX
        MOV ECX,dword ptr [ESI + 0ch]
        CALL load_texture_image_005ea190
        CMP EAX,01h
        JNZ loc_005e2dd5
        MOV EDX,dword ptr [ESP + 010h]
        PUSH EDX
        CALL fileClose
        MOV AL,byte ptr [ESP + 0224h]
        ADD ESP,04h
        CMP AL,BL
        JNZ loc_005e2d86
        MOV EAX,dword ptr [ESP + 0224h]
        MOV ECX,dword ptr [ESI + 0ch]
        PUSH EAX
        CALL finish_texture_image_005e9f60
    loc_005e2d86:
        CMP byte ptr [ESP + 0fh],BL
        JNZ loc_005e2dc4
        LEA ECX,[ESP + 011ch]
        PUSH 0100h
        LEA EDX,[ESP + 01ch]
        PUSH ECX
        PUSH EDX
        CALL copy_n_006c4b00
        MOV EAX,dword ptr [ESI + 0ch]
        ADD ESP,0ch
        LEA ECX,[ESP + 018h]
        LEA EDX,[ESP + 014h]
        PUSH ECX
        PUSH EDX
        MOV ECX,offset texture_cache_state_00f6e468
        MOV dword ptr [ESP + 0120h],EAX
        CALL texture_cache_insert_005e4630
    loc_005e2dc4:
        POP EDI
        POP ESI
        MOV EAX,01h
        POP EBX
        ADD ESP,0210h
        RET 08h
    loc_005e2dd5:
        MOV EAX,dword ptr [ESP + 010h]
        PUSH EAX
        CALL fileClose
        ADD ESP,04h
    loc_005e2de2:
        POP EDI
        POP ESI
        XOR EAX,EAX
        POP EBX
        ADD ESP,0210h
        RET 08h
    }
}

}

