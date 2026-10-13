#include "renderer_clone_methods.h"
#include "main_renderer.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

static const char renderer_description_start_0075493c[] = "%s%s<%s>\n";
static const char renderer_description_open_00754948[] = "%s{\n";
static const char renderer_description_close_00754950[] = "%s}\n";
static const char renderer_description_count_00754b68[] = "%snum_vertices = %d\n";

// NR2003.exe 0x005d8b90. See docs/graphics.md.
__declspec(naked) void* __fastcall begin_renderer_description_005d8b90(void*, void*, void*, void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        PUSH EBX
        PUSH ESI
        MOV ESI,ECX
        MOV ECX,dword ptr [ESP + 010h]
        LEA EBX,[EAX + 04h]
        MOV dword ptr [ESI],EAX
        PUSH EDI
        MOV EAX,dword ptr [ECX]
        MOV EDI,dword ptr [ECX + 08h]
        CALL dword ptr [EAX + 04h]
        PUSH EAX
        PUSH EDI
        PUSH EBX
        PUSH offset renderer_description_start_0075493c
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI]
        ADD ECX,04h
        PUSH ECX
        PUSH offset renderer_description_open_00754948
        CALL renderer_diagnostic_006c75a5
        MOV ECX,dword ptr [ESI]
        ADD ESP,018h
        CALL increase_renderer_indent_005ed8c0
        MOV EAX,ESI
        POP EDI
        POP ESI
        POP EBX
        RET 08h
    }
}

// NR2003.exe 0x005d8be0. See docs/graphics.md.
__declspec(naked) void __fastcall end_renderer_description_005d8be0(void*) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        MOV ECX,dword ptr [ESI]
        CALL decrease_renderer_indent_005ed8f0
        MOV EAX,dword ptr [ESI]
        ADD EAX,04h
        PUSH EAX
        PUSH offset renderer_description_close_00754950
        CALL renderer_diagnostic_006c75a5
        ADD ESP,08h
        POP ESI
        RET
    }
}

// NR2003.exe 0x005ed8c0. See docs/graphics.md.
__declspec(naked) void __fastcall increase_renderer_indent_005ed8c0(void*) {
    __asm {
        MOV EAX,dword ptr [ECX + 0104h]
        CMP EAX,0ffh
        JNC loc_005ed8e4
        MOV byte ptr [EAX + ECX*01h + 04h],09h
        MOV EAX,dword ptr [ECX + 0104h]
        INC EAX
        MOV dword ptr [ECX + 0104h],EAX
        MOV byte ptr [EAX + ECX*01h + 04h],00h
    loc_005ed8e4:
        RET
    }
}

// NR2003.exe 0x005ed8f0. See docs/graphics.md.
__declspec(naked) void __fastcall decrease_renderer_indent_005ed8f0(void*) {
    __asm {
        MOV EAX,dword ptr [ECX + 0104h]
        TEST EAX,EAX
        JBE loc_005ed906
        DEC EAX
        MOV dword ptr [ECX + 0104h],EAX
        MOV byte ptr [EAX + ECX*01h + 04h],00h
    loc_005ed906:
        RET
    }
}

// NR2003.exe 0x005d8cc0. See docs/graphics.md.
__declspec(naked) void __fastcall describe_renderer_object_005d8cc0(void*, void*, void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        PUSH ECX
        PUSH EAX
        LEA ECX,[ESP + 0ch]
        CALL begin_renderer_description_005d8b90
        LEA ECX,[ESP + 04h]
        CALL end_renderer_description_005d8be0
        RET 04h
    }
}

// NR2003.exe 0x005d8ce0. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall query_renderer_object_005d8ce0(void*, void*, void*) {
    __asm {
        MOV EAX,ECX
        MOV ECX,dword ptr [ESP + 04h]
        MOV dword ptr [ESP + 04h],EAX
        MOV EDX,dword ptr [ECX]
        JMP dword ptr [EDX + 08h]
    }
}

