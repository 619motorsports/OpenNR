#include "renderer_texture_cache.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005e4630. See docs/graphics.md.
__declspec(naked) void __fastcall texture_cache_insert_005e4630(void*, void*, void*, void*) {
    __asm {
        SUB ESP,08h
        PUSH EBX
        MOV EBX,ECX
        PUSH EBP
        MOV dword ptr [ESP + 08h],EBX
        CALL texture_node_allocator_005e4990
        PUSH offset node_allocation_name_0073473c
        PUSH 01h
        PUSH 0114h
        LEA ECX,[EAX + 0114h]
        CALL ResourceNodeAllocator::allocate_0045baa0
        MOV EBP,EAX
        TEST EBP,EBP
        MOV dword ptr [ESP + 0ch],EBP
        JZ loc_005e4860
        PUSH ESI
        PUSH EDI
        MOV ECX,EBP
        CALL initialize_node_base_0045b1f0
        MOV EAX,dword ptr [ESP + 020h]
        LEA ECX,[EBP + 010h]
        PUSH EAX
        CALL copy_texture_cache_key_005e48b0
        MOV EDI,dword ptr [EBX + 0ch]
        ADD EBX,04h
        TEST EDI,EDI
        MOV ESI,EBP
        MOV CL,01h
        JZ loc_005e46b0
    loc_005e4689:
        LEA ECX,[EDI + 010h]
        MOV EBX,EDI
        PUSH ECX
        MOV ECX,dword ptr [ESP + 024h]
        CALL texture_cache_less_005e49e0
        TEST AL,AL
        JZ loc_005e46a3
        MOV EDI,dword ptr [EDI + 08h]
        MOV CL,01h
        JMP loc_005e46a8
    loc_005e46a3:
        MOV EDI,dword ptr [EDI + 0ch]
        XOR CL,CL
    loc_005e46a8:
        TEST EDI,EDI
        JNZ loc_005e4689
        MOV EBP,dword ptr [ESP + 014h]
    loc_005e46b0:
        LEA EAX,[EBP + 04h]
        TEST CL,CL
        MOV dword ptr [EAX],EBX
        JZ loc_005e46be
        MOV dword ptr [EBX + 08h],EBP
        JMP loc_005e46c1
    loc_005e46be:
        MOV dword ptr [EBX + 0ch],EBP
    loc_005e46c1:
        MOV EDX,dword ptr [ESP + 010h]
        MOV dword ptr [EBP],01h
        MOV ECX,dword ptr [EAX]
        LEA EBX,[EDX + 04h]
        CMP ECX,EBX
        JZ loc_005e483e
    loc_005e46d9:
        MOV ECX,dword ptr [EAX]
        CMP dword ptr [ECX],01h
        JNZ loc_005e483e
        MOV EDI,dword ptr [ECX + 04h]
        MOV EDX,dword ptr [EDI + 08h]
        CMP ECX,EDX
        JNZ loc_005e47a5
        MOV EDX,dword ptr [EDI + 0ch]
        TEST EDX,EDX
        JZ loc_005e471f
        CMP dword ptr [EDX],01h
        JNZ loc_005e471f
    loc_005e46fe:
        MOV dword ptr [ECX],00h
        MOV dword ptr [EDX],00h
        MOV ECX,dword ptr [EAX]
        MOV EDX,dword ptr [ECX + 04h]
        MOV dword ptr [EDX],01h
        MOV EAX,dword ptr [EAX]
        MOV ESI,dword ptr [EAX + 04h]
        JMP loc_005e4830
    loc_005e471f:
        CMP ESI,dword ptr [ECX + 0ch]
        JNZ loc_005e4756
        MOV ESI,ECX
        MOV ECX,dword ptr [ESI + 0ch]
        MOV EDX,dword ptr [ECX + 08h]
        MOV dword ptr [ESI + 0ch],EDX
        MOV EAX,dword ptr [ECX + 08h]
        TEST EAX,EAX
        JZ loc_005e4739
        MOV dword ptr [EAX + 04h],ESI
    loc_005e4739:
        MOV EDX,dword ptr [ESI + 04h]
        LEA EAX,[ESI + 04h]
        MOV dword ptr [ECX + 04h],EDX
        MOV EDX,dword ptr [EAX]
        CMP ESI,dword ptr [EDX + 08h]
        JNZ loc_005e474e
        MOV dword ptr [EDX + 08h],ECX
        JMP loc_005e4751
    loc_005e474e:
        MOV dword ptr [EDX + 0ch],ECX
    loc_005e4751:
        MOV dword ptr [ECX + 08h],ESI
        MOV dword ptr [EAX],ECX
    loc_005e4756:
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
        JZ loc_005e4781
        MOV dword ptr [EDX + 04h],EAX
    loc_005e4781:
        MOV EDX,dword ptr [EAX + 04h]
        MOV dword ptr [ECX + 04h],EDX
        MOV EDX,dword ptr [EAX + 04h]
        CMP EAX,dword ptr [EDX + 08h]
        JNZ loc_005e479a
        MOV dword ptr [EDX + 08h],ECX
        MOV dword ptr [ECX + 0ch],EAX
        JMP loc_005e482d
    loc_005e479a:
        MOV dword ptr [EDX + 0ch],ECX
        MOV dword ptr [ECX + 0ch],EAX
        JMP loc_005e482d
    loc_005e47a5:
        TEST EDX,EDX
        JZ loc_005e47b2
        CMP dword ptr [EDX],01h
        JZ loc_005e46fe
    loc_005e47b2:
        CMP ESI,dword ptr [ECX + 08h]
        JNZ loc_005e47e9
        MOV ESI,ECX
        MOV ECX,dword ptr [ESI + 08h]
        MOV EDX,dword ptr [ECX + 0ch]
        MOV dword ptr [ESI + 08h],EDX
        MOV EAX,dword ptr [ECX + 0ch]
        TEST EAX,EAX
        JZ loc_005e47cc
        MOV dword ptr [EAX + 04h],ESI
    loc_005e47cc:
        MOV EDX,dword ptr [ESI + 04h]
        LEA EAX,[ESI + 04h]
        MOV dword ptr [ECX + 04h],EDX
        MOV EDX,dword ptr [EAX]
        CMP ESI,dword ptr [EDX + 08h]
        JNZ loc_005e47e1
        MOV dword ptr [EDX + 08h],ECX
        JMP loc_005e47e4
    loc_005e47e1:
        MOV dword ptr [EDX + 0ch],ECX
    loc_005e47e4:
        MOV dword ptr [ECX + 0ch],ESI
        MOV dword ptr [EAX],ECX
    loc_005e47e9:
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
        JZ loc_005e4814
        MOV dword ptr [EDX + 04h],EAX
    loc_005e4814:
        MOV EDX,dword ptr [EAX + 04h]
        MOV dword ptr [ECX + 04h],EDX
        MOV EDX,dword ptr [EAX + 04h]
        CMP EAX,dword ptr [EDX + 08h]
        JNZ loc_005e4827
        MOV dword ptr [EDX + 08h],ECX
        JMP loc_005e482a
    loc_005e4827:
        MOV dword ptr [EDX + 0ch],ECX
    loc_005e482a:
        MOV dword ptr [ECX + 08h],EAX
    loc_005e482d:
        MOV dword ptr [EAX + 04h],ECX
    loc_005e4830:
        MOV ECX,dword ptr [ESI + 04h]
        LEA EAX,[ESI + 04h]
        CMP ECX,EBX
        JNZ loc_005e46d9
    loc_005e483e:
        MOV EAX,dword ptr [ESP + 010h]
        POP EDI
        POP ESI
        MOV ECX,dword ptr [EAX + 0ch]
        MOV dword ptr [ECX],00h
        MOV ECX,dword ptr [EAX]
        INC ECX
        MOV dword ptr [EAX],ECX
        MOV EAX,dword ptr [ESP + 014h]
        MOV dword ptr [EAX],EBP
        POP EBP
        POP EBX
        ADD ESP,08h
        RET 08h
    loc_005e4860:
        MOV EAX,dword ptr [ESP + 014h]
        ADD EBX,04h
        POP EBP
        MOV dword ptr [EAX],EBX
        POP EBX
        ADD ESP,08h
        RET 08h
    }
}

}