// NR2003.exe 0x005de790. See docs/graphics.md.
__declspec(naked) void __fastcall describe_renderer_node_005de790(void*, void*, void*) {
    __asm {
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0ch]
        MOV ESI,ECX
        PUSH ESI
        PUSH EDI
        LEA ECX,[ESP + 014h]
        CALL begin_renderer_description_005d8b90
        MOV EAX,dword ptr [ESI + 010h]
        ADD EDI,04h
        PUSH EAX
        PUSH EDI
        PUSH offset renderer_description_count_00754b68
        CALL renderer_diagnostic_006c75a5
        ADD ESP,0ch
        LEA ECX,[ESP + 0ch]
        CALL end_renderer_description_005d8be0
        POP EDI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005de7d0. See docs/graphics.md.
__declspec(naked) void* __fastcall copy_renderer_node_graph_005de7d0(void*, void*, void*) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0ch]
        MOV EBX,ECX
        PUSH EBX
        MOV ECX,ESI
        MOV EAX,dword ptr [ESI]
        CALL dword ptr [EAX + 0ch]
        TEST EAX,EAX
        JNZ loc_005de81b
        PUSH EDI
        CALL create_renderer_clone_node_005d85a0
        MOV EDI,EAX
        TEST EDI,EDI
        JZ loc_005de818
        PUSH ESI
        PUSH EDI
        MOV ECX,EBX
        CALL copy_renderer_node_data_005de720
        TEST AL,AL
        PUSH EDI
        JNZ loc_005de810
        CALL PersistentObject::release
        ADD ESP,04h
        XOR EDI,EDI
        MOV EAX,EDI
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005de810:
        MOV EDX,dword ptr [ESI]
        PUSH EBX
        MOV ECX,ESI
        CALL dword ptr [EDX + 08h]
    loc_005de818:
        MOV EAX,EDI
        POP EDI
    loc_005de81b:
        POP ESI
        POP EBX
        RET 04h
    }
}

// NR2003.exe 0x005de650. See docs/graphics.md.
__declspec(naked) void __fastcall visit_renderer_node_005de650(void*, void*, void*) {
    __asm {
        MOV EDX,dword ptr [ECX + 010h]
        MOV EAX,055555556h
        IMUL EDX
        MOV EAX,EDX
        SUB ESP,0ch
        SHR EAX,01fh
        ADD EDX,EAX
        PUSH ESI
        MOV ESI,dword ptr [ECX + 014h]
        TEST EDX,EDX
        JLE loc_005de69b
        PUSH EBX
        PUSH EDI
        MOV EDI,dword ptr [ESP + 01ch]
        MOV EBX,EDX
    loc_005de674:
        MOV ECX,dword ptr [ESI]
        MOV dword ptr [ESP + 0ch],ECX
        MOV EDX,dword ptr [ESI + 04h]
        MOV dword ptr [ESP + 010h],EDX
        MOV EAX,dword ptr [ESI + 08h]
        MOV EDX,dword ptr [EDI]
        MOV dword ptr [ESP + 014h],EAX
        LEA EAX,[ESP + 0ch]
        MOV ECX,EDI
        PUSH EAX
        CALL dword ptr [EDX]
        ADD ESI,0ch
        DEC EBX
        JNZ loc_005de674
        POP EDI
        POP EBX
    loc_005de69b:
        POP ESI
        ADD ESP,0ch
        RET 04h
    }
}

// NR2003.exe 0x005de9d0. See docs/graphics.md.
__declspec(naked) void __fastcall describe_renderer_clone_005de9d0(void*, void*, void*) {
    __asm {
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0ch]
        MOV ESI,ECX
        PUSH ESI
        PUSH EDI
        LEA ECX,[ESP + 014h]
        CALL begin_renderer_description_005d8b90
        MOV ECX,dword ptr [ESI + 0ch]
        TEST ECX,ECX
        JZ loc_005de9f0
        MOV EAX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EAX + 0ch]
    loc_005de9f0:
        MOV ESI,dword ptr [ESI + 010h]
        TEST ESI,ESI
        JZ loc_005dea06
    loc_005de9f7:
        MOV EDX,dword ptr [ESI]
        PUSH EDI
        MOV ECX,ESI
        CALL dword ptr [EDX + 0ch]
        MOV ESI,dword ptr [ESI + 0ch]
        TEST ESI,ESI
        JNZ loc_005de9f7
    loc_005dea06:
        LEA ECX,[ESP + 0ch]
        CALL end_renderer_description_005d8be0
        POP EDI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005dea20. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall query_renderer_clone_005dea20(void*, void*, void*) {
    __asm {
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0ch]
        MOV ESI,ECX
        PUSH ESI
        MOV ECX,EDI
        MOV EAX,dword ptr [EDI]
        CALL dword ptr [EAX + 08h]
        TEST EAX,EAX
        JNZ loc_005dea5f
        MOV ECX,dword ptr [ESI + 0ch]
        TEST ECX,ECX
        JZ loc_005dea45
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 010h]
        TEST EAX,EAX
        JNZ loc_005dea5f
    loc_005dea45:
        MOV ESI,dword ptr [ESI + 010h]
        TEST ESI,ESI
        JZ loc_005dea5f
    loc_005dea4c:
        TEST EAX,EAX
        JNZ loc_005dea5f
        MOV EAX,dword ptr [ESI]
        PUSH EDI
        MOV ECX,ESI
        CALL dword ptr [EAX + 010h]
        MOV ESI,dword ptr [ESI + 0ch]
        TEST ESI,ESI
        JNZ loc_005dea4c
    loc_005dea5f:
        POP EDI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005dea70. See docs/graphics.md.
__declspec(naked) void* __fastcall copy_renderer_clone_graph_005dea70(void*, void*, void*) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0ch]
        MOV EBX,ECX
        PUSH EBX
        MOV ECX,ESI
        MOV EAX,dword ptr [ESI]
        CALL dword ptr [EAX + 0ch]
        TEST EAX,EAX
        JNZ loc_005deabb
        PUSH EDI
        CALL create_renderer_clone_005d8690
        MOV EDI,EAX
        TEST EDI,EDI
        JZ loc_005deab8
        PUSH ESI
        PUSH EDI
        MOV ECX,EBX
        CALL copy_renderer_clone_links_005de970
        TEST AL,AL
        PUSH EDI
        JNZ loc_005deab0
        CALL PersistentObject::release
        ADD ESP,04h
        XOR EDI,EDI
        MOV EAX,EDI
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005deab0:
        MOV EDX,dword ptr [ESI]
        PUSH EBX
        MOV ECX,ESI
        CALL dword ptr [EDX + 08h]
    loc_005deab8:
        MOV EAX,EDI
        POP EDI
    loc_005deabb:
        POP ESI
        POP EBX
        RET 04h
    }
}

// NR2003.exe 0x005de970. See docs/graphics.md.
__declspec(naked) bool __fastcall copy_renderer_clone_links_005de970(void*, void*, void*, void*) {
    __asm {
        PUSH EBX
        PUSH EBP
        MOV EBP,dword ptr [ESP + 0ch]
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 018h]
        PUSH EDI
        PUSH EBP
        MOV ESI,ECX
        CALL copy_renderer_object_data_005d8cf0
        MOV BL,AL
        TEST BL,BL
        JZ loc_005de9c2
        MOV ECX,dword ptr [ESI + 0ch]
        TEST ECX,ECX
        JZ loc_005de9a1
        MOV EAX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EAX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 0ch],EAX
        JNZ loc_005de9a1
        XOR BL,BL
    loc_005de9a1:
        MOV ECX,dword ptr [ESI + 010h]
        TEST ECX,ECX
        JZ loc_005de9c2
        TEST BL,BL
        JZ loc_005de9c2
        MOV EDX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EDX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 010h],EAX
        JNZ loc_005de9c2
        POP EDI
        POP ESI
        POP EBP
        XOR AL,AL
        POP EBX
        RET 08h
    loc_005de9c2:
        POP EDI
        POP ESI
        MOV AL,BL
        POP EBP
        POP EBX
        RET 08h
    }
}

// NR2003.exe 0x005de720. See docs/graphics.md.
__declspec(naked) bool __fastcall copy_renderer_node_data_005de720(void*, void*, void*, void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 08h]
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 010h]
        PUSH EAX
        PUSH EDI
        MOV ESI,ECX
        CALL copy_renderer_node_links_005de240
        MOV BL,AL
        TEST BL,BL
        JZ loc_005de773
        MOV ECX,dword ptr [ESI + 010h]
        MOV dword ptr [EDI + 010h],ECX
        MOV EAX,dword ptr [ESI + 014h]
        TEST EAX,EAX
        JZ loc_005de773
        MOV EDX,dword ptr [ESI + 010h]
        PUSH EDX
        CALL allocate_renderer_coordinates_005de1e0
        ADD ESP,04h
        MOV dword ptr [EDI + 014h],EAX
        TEST EAX,EAX
        JZ loc_005de77b
        MOV ECX,dword ptr [ESI + 010h]
        MOV ESI,dword ptr [ESI + 014h]
        SHL ECX,02h
        MOV EDI,EAX
        MOV EAX,ECX
        SHR ECX,02h
        rep movsd
        MOV ECX,EAX
        AND ECX,03h
        rep movsb
    loc_005de773:
        POP EDI
        MOV AL,BL
        POP ESI
        POP EBX
        RET 08h
    loc_005de77b:
        POP EDI
        POP ESI
        XOR AL,AL
        POP EBX
        RET 08h
    }
}

// NR2003.exe 0x005d8cf0. See docs/graphics.md.
__declspec(naked) bool __fastcall copy_renderer_object_data_005d8cf0(void*, void*, void*, void*) {
    __asm {
        PUSH ECX
        PUSH EBX
        PUSH ESI
        MOV ESI,ECX
        PUSH EDI
        MOV BL,01h
        MOV EDI,dword ptr [ESI + 08h]
        TEST EDI,EDI
        JZ loc_005d8d38
        OR ECX,0ffffffffh
        XOR EAX,EAX
        repne scasb
        NOT ECX
        LEA EAX,[ESP + 0ch]
        PUSH ECX
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 014h]
        MOV ECX,dword ptr [ESP + 01ch]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 08h],EAX
        JZ loc_005d8d41
        MOV EDX,dword ptr [ESI + 08h]
    loc_005d8d2e:
        MOV CL,byte ptr [EDX]
        INC EDX
        MOV byte ptr [EAX],CL
        INC EAX
        TEST CL,CL
        JNZ loc_005d8d2e
    loc_005d8d38:
        POP EDI
        MOV AL,BL
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005d8d41:
        POP EDI
        POP ESI
        XOR AL,AL
        POP EBX
        POP ECX
        RET 08h
    }
}

// NR2003.exe 0x005de240. See docs/graphics.md.
__declspec(naked) bool __fastcall copy_renderer_node_links_005de240(void*, void*, void*, void*) {
    __asm {
        PUSH EBX
        PUSH EBP
        MOV EBP,dword ptr [ESP + 0ch]
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 018h]
        PUSH EDI
        PUSH EBP
        MOV ESI,ECX
        CALL copy_renderer_object_data_005d8cf0
        MOV BL,AL
        TEST BL,BL
        JZ loc_005de278
        MOV ECX,dword ptr [ESI + 0ch]
        TEST ECX,ECX
        JZ loc_005de278
        MOV EAX,dword ptr [ECX]
        PUSH EDI
        CALL dword ptr [EAX + 014h]
        TEST EAX,EAX
        MOV dword ptr [EBP + 0ch],EAX
        JNZ loc_005de278
        POP EDI
        POP ESI
        POP EBP
        XOR AL,AL
        POP EBX
        RET 08h
    loc_005de278:
        POP EDI
        POP ESI
        MOV AL,BL
        POP EBP
        POP EBX
        RET 08h
    }
}

// NR2003.exe 0x005de1e0. See docs/graphics.md.
__declspec(naked) void* __cdecl allocate_renderer_coordinates_005de1e0(std::uint32_t) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        LEA EDX,[ESP + 04h]
        LEA ECX,[EAX*04h + 00h]
        PUSH ECX
        PUSH EDX
        CALL _memAlloc
        MOV ECX,dword ptr [ESP + 0ch]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,ECX
        RET
    }
}

}
